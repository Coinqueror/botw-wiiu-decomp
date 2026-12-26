// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalPreAttack.h"

namespace uking::ai {

bool AnimalPreAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2d8u, 0x1048b2d4u, 0x100ca3fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca3ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca3dcu>>(type);
}

bool AnimalPreAttack::init_(sead::Heap* heap) { return true; }

void AnimalPreAttack::calc_() {
    if (virtualCall<u32>(this, 0x0cu, 4u) != 0u || virtualCall<u32>(this, 0x0cu, 3u) != 0u)
        return;

    botw::abi::call<void>(0x0379241cu, &mTimer, -1.0f);
    if (botw::abi::call<u32>(0x024d6574u, this) != 0u)
        aiSetFinished(this);

    auto* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    actor_pos->x = fieldAt<be<f32>>(actor, 0x204u);
    actor_pos->y = fieldAt<be<f32>>(actor, 0x214u);
    actor_pos->z = fieldAt<be<f32>>(actor, 0x224u);
    const s32 dist_int = animal::truncateToS32(
        botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), rawPtr(mTargetPos_d)));

    const char* face_target = rodataStr<0x100ca478u>("対象を向く");
    const char* keep_dist = rodataStr<0x100ca488u>("距離を取る");

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (static_cast<f32>(dist_int) > static_cast<f32>(*rawPtr(mKeepDistCheckLength_s)) ||
            botw::abi::call<u32>(0x024d60e8u, this) != 0u) {
            if (aiIsCurrentChildRaw(this, face_target))
                aiSetFinished(this);
            else
                botw::abi::call<void>(0x024d62d4u, this);
        } else if (static_cast<f32>(mTimer.cur) > 0.0f) {
            botw::abi::call<void>(0x024d637cu, this);
        } else {
            aiSetFinished(this);
        }
        return;
    }

    if (aiIsChildChangeable(child)) {
        bool need_face = false;
        if (aiIsCurrentChildRaw(this, keep_dist)) {
            if (!(static_cast<f32>(dist_int) <
                  static_cast<f32>(*rawPtr(mKeepDistCheckLength_s)) + 1.0f)) {
                need_face = true;
            }
        }
        if (need_face) {
            botw::abi::call<void>(0x024d62d4u, this);
            return;
        }

        bool need_keep = false;
        if (aiIsCurrentChildRaw(this, face_target)) {
            if (!(static_cast<f32>(dist_int) >
                  static_cast<f32>(*rawPtr(mKeepDistCheckLength_s)) - 1.0f) &&
                botw::abi::call<u32>(0x024d60e8u, this) == 0u) {
                need_keep = true;
            }
        }
        if (need_keep) {
            botw::abi::call<void>(0x024d637cu, this);
            return;
        }
    }

    auto* next_child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    animal::propagateVec3Param<0x100ca498u, 0x024d6ca4u, 0x024d6ff4u>(next_child,
                                                                      rawPtr(mTargetPos_d));
}

void AnimalPreAttack::leave_() {}

void AnimalPreAttack::loadParams_() {
    getStaticParam(&mForceEndTime_s, "ForceEndTime");
    getStaticParam(&mKeepDistCheckLength_s, "KeepDistCheckLength");
    getStaticParam(&mBackCliffCheckLength_s, "BackCliffCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024d7188, &AnimalPreAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d608c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d60e0, &AnimalPreAttack::init_);
BOTW_EXPORT(0x024d65ec, &AnimalPreAttack::calc_);
BOTW_EXPORT(0x024d6a44, &AnimalPreAttack::leave_);
BOTW_EXPORT(0x024d6a48, &AnimalPreAttack::loadParams_);

} // namespace uking::ai
