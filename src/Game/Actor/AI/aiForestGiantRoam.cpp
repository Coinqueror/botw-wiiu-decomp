// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiForestGiantRoam.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ForestGiantActorType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100f9bc8u>;

void* getNavCtrl(ksys::act::Actor* actor) {
    if (void* giant = dynamicCast<ForestGiantActorType>(actor, 0xe8u))
        return rawPtr(fieldAt<gptr<void>>(giant, 0xd20u));
    return nullptr;
}

} // namespace

bool ForestGiantRoam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c03cu, 0x1048c040u, 0x100f9b88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b688u, 0x1048b684u, 0x100f9b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f9b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f9b58u>>(type);
}

bool ForestGiantRoam::init_(sead::Heap* heap) { return true; }

void ForestGiantRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0251dae8u, this, params);
    mHasReturnPath = 0u;
    void* nav_ctrl = getNavCtrl(rawPtr(mActor));
    if (nav_ctrl == nullptr)
        return;

    fieldAt<be<s32>>(nav_ctrl, 0x04u) = -1;
    if (void* nav = rawPtr(fieldAt<gptr<void>>(nav_ctrl, 0x00u)))
        animal::resetNavMeshCharacter(nav);

    if (botw::abi::call<u32>(0x030ea2f4u, this) == 0u && mHasReturnPath == 0u &&
        botw::abi::call<u32>(0x026241f4u, this) != 0u) {
        if (void* nav = rawPtr(fieldAt<gptr<void>>(nav_ctrl, 0x00u))) {
            botw::abi::call<void>(0x034676b4u, nav, rawPtr(mCentralPos_d));
            fieldAt<be<s32>>(nav_ctrl, 0x04u) = 0;
        }
        mHasReturnPath = 1u;
    }
}

void ForestGiantRoam::calc_() {
    const bool is_returning = aiIsCurrentChildRaw(this, rodataStr<0x100f9c00u>("帰還"));
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);

    if (is_returning) {
        if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
            if (aiIsChildFinished(child))
                mHasReturnPath = 0u;
            if (void* nav_ctrl = getNavCtrl(rawPtr(mActor))) {
                fieldAt<be<s32>>(nav_ctrl, 0x04u) = -1;
                if (void* nav = rawPtr(fieldAt<gptr<void>>(nav_ctrl, 0x00u)))
                    animal::resetNavMeshCharacter(nav);
            }
            botw::abi::call<void>(0x0251e3dcu, this);
        }
        return;
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (void* nav_ctrl = getNavCtrl(rawPtr(mActor))) {
            if (static_cast<s32>(fieldAt<be<s32>>(nav_ctrl, 0x04u)) == 1) {
                botw::abi::call<void>(0x02624440u, this);
                return;
            }
        }
    }

    botw::abi::call<void>(0x0251f1fcu, this);
    if (botw::abi::call<u32>(0x030ea2f4u, this) == 0u && mHasReturnPath == 0u &&
        botw::abi::call<u32>(0x026241f4u, this) != 0u) {
        if (void* nav_ctrl = getNavCtrl(rawPtr(mActor))) {
            if (void* nav = rawPtr(fieldAt<gptr<void>>(nav_ctrl, 0x00u))) {
                botw::abi::call<void>(0x034676b4u, nav, rawPtr(mCentralPos_d));
                fieldAt<be<s32>>(nav_ctrl, 0x04u) = 0;
            }
        }
        mHasReturnPath = 1u;
    }
}

void ForestGiantRoam::leave_() {}

void ForestGiantRoam::loadParams_() {
    botw::abi::call<void>(0x0251fd30u, this); // uking::ai::BokoblinRoam::loadParams_
    getStaticParam(&mReturnHomeDist_s, "ReturnHomeDist");
}

BOTW_EXPORT(0x02624d4c, &ForestGiantRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02624198, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026241ec, &ForestGiantRoam::init_);
BOTW_EXPORT(0x02624274, &ForestGiantRoam::enter_);
BOTW_EXPORT(0x026244e8, &ForestGiantRoam::calc_);
BOTW_EXPORT(0x02624880, &ForestGiantRoam::leave_);
BOTW_EXPORT(0x02624884, &ForestGiantRoam::loadParams_);

} // namespace uking::ai
