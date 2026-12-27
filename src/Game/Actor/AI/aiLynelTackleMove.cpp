// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLynelTackleMove.h"

namespace uking::ai {

void LynelTackleMove::calc_() {
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x30u)) > animal::kTimerEpsilon)
        botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x30u));

    auto* child = vcallGetCurrentChild();
    bool check_move = false;
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFailed(child)) {
            aiSetFailed(this);
            return;
        }
        if (!aiIsCurrentChildRaw(this, rodataStr<0x10124574u>("近づき"))) {
            aiSetFinished(this);
            return;
        }
        botw::abi::call<void>(0x02753460u, this);
        return;
    }

    if (aiIsChildChangeable(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10124574u>("近づき")) &&
            botw::abi::call<u32>(0x02753638u, this) != 0u) {
            botw::abi::call<void>(0x02753460u, this);
            return;
        }
        check_move = true;
    }

    if (check_move && !(static_cast<f32>(fieldAt<be<f32>>(this, 0x30u)) > animal::kTimerEpsilon)) {
        const void* actor = rawPtr(mActor);
        sead::Vector3f front = actorFront(actor);
        botw::GuestLocal<sead::Vector3f> gravity;
        botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);
        sead::Vector3f up;
        up.x = -gravity->x;
        up.y = -gravity->y;
        up.z = -gravity->z;
        if (normalize(up) < animal::kTimerEpsilon)
            up = botw::global_at<sead::Vector3f, 0x10549de8u>();

        projectOnPlane(front, up);
        normalize(front);

        const f32 dot_xy = static_cast<f32>(fieldAt<be<f32>>(actor, 0x25cu)) * front.x +
                           static_cast<f32>(fieldAt<be<f32>>(actor, 0x260u)) * front.y;
        const f32 dot =
            std::fmaf(static_cast<f32>(fieldAt<be<f32>>(actor, 0x264u)), front.z, dot_xy);
        const f32 speed = dot + 3.5f;
        botw::GuestLocal<sead::Vector3f> move_dir(front);
        if (botw::abi::call<u32>(0x02b6882cu, actor, move_dir.ptr(), 0u, 1u, 0u, speed) != 0u) {
            aiSetFailed(this);
            return;
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10124574u>("近づき"))) {
        auto* current_child = vcallGetCurrentChild();
        animal::propagateVec3Param<0x10124580u, 0x027542c4u, 0x027545f4u>(current_child,
                                                                          rawPtr(mTargetPos_d));
    }
}

bool LynelTackleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb7cu, 0x1048cb78u, 0x10124514u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101244f4u>>(type);
}

bool LynelTackleMove::init_(sead::Heap* heap) { return true; }

void LynelTackleMove::leave_() { botw::abi::tail_call<void>(0x02753db4u, this); }

void LynelTackleMove::loadParams_() {
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mCloseEndAngle_s, "CloseEndAngle");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelTackleMove::isChangeable() const { return false; }

BOTW_EXPORT(0x02754788, &LynelTackleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02753238, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275328c, &LynelTackleMove::init_);
BOTW_EXPORT(0x027537fc, &LynelTackleMove::calc_);
BOTW_EXPORT(0x02753eb8, &LynelTackleMove::leave_);
BOTW_EXPORT(0x02753ebc, &LynelTackleMove::loadParams_);

BOTW_EXPORT(0x02754844, &LynelTackleMove::isChangeable);

} // namespace uking::ai
