// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsElectricWeakPointWait : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mHitState[0x14]{};
    u8 mTargetLink[0x0c]{};
    u8 mMsgContext[0x2c]{};
    be<s32> mPartIndex{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsElectricWeakPointWait, mHitState, 0x10);
        BOTW_CHECK_OFFSET(RemainsElectricWeakPointWait, mTargetLink, 0x24);
        BOTW_CHECK_OFFSET(RemainsElectricWeakPointWait, mMsgContext, 0x30);
        BOTW_CHECK_OFFSET(RemainsElectricWeakPointWait, mPartIndex, 0x5c);
    }
};
BOTW_CHECK_SIZE(RemainsElectricWeakPointWait, 0x60);

} // namespace uking::action
