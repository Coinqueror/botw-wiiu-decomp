// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalRangeKeepMoveWithLOS : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mFindPathBeginTimer_s{};
    gptr<const be<s32>> mNoPathTimer_s{};
    gptr<const be<f32>> mCloseStartDist_s{};
    gptr<const be<f32>> mCloseEndDist_s{};
    gptr<const be<f32>> mLeaveStartDist_s{};
    gptr<const be<f32>> mLeaveEndDist_s{};
    gptr<const be<f32>> mBattleEndDist_s{};
    gptr<const be<f32>> mDistFailOnUnreachablePath_s{};
    be<f32> mNoPathTimer{};
    be<s32> mNoPathTimerMin{};
    be<s32> mNoPathTimerMax{};
    be<f32> mFindPathBeginTimer{};
    be<s32> mFindPathBeginTimerMin{};
    be<s32> mFindPathBeginTimerMax{};
    sead::Vector3f mTargetPos{};
    gptr<void> mTargetActor{};
    be<f32> mDistToTarget{};
    u8 mHasLOS{};
    u8 mIsReachable{};
    u8 mPad6E[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mFindPathBeginTimer_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mNoPathTimer_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mCloseStartDist_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mCloseEndDist_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mLeaveStartDist_s, 0x30);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mLeaveEndDist_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mBattleEndDist_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mDistFailOnUnreachablePath_s, 0x3c);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mNoPathTimer, 0x40);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mNoPathTimerMin, 0x44);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mNoPathTimerMax, 0x48);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mFindPathBeginTimer, 0x4c);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mFindPathBeginTimerMin, 0x50);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mFindPathBeginTimerMax, 0x54);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mTargetPos, 0x58);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mTargetActor, 0x64);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mDistToTarget, 0x68);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mHasLOS, 0x6c);
        BOTW_CHECK_OFFSET(AnimalRangeKeepMoveWithLOS, mIsReachable, 0x6d);
    }
};
BOTW_CHECK_SIZE(AnimalRangeKeepMoveWithLOS, 0x70);

} // namespace uking::ai
