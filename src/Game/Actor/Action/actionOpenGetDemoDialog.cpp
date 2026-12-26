// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenGetDemoDialog.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void OpenGetDemoDialog::loadParams_() {
    getDynamicParam(&mIsInvalidOpenPouch_d, "IsInvalidOpenPouch");
    getDynamicParam(&mUseLastTryGetItemName_d, "UseLastTryGetItemName");
    getDynamicParam(&mEnableMultiGet_d, "EnableMultiGet");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

bool OpenGetDemoDialog::init_(sead::Heap* heap) { return true; }

bool OpenGetDemoDialog::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fecu, 0x10489ff0u, 0x1008bf10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008bf00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008bef0u>>(type);
}

void OpenGetDemoDialog::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mHasOpenedDialog = 0u;
    mIsWaitingClose = 0u;
}

void OpenGetDemoDialog::calc_() {
    if (!ui_detail::isActionActive(this))
        return;

    void* ui_mgr = detail::readGlobalPtr(ui_detail::kUiManagerPtrAddr);
    if (mIsWaitingClose != 0u) {
        if (botw::abi::call<u32>(0x035fda08u, ui_mgr) == 0u) {
            detail::setFinished(this);
            mFlags.set(Flag_Changeable);
        }
        return;
    }

    if (mHasOpenedDialog != 0u) {
        mIsWaitingClose = static_cast<u8>(botw::abi::call<u32>(0x035fda08u, ui_mgr));
        return;
    }

    if (botw::abi::call<u32>(0x035fda08u, ui_mgr) != 0u) {
        botw::abi::call<void>(0x035ff004u, ui_mgr);
        return;
    }

    if (detail::readBool(*mIsInvalidOpenPouch_d))
        botw::abi::call<void>(0x030786e4u);

    if (detail::readBool(*mUseLastTryGetItemName_d)) {
        if (void* porch = detail::readGlobalPtr(0x10469978u)) {
            void* item = botw::abi::call<void*>(0x02ebf658u, porch);
            if (detail::readField<u8>(item, 0x15) != 0u) {
                const s32 item_type = detail::readField<s32>(item, 0x08);
                auto* item_name = detail::fieldPtr<sead::SafeString>(item, 0x18);
                if (item_type == 8 && detail::readBool(*mEnableMultiGet_d) &&
                    botw::abi::call<s32>(0x02e18f34u, 0u) > 1) {
                    botw::GuestLocal<sead::FixedSafeString<64>> multi_name;
                    ui_detail::initFixedSafeString(multi_name, 0x1008bf50u, true);
                    item_name->callAssureTermination();
                    botw::abi::call<void>(ui_detail::kSafeStringFormatAddr, multi_name.ptr(),
                                          detail::globalPtr(0x1008bf88u), item_name->cstr());
                    botw::abi::call<void>(0x035fe7f4u, ui_mgr, multi_name.ptr());
                    mHasOpenedDialog = 1u;
                    return;
                }
                botw::abi::call<void>(0x035fe7f4u, ui_mgr, item_name);
                mHasOpenedDialog = 1u;
                return;
            }
        }
    }

    botw::abi::call<void>(0x035fe7f4u, ui_mgr, &mTargetActorName_d);
    mHasOpenedDialog = 1u;
}

void OpenGetDemoDialog::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x1047b054u);
    u32 res_2 = botw::abi::call<u32>(0x035fda08u, gval_1);
    if (res_2 == 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x1047b054u);
    botw::abi::call<void>(0x035ff004u, gval_3);
}

BOTW_EXPORT(0x0234bb98, &OpenGetDemoDialog::enter_);
BOTW_EXPORT(0x0234bba8, &OpenGetDemoDialog::calc_);
BOTW_EXPORT(0x0234be18, &OpenGetDemoDialog::leave_);
BOTW_EXPORT(0x0234be58, &OpenGetDemoDialog::loadParams_);

BOTW_EXPORT(0x0234bb3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234bb90, &OpenGetDemoDialog::init_);
BOTW_EXPORT(0x0234cb14, &OpenGetDemoDialog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
