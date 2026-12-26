// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaInOutSendMessage : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    struct HandleList {
        be<s32> mCount{};
        gptr<void> mBuffer{};
    };
    BOTW_CHECK_SIZE(HandleList, 0x08);

    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mBufferNum_s{};
    HandleList mLists[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AreaInOutSendMessage, mBufferNum_s, 0x1c);
        BOTW_CHECK_OFFSET(AreaInOutSendMessage, mLists, 0x20);
    }
};
BOTW_CHECK_SIZE(AreaInOutSendMessage, 0x30);

} // namespace uking::action
