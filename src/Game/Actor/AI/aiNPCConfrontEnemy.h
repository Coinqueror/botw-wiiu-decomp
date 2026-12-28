// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCConfrontEnemy : public ksys::act::ai::Ai {
  public:
    static NPCConfrontEnemy* construct(NPCConfrontEnemy* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  private:
    struct ConfrontTimer {
        be<f32> mTime{};
        be<f32> mPrevTime{};
        be<f32> mRate{};

        void tick();
        void reset(f32 time);
        bool passed(f32 threshold) const;
    };

    void notifyRewardObj_() const;
    void tryHandleEnemySeen_();
    void updateDrawWeaponChild_();
    void updateSheatheWeaponChild_();
    void updateAlertChild_(bool flag24, bool flag25);
    void updateBattleChild_(bool flag24, bool flag25);
    void updateFaintChild_(bool flag24);
    void updateStandUpChild_();
    void updateRewardChild_(const void* global_target_pos);

  protected:
    gptr<const be<f32>> mReleaseDistance_s{};
    gptr<const be<f32>> mReleaseTime_s{};
    gptr<const be<f32>> mRewardDistance_s{};
    gptr<const be<f32>> mTerrorDistAfterPlayerRescue_s{};
    gptr<be<s32>> mTerrorLevel_d{};
    gptr<be<s32>> mTerrorLayer_d{};
    gptr<be<bool>> mIsReturnFromDemo_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    gptr<const be<f32>> mTerritoryArea_m{};
    gptr<void> mNpcActor48{};
    be<u8> mFlag4c{};
    be<u8> mFlag4d{};
    be<u8> mFlag4e{};
    be<u8> mFlag4f{};
    be<u8> mFlag50{};
    BOTW_PAD(0x51, 0x03);
    ConfrontTimer mFaintTimer{};
    ConfrontTimer mStandUpTimer{};
    ConfrontTimer mTimer6c{};
    ConfrontTimer mReleaseTimer{};
    ConfrontTimer mAlertTimer{};
    u8 mSub90[0x84]{};
    u8 mSub114[0x04]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mReleaseDistance_s, 0x20);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mReleaseTime_s, 0x24);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mRewardDistance_s, 0x28);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerrorDistAfterPlayerRescue_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerrorLevel_d, 0x30);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerrorLayer_d, 0x34);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mIsReturnFromDemo_d, 0x38);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTargetVel_d, 0x40);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mTerritoryArea_m, 0x44);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mNpcActor48, 0x48);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mFlag4c, 0x4c);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mFlag50, 0x50);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mFaintTimer, 0x54);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mStandUpTimer, 0x60);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mReleaseTimer, 0x78);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mAlertTimer, 0x84);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mSub90, 0x90);
        BOTW_CHECK_OFFSET(NPCConfrontEnemy, mSub114, 0x114);
    }
};
BOTW_CHECK_SIZE(NPCConfrontEnemy, 0x118);

} // namespace uking::ai
