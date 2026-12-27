// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCRunaway : public ksys::act::ai::Ai {
  public:
    static NPCRunaway* construct(NPCRunaway* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  private:
    struct RunawayTimer {
        be<f32> mTime{};
        be<f32> mPrevTime{};
        be<f32> mRate{};

        void tick();
        void reset(f32 time);
        bool passed(f32 threshold) const;
    };

    void notifyRewardObj_() const;
    bool canStartRunawayTimer_() const;
    void resetRunawayTimer_();
    void tryHandleEnemySeen_();
    void updateSurprisedChild_();
    void updateEscapeChild_(bool flag24);
    void updateWaitChild_(bool flag25, bool flag26);
    void updateCorneredChild_(bool flag24, bool flag25, bool flag26);
    void updateFaintChild_(bool flag25);
    void updateWakeUpChild_();
    void updateStandUpChild_();
    void updateRewardChild_(const void* global_target_pos);

  protected:
    gptr<const be<f32>> mReleaseDistance_s{};
    gptr<const be<f32>> mCorneredDistance_s{};
    gptr<const be<f32>> mStandRateTime_s{};
    gptr<const be<f32>> mStandingTime_s{};
    gptr<be<s32>> mTerrorLevel_d{};
    gptr<be<s32>> mTerrorLayer_d{};
    gptr<be<bool>> mIsReturnFromDemo_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    gptr<void> mNpcActor{};
    be<u32> mGParamValue{};
    be<u8> mFlag4C{};
    be<u8> mFlag4D{};
    BOTW_PAD(0x4e, 0x02);
    RunawayTimer mTimer50{};
    RunawayTimer mStandTimer{};
    RunawayTimer mFaintTimer{};
    RunawayTimer mCorneredTimer{};
    RunawayTimer mRiseTimer{};
    RunawayTimer mStunTimer{};
    u8 mField98[0x84]{};
    u8 mField11C[0x04]{};
    BOTW_PAD(0x120, 0x48);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCRunaway, mReleaseDistance_s, 0x20);
        BOTW_CHECK_OFFSET(NPCRunaway, mCorneredDistance_s, 0x24);
        BOTW_CHECK_OFFSET(NPCRunaway, mStandRateTime_s, 0x28);
        BOTW_CHECK_OFFSET(NPCRunaway, mStandingTime_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCRunaway, mTerrorLevel_d, 0x30);
        BOTW_CHECK_OFFSET(NPCRunaway, mTerrorLayer_d, 0x34);
        BOTW_CHECK_OFFSET(NPCRunaway, mIsReturnFromDemo_d, 0x38);
        BOTW_CHECK_OFFSET(NPCRunaway, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCRunaway, mTargetVel_d, 0x40);
        BOTW_CHECK_OFFSET(NPCRunaway, mNpcActor, 0x44);
        BOTW_CHECK_OFFSET(NPCRunaway, mGParamValue, 0x48);
        BOTW_CHECK_OFFSET(NPCRunaway, mFlag4C, 0x4c);
        BOTW_CHECK_OFFSET(NPCRunaway, mFlag4D, 0x4d);
        BOTW_CHECK_OFFSET(NPCRunaway, mTimer50, 0x50);
        BOTW_CHECK_OFFSET(NPCRunaway, mStandTimer, 0x5c);
        BOTW_CHECK_OFFSET(NPCRunaway, mFaintTimer, 0x68);
        BOTW_CHECK_OFFSET(NPCRunaway, mCorneredTimer, 0x74);
        BOTW_CHECK_OFFSET(NPCRunaway, mRiseTimer, 0x80);
        BOTW_CHECK_OFFSET(NPCRunaway, mStunTimer, 0x8c);
        BOTW_CHECK_OFFSET(NPCRunaway, mField98, 0x98);
        BOTW_CHECK_OFFSET(NPCRunaway, mField11C, 0x11c);
    }
};
BOTW_CHECK_SIZE(NPCRunaway, 0x168);

} // namespace uking::ai
