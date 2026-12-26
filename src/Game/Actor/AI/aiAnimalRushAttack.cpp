#include "Game/Actor/AI/aiAnimalRushAttack.h"
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void AnimalRushAttack::calc_() {
    if (virtualCall<u32>(this, 0x0cu, 4u) != 0u || virtualCall<u32>(this, 0x0cu, 3u) != 0u)
        return;

    if (static_cast<f32>(mTimer2C) > animal::kTimerEpsilon) {
        botw::abi::call<void>(0x024dd8a4u, this, 0u);
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        animal::propagateVec3Param<0x100cb31cu, 0x024de1ccu, 0x024de504u>(child, &mAttackPos);
        botw::abi::call<void>(0x037924b4u, &mTimer2C);
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(cur))
            aiSetFinished(this);
        else
            aiSetFailed(this);
        return;
    }
    aiIsChildChangeable(child);
}

void AnimalRushAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* res = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
    virtualCall<void>(rawPtr(mActor), 0xe8u, 44);
    if (!res) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }
    if (botw::abi::call<s32>(0x024dd8a4u, this, 1) == 0)
        botw::abi::call<void>(0x030ea2e0u, this);

    const s32 attackTime = static_cast<s32>(*mAttackTime_s);
    if (attackTime < 0) {
        mTimer2C = 1.0f;
        mTimerMax30 = 1.0f;
        mTimerStep34 = 0.0f;
    } else {
        const f32 t = static_cast<f32>(attackTime);
        mTimer2C = t;
        mTimerMax30 = t;
        mTimerStep34 = -1.0f;
    }
    botw::abi::call<void>(0x024ddb68u, this);
}

bool AnimalRushAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b300u, 0x1048b2fcu, 0x100cb2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cb2c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cb2b8u>>(type);
}

bool AnimalRushAttack::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void AnimalRushAttack::loadParams_() {
    getStaticParam(&mAttackTime_s, "UpdateTargetPosTime");
    getStaticParam(&mAttackPosOffsetLength_s, "AttackPosOffsetLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimalRushAttack::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x024dd848, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024ddc10, &AnimalRushAttack::enter_);
BOTW_EXPORT(0x024ddd18, &AnimalRushAttack::calc_);
BOTW_EXPORT(0x024ddf90, &AnimalRushAttack::loadParams_);
BOTW_EXPORT(0x024de650, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024de68c, &aiPostLeave);
BOTW_EXPORT(0x024de698, &AnimalRushAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024de754, &AnimalRushAttack::isFailed);
BOTW_EXPORT(0x024de7b8, &AnimalRushAttack::isFinished);

} // namespace uking::ai
