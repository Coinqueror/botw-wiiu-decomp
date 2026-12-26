// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonMessage.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void OpenDungeonMessage::loadParams_() { getDynamicParam(&mMessageId_d, "MessageId"); }

bool OpenDungeonMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fbcu, 0x10489fc0u, 0x1008b450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b430u>>(type);
}

void OpenDungeonMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* ui_mgr = detail::readGlobalPtr(ui_detail::kUiManagerPtrAddr);
    if (!ui_mgr) {
        detail::setFailed(this);
        return;
    }
    botw::GuestLocal<sead::SafeString> colon(sead::SafeString::fromGuestAddr(0x1008b4c8u));
    const s32 sep = ui_detail::findLastSubstring(mMessageId_d, *colon);
    if (sep <= 0) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::FixedSafeString<256>> file_name;
    ui_detail::initFixedSafeString(file_name, 0x1008b490u, true);
    ui_detail::copySafeStringIntoFixed(file_name.ptr(), mMessageId_d, 0x1008b490u, 0x1008b490u,
                                       sep);

    mMessageId_d.callAssureTermination();
    botw::GuestLocal<sead::SafeString> label_name(sead::SafeString(mMessageId_d.cstr() + sep + 1));
    botw::abi::call<void>(ui_detail::kOpenTitleOrMessageAddr, ui_mgr, file_name.ptr(),
                          label_name.ptr(), detail::globalPtr(0x10549fecu),
                          detail::globalPtr(0x10549fecu), 0u);
}

void OpenDungeonMessage::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x1047b054u);
    if (gval_3 == nullptr) {
        detail::setFailed(this);
        return;
    }
    u32 res_4 = botw::abi::call<u32>(0x035fdb24u, gval_3);
    if (res_4 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02346a58, &OpenDungeonMessage::enter_);
BOTW_EXPORT(0x02346d6c, &OpenDungeonMessage::calc_);
BOTW_EXPORT(0x023469fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02346e0c, &OpenDungeonMessage::loadParams_);
BOTW_EXPORT(0x023475b0, &OpenDungeonMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
