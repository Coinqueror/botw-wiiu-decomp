// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianMiniNoWeaponSelect : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    gptr<const be<bool>> mKeepCurrent_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniNoWeaponSelect, mKeepCurrent_s, 0x20);
    }
};
BOTW_CHECK_SIZE(GuardianMiniNoWeaponSelect, 0x24);

} // namespace uking::ai
