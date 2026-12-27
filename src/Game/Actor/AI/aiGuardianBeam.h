// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianBeam : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mBlastDist_s{};
    gptr<void> mBlastObjA{};
    gptr<void> mBlastObjB{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianBeam, mBlastDist_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianBeam, mBlastObjA, 0x24);
        BOTW_CHECK_OFFSET(GuardianBeam, mBlastObjB, 0x28);
    }
};
BOTW_CHECK_SIZE(GuardianBeam, 0x2c);

} // namespace uking::ai
