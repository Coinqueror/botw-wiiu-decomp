// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelOnNoNavMeshPos.h"

#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void LynelOnNoNavMeshPos::calc_() {
    constexpr f32 kTimerEpsilon = 1.1920929e-07f;
    const char* battle_name = rodataStr<0x10123398u>("戦闘");

    botw::abi::call<void>(0x03125264u, &mNavTimer);
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFailed(child)) {
            aiSetFailed(this);
            return;
        }
        if (aiIsCurrentChildRaw(this, battle_name)) {
            const f32 dist = botw::abi::call<f32>(0x02749398u, this);
            if (botw::abi::call<u32>(0x02749580u, this, dist) == 0u &&
                botw::abi::call<u32>(0x027495ecu, this) != 0u) {
                botw::abi::call<void>(0x027496e8u, this);
            } else if (botw::abi::call<u32>(0x02749448u, this) == 0u) {
                botw::abi::call<void>(0x027496e8u, this);
            } else {
                botw::abi::call<void>(0x02749798u, this);
            }
        } else {
            aiSetFinished(this);
        }
        return;
    }

    if (aiIsChildChangeable(child) && aiIsCurrentChildRaw(this, battle_name)) {
        const bool expired = !(static_cast<f32>(mTimer) > kTimerEpsilon);
        const f32 dist = botw::abi::call<f32>(0x02749398u, this);
        const bool far = botw::abi::call<u32>(0x02749448u, this) != 0u;
        if (!expired && botw::abi::call<u32>(0x02749510u, this, dist) != 0u && !far) {
            // Propagate TargetPos below.
        } else if (botw::abi::call<u32>(0x02749580u, this, dist) == 0u &&
                   botw::abi::call<u32>(0x027495ecu, this) != 0u) {
            botw::abi::call<void>(0x027496e8u, this);
        } else if (far) {
            botw::abi::call<void>(0x02749798u, this);
        }
    }

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    auto* tgt = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    boss::propagateVec3Param<0x101233a0u, 0x02749f84u, 0x0274a144u>(cur, "TargetPos", tgt);
}

f32 helper_ai_02749398(void* self);
u32 helper_ai_02749510(void* self, f32 fparam_1);
u32 helper_ai_02749580(void* self, f32 fparam_1);
void helperStack_LynelOnNoNavMeshPos_027496e8(void* self);
void helperStack_LynelOnNoNavMeshPos_02749798(void* self);
void helperStack_LynelOnNoNavMeshPos_02749848(void* self);

bool LynelOnNoNavMeshPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb30u, 0x1048cb2cu, 0x10123318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101232f8u>>(type);
}

bool LynelOnNoNavMeshPos::init_(sead::Heap* heap) { return true; }

void LynelOnNoNavMeshPos::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 timer = static_cast<f32>(static_cast<s32>(*mJumpTimer_s));
    mTimerMax = timer;
    mTimer = timer;
    mTimerState = -1.0f;

    const f32 dist = helper_ai_02749398(this);
    if (botw::abi::call<u32>(0x02749448u, this) == 0u || helper_ai_02749510(this, dist) != 0u) {
        helperStack_LynelOnNoNavMeshPos_02749848(this);
        return;
    }
    if (helper_ai_02749580(this, dist) != 0u) {
        helperStack_LynelOnNoNavMeshPos_02749798(this);
        return;
    }
    if (botw::abi::call<u32>(0x027495ecu, this) == 0u) {
        helperStack_LynelOnNoNavMeshPos_02749798(this);
        return;
    }
    helperStack_LynelOnNoNavMeshPos_027496e8(this);
}

void LynelOnNoNavMeshPos::leave_() {}

void LynelOnNoNavMeshPos::loadParams_() {
    getStaticParam(&mJumpTimer_s, "JumpTimer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mHeavySlopeAngle_s, "HeavySlopeAngle");
    getStaticParam(&mNoJumpDist_s, "NoJumpDist");
    getStaticParam(&mHyperJumpDist_s, "HyperJumpDist");
}

BOTW_EXPORT(0x0274a2d8, &LynelOnNoNavMeshPos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0274933c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02749390, &LynelOnNoNavMeshPos::init_);
BOTW_EXPORT(0x027498f8, &LynelOnNoNavMeshPos::enter_);
BOTW_EXPORT(0x02749a20, &LynelOnNoNavMeshPos::calc_);
BOTW_EXPORT(0x02749e58, &LynelOnNoNavMeshPos::leave_);
BOTW_EXPORT(0x02749e5c, &LynelOnNoNavMeshPos::loadParams_);

} // namespace uking::ai
