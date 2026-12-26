// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenMessageDialogBase : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mCloseDialogOption_d{};
    gptr<be<s32>> mMessageOpenDelayTime_d{};
    gptr<be<bool>> mIsCloseMessageDialog_d{};
    gptr<be<bool>> mIsBecomingSpeaker_d{};
    gptr<be<bool>> mIsOverWriteLabelActorName_d{};
    gptr<be<bool>> mIsWaitAS_d{};
    sead::SafeString mMessageId_d{};
    be<f32> mDelayTimer{};
    BOTW_PAD(0x34, 0x0c);
    u8 mIsMessageOpened{};
    u8 mHasOpenDelay{};
    u8 mIsTalkClosed{};
    u8 mIsFinishedFlag{};
    u8 mHasEnteredSub{};
    BOTW_PAD(0x45, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mCloseDialogOption_d, 0x10);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mMessageOpenDelayTime_d, 0x14);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsCloseMessageDialog_d, 0x18);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsBecomingSpeaker_d, 0x1c);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsOverWriteLabelActorName_d, 0x20);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsWaitAS_d, 0x24);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mMessageId_d, 0x28);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mDelayTimer, 0x30);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsMessageOpened, 0x40);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mHasOpenDelay, 0x41);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsTalkClosed, 0x42);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsFinishedFlag, 0x43);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mHasEnteredSub, 0x44);
    }
};
BOTW_CHECK_SIZE(OpenMessageDialogBase, 0x48);

} // namespace uking::action
