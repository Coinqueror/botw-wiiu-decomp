// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenEnduranceFloorNumber.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

OpenEnduranceFloorNumber* OpenEnduranceFloorNumber::construct(OpenEnduranceFloorNumber* self,
                                                              const InitArg* arg) {
    if (!self) {
        self = static_cast<OpenEnduranceFloorNumber*>(detail::allocObject(0x30u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1008bdf0u);
    for (s32 off = 0x10; off < 0x30; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

void OpenEnduranceFloorNumber::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
    getDynamicParam(&mGameDataIntFloorNum_d, "GameDataIntFloorNum");
}

bool OpenEnduranceFloorNumber::init_(sead::Heap* heap) { return true; }

void OpenEnduranceFloorNumber::leave_() {}

bool OpenEnduranceFloorNumber::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fe4u, 0x10489fe8u, 0x1008bd24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008bd14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008bd04u>>(type);
}

void OpenEnduranceFloorNumber::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* ui_mgr = detail::readGlobalPtr(ui_detail::kUiManagerPtrAddr);
    if (!ui_mgr || mLabelName_d.cstr()[0] == ui_detail::nullChar()) {
        detail::setFailed(this);
        return;
    }
    void* gdt = detail::readGlobalPtr(ui_detail::kGameDataManagerPtrAddr);
    if (!gdt) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::GuestLocal<be<s32>> floor_num(0);
    botw::abi::call<void>(0x0320fadcu, detail::readPtr(detail::readPtr(gdt, 0x710), 0),
                          floor_num.ptr(), &mGameDataIntFloorNum_d,
                          detail::readField<u8>(gdt, 0x714), 1u);

    botw::GuestLocal<sead::FixedSafeString<256>> base_label;
    ui_detail::initFixedSafeString(base_label);
    ui_detail::copySafeStringIntoFixed(base_label.ptr(), mLabelName_d, 0x1008bd34u, 0x1008bd64u);

    botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x1008bd9cu));
    botw::GuestLocal<sead::FixedSafeString<256>> formatted_label;
    ui_detail::initFixedSafeString(formatted_label);
    ui_detail::copySafeStringIntoFixed(formatted_label.ptr(), *empty_str, 0x1008bd34u, 0x1008bd64u);

    mLabelName_d.callAssureTermination();
    botw::abi::call<void>(ui_detail::kSafeStringFormatAddr, formatted_label.ptr(),
                          detail::globalPtr(0x1008bda0u), mLabelName_d.cstr(),
                          static_cast<s32>(*floor_num));

    botw::abi::call<void>(ui_detail::kOpenSmallTitleAddr, ui_mgr, &mMstxt_s, base_label.ptr(),
                          &mSubMstxt_d, formatted_label.ptr());
}

void OpenEnduranceFloorNumber::calc_() {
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

BOTW_EXPORT(0x0234aab4, &OpenEnduranceFloorNumber::construct);
BOTW_EXPORT(0x0234ac2c, &OpenEnduranceFloorNumber::enter_);
BOTW_EXPORT(0x0234aef0, &OpenEnduranceFloorNumber::calc_);
BOTW_EXPORT(0x0234af90, &OpenEnduranceFloorNumber::loadParams_);

BOTW_EXPORT(0x0234abd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234ac24, &OpenEnduranceFloorNumber::init_);
BOTW_EXPORT(0x0234af8c, &OpenEnduranceFloorNumber::leave_);
BOTW_EXPORT(0x0234b9bc, &OpenEnduranceFloorNumber::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
