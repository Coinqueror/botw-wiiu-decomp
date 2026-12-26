// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WarpSafeTagRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mFogLevel{};
    be<f32> mField24{};
    be<f32> mField28{};
    u8 mEffectHandle[0x10]{};
    u8 mWarpTriggered{};
    u8 mFogState{};
    u8 mClaimedWarp{};
    BOTW_PAD(0x3f, 0x01);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mFogLevel, 0x20);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mField24, 0x24);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mEffectHandle, 0x2c);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mWarpTriggered, 0x3c);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mFogState, 0x3d);
        BOTW_CHECK_OFFSET(WarpSafeTagRoot, mClaimedWarp, 0x3e);
    }
};
BOTW_CHECK_SIZE(WarpSafeTagRoot, 0x40);

} // namespace uking::ai
