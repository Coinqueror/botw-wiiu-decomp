// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WarpTagRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mFogLevel{};
    be<f32> mField24{};
    be<f32> mField28{};
    u8 mEffectHandle[0x10]{};
    sead::Vector3f mSavedPos{};
    be<f32> mCountdown{};
    u8 mWarpTriggered{};
    u8 mFogState{};
    BOTW_PAD(0x4e, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpTagRoot, mFogLevel, 0x20);
        BOTW_CHECK_OFFSET(WarpTagRoot, mField24, 0x24);
        BOTW_CHECK_OFFSET(WarpTagRoot, mEffectHandle, 0x2c);
        BOTW_CHECK_OFFSET(WarpTagRoot, mSavedPos, 0x3c);
        BOTW_CHECK_OFFSET(WarpTagRoot, mCountdown, 0x48);
        BOTW_CHECK_OFFSET(WarpTagRoot, mWarpTriggered, 0x4c);
        BOTW_CHECK_OFFSET(WarpTagRoot, mFogState, 0x4d);
    }
};
BOTW_CHECK_SIZE(WarpTagRoot, 0x50);

} // namespace uking::ai
