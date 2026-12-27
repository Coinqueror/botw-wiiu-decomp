// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRodeo : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<s32> mSootheCount{};
    u8 mStateFlags{};
    BOTW_PAD(0x15, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRodeo, mSootheCount, 0x10);
        BOTW_CHECK_OFFSET(HorseRodeo, mStateFlags, 0x14);
    }
};
BOTW_CHECK_SIZE(HorseRodeo, 0x18);

} // namespace uking::action
