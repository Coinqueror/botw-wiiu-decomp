// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WindBoxPlace : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool updateForPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x08);
    gptr<const be<s32>> mWindDir_m{};
    gptr<const be<f32>> mWindPower_m{};
    u8 mSubobject[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WindBoxPlace, mWindDir_m, 0x28);
        BOTW_CHECK_OFFSET(WindBoxPlace, mWindPower_m, 0x2c);
        BOTW_CHECK_OFFSET(WindBoxPlace, mSubobject, 0x30);
    }
};
BOTW_CHECK_SIZE(WindBoxPlace, 0x34);

} // namespace uking::ai
