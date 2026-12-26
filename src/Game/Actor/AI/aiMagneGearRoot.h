// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MagneGearRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<s32> mGrabFrames{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(MagneGearRoot, mGrabFrames, 0x20); }
};
BOTW_CHECK_SIZE(MagneGearRoot, 0x24);

} // namespace uking::ai
