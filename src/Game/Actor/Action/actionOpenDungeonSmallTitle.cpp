// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonSmallTitle.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void OpenDungeonSmallTitle::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
}

bool OpenDungeonSmallTitle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fc4u, 0x10489fc8u, 0x1008b60cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b5fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b5ecu>>(type);
}

void OpenDungeonSmallTitle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* ui_mgr = detail::readGlobalPtr(ui_detail::kUiManagerPtrAddr);
    if (!ui_mgr) {
        detail::setFailed(this);
        return;
    }
    const auto* default_label = botw::abi::call<const sead::SafeString*>(0x02c4fe90u);
    botw::GuestLocal<sead::FixedSafeString<256>> label_a;
    ui_detail::initFixedSafeString(label_a);
    ui_detail::copySafeStringIntoFixed(label_a.ptr(), *default_label, 0x1008b61cu, 0x1008b64cu);

    const auto* default_sub = botw::abi::call<const sead::SafeString*>(0x02c4fe90u);
    botw::GuestLocal<sead::FixedSafeString<256>> label_b;
    ui_detail::initFixedSafeString(label_b);
    ui_detail::copySafeStringIntoFixed(label_b.ptr(), *default_sub, 0x1008b61cu, 0x1008b64cu);

    botw::abi::call<void>(ui_detail::kOpenSmallTitleAddr, ui_mgr, &mMstxt_s, label_a.ptr(),
                          &mSubMstxt_d, label_b.ptr());
}

void OpenDungeonSmallTitle::calc_() {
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
    u32 res_4 = botw::abi::call<u32>(0x035fdbe8u, gval_3);
    if (res_4 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0234778c, &OpenDungeonSmallTitle::enter_);
BOTW_EXPORT(0x023479ac, &OpenDungeonSmallTitle::calc_);
BOTW_EXPORT(0x02347730, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02347a4c, &OpenDungeonSmallTitle::loadParams_);
BOTW_EXPORT(0x0234820c, &OpenDungeonSmallTitle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
