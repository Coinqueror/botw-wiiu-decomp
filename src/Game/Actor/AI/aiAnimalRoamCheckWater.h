// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::ai {

class AnimalRoamCheckWater : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<f32>> mWaterLevelLimitLower_s{};
    gptr<const be<f32>> mWaterLevelLimitUpper_s{};
    u8 mHasBlockedPos{};
    u8 mPad99[3]{};
    sead::Vector3f mBlockedPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalRoamCheckWater, mWaterLevelLimitLower_s, 0x90);
        BOTW_CHECK_OFFSET(AnimalRoamCheckWater, mWaterLevelLimitUpper_s, 0x94);
        BOTW_CHECK_OFFSET(AnimalRoamCheckWater, mHasBlockedPos, 0x98);
        BOTW_CHECK_OFFSET(AnimalRoamCheckWater, mBlockedPos, 0x9c);
    }
};
BOTW_CHECK_SIZE(AnimalRoamCheckWater, 0xa8);

} // namespace uking::ai
