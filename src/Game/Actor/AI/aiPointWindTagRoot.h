// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PointWindTagRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWindDir_m{};
    gptr<const be<f32>> mWindPower_m{};
    BOTW_PAD(0x28, 0x08);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PointWindTagRoot, mWindDir_m, 0x20);
        BOTW_CHECK_OFFSET(PointWindTagRoot, mWindPower_m, 0x24);
    }
};
BOTW_CHECK_SIZE(PointWindTagRoot, 0x30);

} // namespace uking::ai
