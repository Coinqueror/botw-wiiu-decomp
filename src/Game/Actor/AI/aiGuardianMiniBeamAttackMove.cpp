// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBeamAttackMove.h"

#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianMiniBeamAttackMove::calc_() {
    constexpr f32 kTimerEpsilon = 1.1920929e-07f;

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(cur))
            aiSetFinished(this);
        else
            aiSetFailed(this);
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mMoveTimer);
    if (!(static_cast<f32>(mMoveTimer) > kTimerEpsilon)) {
        botw::abi::call<void>(0x02685448u, this);
        aiSetFinished(this);
        return;
    }
    if (botw::abi::call<u32>(0x02685808u, this) != 0u)
        botw::abi::call<void>(0x02685994u, this);

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    boss::propagateVec3Param<0x10108f90u, 0x026862a4u, 0x026865fcu>(cur, "TargetPos",
                                                                    rawPtr(mTargetPos_d));
    botw::abi::call<void>(0x02685448u, this);
}

void GuardianMiniBeamAttackMove::leave_() {
    botw::abi::call<void>(0x0378c734u, &mBeamHandle);
    botw::abi::call<void>(0x029509acu, rawPtr(mActor));
}

void GuardianMiniBeamAttackMove::loadParams_() {
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mBeamSpeed_s, "BeamSpeed");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTargetDistOffset_s, "TargetDistOffset");
}

bool GuardianMiniBeamAttackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c480u, 0x1048c47cu, 0x10108ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10108ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10108ec0u>>(type);
}

bool GuardianMiniBeamAttackMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02685db8, &GuardianMiniBeamAttackMove::calc_);
BOTW_EXPORT(0x02685fe8, &GuardianMiniBeamAttackMove::leave_);
BOTW_EXPORT(0x02686020, &GuardianMiniBeamAttackMove::loadParams_);

BOTW_EXPORT(0x02686790, &GuardianMiniBeamAttackMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268684c, &GuardianMiniBeamAttackMove::isChangeable);

} // namespace uking::ai
