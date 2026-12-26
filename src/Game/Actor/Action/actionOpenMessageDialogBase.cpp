// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMessageDialogBase.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void OpenMessageDialogBase::loadParams_() {
    getDynamicParam(&mCloseDialogOption_d, "CloseDialogOption");
    getDynamicParam(&mMessageOpenDelayTime_d, "MessageOpenDelayTime");
    getDynamicParam(&mIsCloseMessageDialog_d, "IsCloseMessageDialog");
    getDynamicParam(&mIsBecomingSpeaker_d, "IsBecomingSpeaker");
    getDynamicParam(&mIsOverWriteLabelActorName_d, "IsOverWriteLabelActorName");
    getDynamicParam(&mIsWaitAS_d, "IsWaitAS");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool OpenMessageDialogBase::init_(sead::Heap* heap) { return true; }

bool OpenMessageDialogBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a01cu, 0x1048a020u, 0x1008c998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c910u>>(type);
}

void OpenMessageDialogBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kEventFlagMaskAddr = 0x10580104u;
    constexpr u32 kTalkMgrPtrAddr = 0x1046407cu;
    constexpr u32 kCanCloseTalkAddr = 0x032bd4dcu;
    constexpr u32 kBecomeSpeakerAddr = 0x02dc8934u;
    constexpr u32 kIsMessageOpenAddr = 0x035fd78cu;
    constexpr u32 kCloseMessageAddr = 0x035feca4u;
    constexpr u32 kIsSubWindowOpenAddr = 0x035fd7c8u;
    constexpr u32 kCloseSubWindowAddr = 0x035fede0u;

    mIsTalkClosed = 0u;
    mIsFinishedFlag = 0u;
    mIsMessageOpened = 0u;
    mHasOpenDelay = 0u;
    mHasEnteredSub = 0u;

    const u32 flags = detail::readGlobal<u32>(kEventFlagMaskAddr);
    detail::writeGlobal<u32>(kEventFlagMaskAddr, flags & ~0x6u);

    void* talk_mgr = detail::readGlobalPtr(kTalkMgrPtrAddr);
    void* ui_mgr = detail::readGlobalPtr(ui_detail::kUiManagerPtrAddr);
    if (botw::abi::call<u32>(kCanCloseTalkAddr, detail::addOffset(talk_mgr, 0x74),
                             detail::ptrOf(mActor)) == 0u &&
        ui_mgr != nullptr && botw::abi::call<u32>(kIsMessageOpenAddr, ui_mgr) != 0u) {
        mIsTalkClosed = 1u;
        botw::abi::call<void>(kCloseMessageAddr, ui_mgr, 0u);
    }

    if (detail::readBool(*mIsBecomingSpeaker_d)) {
        botw::abi::call<void>(kBecomeSpeakerAddr, detail::readGlobalPtr(kTalkMgrPtrAddr),
                              detail::ptrOf(mActor));
    }

    if (ui_mgr != nullptr && botw::abi::call<u32>(kIsSubWindowOpenAddr, ui_mgr) != 0u) {
        botw::abi::call<void>(kCloseSubWindowAddr, ui_mgr, 0u);
    }

    const s32 delay_time = static_cast<s32>(*mMessageOpenDelayTime_d);
    if (delay_time > 0) {
        const char* as_name = detail::vcallAt<const char*>(this, 0x0c, 0x104);
        botw::GuestLocal<sead::SafeString> name{sead::SafeString(as_name)};
        if (as_name[0] != ui_detail::nullChar()) {
            name->callAssureTermination();
            botw::GuestLocal<sead::SafeString> copy(sead::SafeString(name->cstr()));
            detail::vcallAt<void>(this, 0x0c, 0x10c, copy.ptr());
            mHasOpenDelay = 1u;
        }
        mDelayTimer = static_cast<f32>(delay_time);
    } else {
        mDelayTimer = 0.0f;
    }
}

void OpenMessageDialogBase::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x44);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        if (val_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0370e02cu, val_2);
        return;
    } else {
        u32 res_3 =
            botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_3);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        if (val_4 == 0) {
            return;
        }
        botw::abi::call<void>(0x0370e02cu, val_4);
        return;
    }
}

BOTW_EXPORT(0x0234ff78, &OpenMessageDialogBase::enter_);
BOTW_EXPORT(0x02351034, &OpenMessageDialogBase::leave_);
BOTW_EXPORT(0x02351094, &OpenMessageDialogBase::loadParams_);

BOTW_EXPORT(0x0234ff70, &OpenMessageDialogBase::init_);
BOTW_EXPORT(0x023520e8, &OpenMessageDialogBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
