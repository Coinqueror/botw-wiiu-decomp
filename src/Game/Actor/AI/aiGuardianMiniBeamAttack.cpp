// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBeamAttack.h"

#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

void GuardianMiniBeamAttack::calc_() {
    constexpr f32 kTimerEpsilon = 1.1920929e-07f;

    if (aiIsCurrentChildRaw(this, rodataStr<0x10108c50u>("ビーム準備"))) {
        botw::GuestLocal<sead::Vector3f> aim_pos(mTargetPos);
        botw::abi::call<void>(0x02950718u, rawPtr(mActor), aim_pos.ptr());
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        boss::propagateVec3Param<0x10108c60u, 0x02684a9cu, 0x02684c5cu>(child, "TargetPos",
                                                                        &mTargetPos);
        botw::GuestLocal<sead::Vector3f> next_pos{};
        virtualCall<void>(this, 0x0cu, 45u, next_pos.ptr());
        if (botw::abi::call<u32>(0x02683100u, this, next_pos.ptr()) != 0u) {
            mTargetPos = *next_pos.ptr();
        } else if (botw::abi::call<u32>(0x02683440u, this) == 0u) {
            return;
        }
        mAttackAngle = botw::abi::call<f32>(0x02950a18u, rawPtr(mActor));
        botw::abi::call<void>(0x026833d8u, this);
        botw::abi::call<void>(0x026a5538u, this);
        return;
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child) &&
        aiIsCurrentChildRaw(this, rodataStr<0x10108c6cu>("戦闘攻撃"))) {
        if (static_cast<bool>(*rawPtr(mIsFinalBattle_s))) {
            botw::abi::call<void>(0x02683700u, this);
            return;
        }
        auto* tgt = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> target_pos(*tgt);
        auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        boss::propagateVec3Param<0x10108c60u, 0x02684a9cu, 0x02684c5cu>(cur, "TargetPos",
                                                                        target_pos.ptr());
        botw::abi::call<void>(0x02683ab0u, this, target_pos.ptr());
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10108c7cu>("戦闘準備"))) {
        auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFailed(cur) && !static_cast<bool>(*rawPtr(mIsChangeable_s))) {
            botw::abi::call<void>(0x0252e16cu, this);
            return;
        }
        if (static_cast<f32>(mDelayTimer) > kTimerEpsilon)
            botw::abi::call<void>(0x037924b4u, &mDelayTimer);
        if (botw::abi::call<u32>(0x02683e6cu, this) != 0u)
            botw::abi::call<void>(0x02683fb0u, this);
    }
    botw::abi::call<void>(0x026a5084u, this);
}

GuardianMiniBeamAttack* GuardianMiniBeamAttack::construct(GuardianMiniBeamAttack* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<GuardianMiniBeamAttack*>(action::detail::allocObject(0x1b0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026a487cu, self, arg);
    action::detail::setVtable(self, 0xc, 0x10108d48u);

    auto init_str = [&](s32 off) {
        action::detail::writeGuestPtr(self, off, 0x10263a00u);
        action::detail::writeGuestPtr(self, off + 4, 0x10263910u);
    };
    init_str(0x160);
    action::detail::writeField<u32>(self, 0x168, 0u);
    action::detail::writeField<u32>(self, 0x16c, 0u);
    init_str(0x170);
    init_str(0x178);
    init_str(0x180);
    action::detail::writeField<u32>(self, 0x188, 0u);
    action::detail::writeField<u32>(self, 0x18c, 0u);
    action::detail::writeField<u32>(self, 0x190, 0u);

    const u32 f_zero = action::detail::readGlobal<u32>(0x10108c00u);
    for (s32 off = 0x194; off <= 0x1a4; off += 4)
        action::detail::writeField<u32>(self, off, f_zero);
    action::detail::writeField<u32>(self, 0x1a8, action::detail::readGlobal<u32>(0x10108c04u));
    action::detail::writeField<u32>(self, 0x1ac, f_zero);
    return self;
}

void GuardianMiniBeamAttack::loadParams_() {
    botw::abi::call<void>(0x026a52ecu, this); // uking::ai::GuideBeamAttackEnemyBattle::loadParams_
    getStaticParam(&mHeadNodeName_s, "HeadNodeName");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mEndShaderASFrame_s, "EndShaderASFrame");
    getStaticParam(&mLoopShaderASName_s, "LoopShaderASName");
    getStaticParam(&mEndShaderASName_s, "EndShaderASName");
    getStaticParam(&mPreLaunchEffectName_s, "PreLaunchEffectName");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsFinalBattle_s, "IsFinalBattle");
    getStaticParam(&mInDirAngle_s, "InDirAngle");
}

BOTW_EXPORT(0x02682d48, &GuardianMiniBeamAttack::construct);
BOTW_EXPORT(0x02684054, &GuardianMiniBeamAttack::calc_);
BOTW_EXPORT(0x02684580, &GuardianMiniBeamAttack::loadParams_);

BOTW_EXPORT(0x02682ef0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026a4a38u>);
BOTW_EXPORT(0x02684da8, &aiHandlePendingChildChange);

} // namespace uking::ai
