// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<f32>> mSleepingHearAwnRatio_s{};
    u8 mWakeReactionPending{};
    u8 mPad2A9[3]{};
    be<f32> mTimer2AC{};
    be<s32> mTimerMin2B0{};
    be<s32> mTimerMax2B4{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantNormal, mSleepingHearAwnRatio_s, 0x2a4);
        BOTW_CHECK_OFFSET(ForestGiantNormal, mWakeReactionPending, 0x2a8);
        BOTW_CHECK_OFFSET(ForestGiantNormal, mTimer2AC, 0x2ac);
        BOTW_CHECK_OFFSET(ForestGiantNormal, mTimerMin2B0, 0x2b0);
        BOTW_CHECK_OFFSET(ForestGiantNormal, mTimerMax2B4, 0x2b4);
    }
};
BOTW_CHECK_SIZE(ForestGiantNormal, 0x2b8);

} // namespace uking::ai
