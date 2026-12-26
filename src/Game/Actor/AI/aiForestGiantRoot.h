// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ForestGiantRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x110]{};
    gptr<const u8> mCollisionFlag_s{};
    u8 mPad134[0x24]{};
    gptr<gptr<void>> mSubobjectSlot{};
    u8 mSubobject[0x1bc]{};
    u8 mBodyState[0x10]{};
    u8 mActivePartMask{};
    u8 mPad329[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantRoot, mCollisionFlag_s, 0x130);
        BOTW_CHECK_OFFSET(ForestGiantRoot, mSubobjectSlot, 0x158);
        BOTW_CHECK_OFFSET(ForestGiantRoot, mSubobject, 0x15c);
        BOTW_CHECK_OFFSET(ForestGiantRoot, mBodyState, 0x318);
        BOTW_CHECK_OFFSET(ForestGiantRoot, mActivePartMask, 0x328);
    }
};
BOTW_CHECK_SIZE(ForestGiantRoot, 0x32c);

} // namespace uking::ai
