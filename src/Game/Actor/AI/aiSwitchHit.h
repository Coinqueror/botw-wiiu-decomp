// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SwitchHit : public ksys::act::ai::Ai {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mParam20{};
    be<f32> mTimer{};
    u8 mIsActive{};
    u8 mTimerReached{};
    BOTW_PAD(0x2a, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchHit, mParam20, 0x20);
        BOTW_CHECK_OFFSET(SwitchHit, mTimer, 0x24);
        BOTW_CHECK_OFFSET(SwitchHit, mIsActive, 0x28);
        BOTW_CHECK_OFFSET(SwitchHit, mTimerReached, 0x29);
    }
};
BOTW_CHECK_SIZE(SwitchHit, 0x2c);

} // namespace uking::ai
