// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SnowBallNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    u8 mStatePad[0x6c]{};
    gptr<const be<f32>> mScaleRate_s{};
    gptr<const be<f32>> mScaleMax_s{};
    gptr<const be<f32>> mCarryScaleLimit_s{};
    gptr<const be<f32>> mSendSignalLinearVelTh_s{};
    gptr<const be<f32>> mSendSignalScaleTh_s{};
    gptr<const be<f32>> mScaleMin_s{};
    gptr<const be<f32>> mDeleteUnderWaterDepth_s{};
    gptr<const be<f32>> mMaxImpulseMassRate_s{};
    gptr<const be<f32>> mAttReturnOnOffset_s{};
    gptr<const be<f32>> mScaleIncreaseDistance_s{};
    gptr<const be<f32>> mItemDropSetScaleOffset_s{};
    gptr<const be<f32>> mItemDropDeleteScaleOffset_s{};
    gptr<const be<f32>> mMinImpulseRatio_s{};
    be<f32> mPrevPosX{};
    be<f32> mPrevPosY{};
    be<f32> mPrevPosZ{};
    be<f32> mRefScale{};
    be<f32> mDropScaleThreshold{};
    u8 mDropFlag{};
    BOTW_PAD(0xd5, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SnowBallNormal, mScaleRate_s, 0x8c);
        BOTW_CHECK_OFFSET(SnowBallNormal, mScaleMax_s, 0x90);
        BOTW_CHECK_OFFSET(SnowBallNormal, mCarryScaleLimit_s, 0x94);
        BOTW_CHECK_OFFSET(SnowBallNormal, mSendSignalLinearVelTh_s, 0x98);
        BOTW_CHECK_OFFSET(SnowBallNormal, mSendSignalScaleTh_s, 0x9c);
        BOTW_CHECK_OFFSET(SnowBallNormal, mScaleMin_s, 0xa0);
        BOTW_CHECK_OFFSET(SnowBallNormal, mDeleteUnderWaterDepth_s, 0xa4);
        BOTW_CHECK_OFFSET(SnowBallNormal, mMaxImpulseMassRate_s, 0xa8);
        BOTW_CHECK_OFFSET(SnowBallNormal, mAttReturnOnOffset_s, 0xac);
        BOTW_CHECK_OFFSET(SnowBallNormal, mScaleIncreaseDistance_s, 0xb0);
        BOTW_CHECK_OFFSET(SnowBallNormal, mItemDropSetScaleOffset_s, 0xb4);
        BOTW_CHECK_OFFSET(SnowBallNormal, mItemDropDeleteScaleOffset_s, 0xb8);
        BOTW_CHECK_OFFSET(SnowBallNormal, mMinImpulseRatio_s, 0xbc);
        BOTW_CHECK_OFFSET(SnowBallNormal, mPrevPosX, 0xc0);
        BOTW_CHECK_OFFSET(SnowBallNormal, mRefScale, 0xcc);
        BOTW_CHECK_OFFSET(SnowBallNormal, mDropScaleThreshold, 0xd0);
        BOTW_CHECK_OFFSET(SnowBallNormal, mDropFlag, 0xd4);
    }
};
BOTW_CHECK_SIZE(SnowBallNormal, 0xd8);

} // namespace uking::ai
