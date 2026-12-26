// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiAnimalRangeKeepMoveWithLOS.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

f32 sampleTimerRange(be<s32>& min_out, be<s32>& max_out, s32 lo_val, s32 hi_val) {
    min_out = lo_val;
    max_out = hi_val;
    const u32 lo = static_cast<u32>(lo_val);
    const u32 hi = static_cast<u32>(hi_val);
    const s32 chosen = (lo == hi) ? static_cast<s32>(lo)
                                  : static_cast<s32>(lo + randomU32(globalRandom(), hi - lo));
    return static_cast<f32>(chosen);
}

} // namespace

bool AnimalRangeKeepMoveWithLOS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2e4u, 0x1048b2e8u, 0x100ca888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca868u>>(type);
}

void AnimalRangeKeepMoveWithLOS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 no_path_val = static_cast<s32>(*rawPtr(mNoPathTimer_s));
    mNoPathTimer = sampleTimerRange(mNoPathTimerMin, mNoPathTimerMax, no_path_val, no_path_val);
    const s32 find_path_val = static_cast<s32>(*rawPtr(mFindPathBeginTimer_s));
    mFindPathBeginTimer = sampleTimerRange(mFindPathBeginTimerMin, mFindPathBeginTimerMax,
                                           find_path_val, find_path_val);

    void* target = rawPtr(mTargetActor);
    mHasLOS = botw::abi::call<u8>(0x024ba198u, target);
    mTargetPos.x = fieldAt<be<f32>>(target, 0x850u);
    mTargetPos.y = fieldAt<be<f32>>(target, 0x854u);
    mTargetPos.z = fieldAt<be<f32>>(target, 0x858u);
    mDistToTarget = botw::abi::call<f32>(0x024d86a8u, this);
    mIsReachable = botw::abi::call<u8>(0x024d8708u, this);

    if (mIsReachable != 0u || botw::abi::call<u32>(0x024d8720u, this) == 0u)
        botw::abi::call<void>(0x024d8934u, this);
    else
        botw::abi::call<void>(0x024d8794u, this);
}

void AnimalRangeKeepMoveWithLOS::calc_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (child == nullptr)
        return;

    const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    mTargetPos = *target_pos;
    animal::propagateVec3Param<0x100ca9b4u, 0x024d9ec8u, 0x024da088u>(child, &mTargetPos);

    mHasLOS = botw::abi::call<u8>(0x024ba198u, rawPtr(mTargetActor));
    mDistToTarget = botw::abi::call<f32>(0x024d86a8u, this);
    mIsReachable = botw::abi::call<u8>(0x024d8708u, this);

    if (mHasLOS == 0u && !(static_cast<f32>(mFindPathBeginTimer) > 0.0f)) {
        botw::abi::call<void>(0x0379241cu, &mNoPathTimer, -1.0f);
    } else {
        const u32 lo = static_cast<u32>(static_cast<s32>(mNoPathTimerMin));
        const u32 hi = static_cast<u32>(static_cast<s32>(mNoPathTimerMax));
        const s32 chosen = (lo == hi) ? static_cast<s32>(lo)
                                      : static_cast<s32>(lo + randomU32(globalRandom(), hi - lo));
        mNoPathTimer = static_cast<f32>(chosen);
    }

    if (mHasLOS == 0u && mIsReachable == 0u) {
        botw::abi::call<void>(0x0379241cu, &mFindPathBeginTimer, -1.0f);
    } else {
        const u32 lo = static_cast<u32>(static_cast<s32>(mFindPathBeginTimerMin));
        const u32 hi = static_cast<u32>(static_cast<s32>(mFindPathBeginTimerMax));
        const s32 chosen = (lo == hi) ? static_cast<s32>(lo)
                                      : static_cast<s32>(lo + randomU32(globalRandom(), hi - lo));
        mFindPathBeginTimer = static_cast<f32>(chosen);
    }

    if (botw::abi::call<u32>(0x024d8d44u, this) == 0u)
        return;

    if (aiIsChildFinished(child) || aiIsChildFailed(child))
        botw::abi::call<void>(0x024d916cu, this);
    else
        botw::abi::call<void>(0x024d94a4u, this);
}

void AnimalRangeKeepMoveWithLOS::leave_() {}

void AnimalRangeKeepMoveWithLOS::loadParams_() {
    getStaticParam(&mFindPathBeginTimer_s, "FindPathBeginTimer");
    getStaticParam(&mNoPathTimer_s, "NoPathTimer");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
    getStaticParam(&mDistFailOnUnreachablePath_s, "DistFailOnUnreachablePath");
}

BOTW_EXPORT(0x024da21c, &AnimalRangeKeepMoveWithLOS::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d85c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d8ad4, &AnimalRangeKeepMoveWithLOS::enter_);
BOTW_EXPORT(0x024d97b8, &AnimalRangeKeepMoveWithLOS::calc_);
BOTW_EXPORT(0x024d9b64, &AnimalRangeKeepMoveWithLOS::leave_);
BOTW_EXPORT(0x024d9b68, &AnimalRangeKeepMoveWithLOS::loadParams_);

} // namespace uking::ai
