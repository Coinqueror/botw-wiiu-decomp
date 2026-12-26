// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenGetDemoDialog : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsInvalidOpenPouch_d{};
    gptr<be<bool>> mUseLastTryGetItemName_d{};
    gptr<be<bool>> mEnableMultiGet_d{};
    sead::SafeString mTargetActorName_d{};
    u8 mIsWaitingClose{};
    u8 mHasOpenedDialog{};
    BOTW_PAD(0x26, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenGetDemoDialog, mIsInvalidOpenPouch_d, 0x10);
        BOTW_CHECK_OFFSET(OpenGetDemoDialog, mUseLastTryGetItemName_d, 0x14);
        BOTW_CHECK_OFFSET(OpenGetDemoDialog, mEnableMultiGet_d, 0x18);
        BOTW_CHECK_OFFSET(OpenGetDemoDialog, mTargetActorName_d, 0x1c);
        BOTW_CHECK_OFFSET(OpenGetDemoDialog, mIsWaitingClose, 0x24);
        BOTW_CHECK_OFFSET(OpenGetDemoDialog, mHasOpenedDialog, 0x25);
    }
};
BOTW_CHECK_SIZE(OpenGetDemoDialog, 0x28);

} // namespace uking::action
