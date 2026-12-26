// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiGuardianMiniBeamAttack.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianMiniBeamToExplosives : public GuardianMiniBeamAttack {
  public:
    void calc_();

  protected:
    BOTW_PAD(0x1b0, 0x04);
    gptr<void> mExplosiveMgr{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniBeamToExplosives, mExplosiveMgr, 0x1b4);
    }
};
BOTW_CHECK_SIZE(GuardianMiniBeamToExplosives, 0x1b8);

} // namespace uking::ai
