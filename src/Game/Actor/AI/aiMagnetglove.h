// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class Magnetglove : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mTargetLink[0x18]{};
    gptr<const char> mBoneName{};
    be<s16> mBoneIdxA{};
    be<s16> mBoneIdxB{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Magnetglove, mTargetLink, 0x20);
        BOTW_CHECK_OFFSET(Magnetglove, mBoneName, 0x38);
        BOTW_CHECK_OFFSET(Magnetglove, mBoneIdxA, 0x3c);
        BOTW_CHECK_OFFSET(Magnetglove, mBoneIdxB, 0x3e);
    }
};
BOTW_CHECK_SIZE(Magnetglove, 0x40);

} // namespace uking::ai
