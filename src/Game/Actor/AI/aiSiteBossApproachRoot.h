// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossApproachRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  private:
    bool collectRayResults_();
    void chooseMoveDestination_(const sead::Vector3f& actor_pos);
    void spawnNextRays_(const sead::Vector3f& actor_pos);
    bool checkFinishOrFail_(const sead::Vector3f& actor_pos);

  protected:
    gptr<const be<f32>> mCheckWallDist_s{};
    gptr<const be<f32>> mApproachTime_s{};
    gptr<const be<f32>> mEndDist_s{};
    gptr<const be<f32>> mEndFarDist_s{};
    gptr<const be<f32>> mAttackStartDist_s{};
    gptr<const be<bool>> mDoAttack_s{};
    gptr<be<bool>> mIsMoveSide_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<u8> mRayActive{};
    BOTW_PAD(0x41, 0x03);
    be<f32> mApproachTimer{};
    be<f32> mApproachTimerMax{};
    be<f32> mApproachTimerRate{};
    be<f32> mRayCooldown{};
    be<f32> mRayCooldownMax{};
    be<f32> mRayCooldownRate{};
    be<s32> mRayRow{};
    be<s32> mSelectedDir{};
    gptr<void> mRays[5]{};
    sead::Vector3f mRayStarts[5]{};
    sead::Vector3f mRayHits[15]{};
    be<f32> mRayDists[15]{};
    BOTW_PAD(0x1a4, 0x20);
    sead::Vector3f mLastMoveDst{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mCheckWallDist_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mApproachTime_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mEndDist_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mEndFarDist_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mAttackStartDist_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mDoAttack_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mIsMoveSide_d, 0x38);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mRayActive, 0x40);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mApproachTimer, 0x44);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mRayCooldown, 0x50);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mRayRow, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mSelectedDir, 0x60);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mRays, 0x64);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mRayStarts, 0x78);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mRayHits, 0xb4);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mRayDists, 0x168);
        BOTW_CHECK_OFFSET(SiteBossApproachRoot, mLastMoveDst, 0x1c4);
    }
};
BOTW_CHECK_SIZE(SiteBossApproachRoot, 0x1d0);

} // namespace uking::ai
