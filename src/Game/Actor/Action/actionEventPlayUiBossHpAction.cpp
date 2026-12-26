// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiBossHpAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void EventPlayUiBossHpAction::loadParams_() { getDynamicParam(&mClipIndex_d, "ClipIndex"); }

bool EventPlayUiBossHpAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488428u, 0x1048842cu, 0x1003fd48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003fd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003fd28u>>(type);
}

namespace {

constexpr u32 kBossHpScreenIndex = 37u;
constexpr u32 kBossHpGuardAddr = 0x10486700u;
constexpr u32 kBossHpRttiAddr = 0x10486f80u;
constexpr u32 kBossHpTypeNodeAddr = 0x1003fde0u;

struct BossGaugeInfo {
    sead::Vector3f mPos{};
    be<u32> mHp{};
    be<s32> mMaxHp{};
    sead::FixedSafeString<64> mName{};
    be<u32> mId{};
    sead::SafeString mGaugeType{};
    u8 mFlagA{};
    u8 mFlagB{};
    u8 mPad[2]{};
};
BOTW_CHECK_OFFSET(BossGaugeInfo, mHp, 0x0c);
BOTW_CHECK_OFFSET(BossGaugeInfo, mMaxHp, 0x10);
BOTW_CHECK_OFFSET(BossGaugeInfo, mName, 0x14);
BOTW_CHECK_OFFSET(BossGaugeInfo, mId, 0x60);
BOTW_CHECK_OFFSET(BossGaugeInfo, mGaugeType, 0x64);
BOTW_CHECK_OFFSET(BossGaugeInfo, mFlagA, 0x6c);
BOTW_CHECK_OFFSET(BossGaugeInfo, mFlagB, 0x6d);

struct ActorHandleStorage {
    u8 mFlag{};
    u8 mPad[3]{};
    gptr<void> mProc{};
    u8 mExtra{};
    u8 mPad2[3]{};
};

} // namespace

void EventPlayUiBossHpAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e181e0u, 0u, 1.0f);
    void* ui = ui_detail::acquireUiScreen(kBossHpScreenIndex, kBossHpGuardAddr, kBossHpRttiAddr,
                                          kBossHpTypeNodeAddr);
    mBossHpUi = ui;
    if (!ui) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x033924c4u, kBossHpScreenIndex, 0u);
    ui = ui_detail::acquireUiScreen(kBossHpScreenIndex, kBossHpGuardAddr, kBossHpRttiAddr,
                                    kBossHpTypeNodeAddr);
    mBossHpUi = ui;
    if (!ui) {
        detail::setFailed(this);
        return;
    }

    const s32 clip_index = static_cast<s32>(*mClipIndex_d);
    void* event_mgr = detail::readGlobalPtr(ui_detail::kEventManagerPtrAddr);
    if (clip_index >= 0) {
        const f32 rate = botw::abi::call<f32>(0x031ca398u, event_mgr, clip_index);
        detail::vcallAt<void>(mBossHpUi, 0x0c, 0x24c, rate);
    } else {
        detail::vcallAt<void>(ui, 0x0c, 0x2c, 1u);
    }

    botw::GuestLocal<ActorHandleStorage> handle;
    botw::GuestLocal<sead::SafeString> boss_name(
        sead::SafeString::fromGuestAddr(detail::readGlobal<u32>(0x10463064u)));
    void* src_handle = botw::abi::call<void*>(0x031ca5b0u, event_mgr, boss_name.ptr(),
                                              detail::globalPtr(0x10549fecu));
    if (src_handle) {
        if (detail::readField<s32>(src_handle, 0x04) == -1) {
            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
        } else {
            void* proc_mgr = detail::readPtr(src_handle, 0x00);
            void* lock = botw::abi::call<void*>(0x0378d87cu, proc_mgr);
            void* actor = botw::abi::call<void*>(0x0378d8dcu, proc_mgr,
                                                 detail::readField<s32>(src_handle, 0x04),
                                                 detail::readField<u8>(src_handle, 0x08));
            if (actor) {
                actor =
                    ui_detail::ensureActorRttiAndCheck(actor, ui_detail::kActorRttiGuardAddr,
                                                       ui_detail::kActorRttiSlotAddr, 0x1003fdc0u);
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), actor);
            }
            if (lock)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        if (detail::ptrOf(handle->mProc) != nullptr) {
            mBossGaugeId = botw::abi::call<u32>(0x030e08e8u, handle.ptr());
        } else {
            mBossGaugeId = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
        }
    } else {
        mBossGaugeId = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    }

    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
    mPrevGaugeRate = -1;
}

void EventPlayUiBossHpAction::calc_() {
    if (!ui_detail::isActionActive(this))
        return;

    void* cur_ui = ui_detail::acquireUiScreen(kBossHpScreenIndex, kBossHpGuardAddr, kBossHpRttiAddr,
                                              kBossHpTypeNodeAddr);
    void* ui = detail::ptrOf(mBossHpUi);
    if (cur_ui != ui) {
        detail::setFailed(this);
        return;
    }

    const s32 clip_index = static_cast<s32>(*mClipIndex_d);
    if (clip_index < 0) {
        if (botw::abi::call<u32>(0x03a3e880u, ui) != 0u)
            detail::setFinished(this);
        return;
    }

    if (!ui_detail::ensureRttiAndCheck(ui, 0x0c, 0x10486734u, 0x10488424u, 0x1003fe00u) || !ui)
        return;

    void* event_mgr = detail::readGlobalPtr(ui_detail::kEventManagerPtrAddr);
    const f32 rate_f = botw::abi::call<f32>(0x031ca378u, event_mgr, clip_index);
    s32 rate = detail::floatToS32(rate_f);
    if (rate < 0)
        rate = 0;

    botw::GuestLocal<sead::SafeString> flag_name(sead::SafeString::fromGuestAddr(0x10040038u));
    if (botw::abi::call<u32>(0x02e1dbd8u, flag_name.ptr()) != 0u)
        mPrevGaugeRate = rate;

    botw::GuestLocal<BossGaugeInfo> info;
    info->mPos = sead::Vector3f(0.0f, 0.0f, 0.0f);
    info->mHp = 0u;
    info->mMaxHp = 0;
    info->mName.mStringTop = info->mName.mBuffer;
#if BOTW_GUEST_LAYOUT
    info->mName.mVtable = gptr<const void>::from_raw(ui_detail::kFixedSafeStringVtblAddr);
#endif
    info->mName.mBufferSize = 64;
    botw::abi::call<void>(ui_detail::kFixedSafeStringInitAddr, &info->mName);
    info->mName.mBuffer[0] = ui_detail::nullChar();
    info->mId = 0xffffffffu;
    info->mGaugeType = sead::SafeString::fromGuestAddr(ui_detail::kNullCharAddr);
    info->mFlagA = 0u;
    info->mFlagB = 0u;

    botw::GuestLocal<sead::SafeString> event_name(sead::SafeString::fromGuestAddr(0x10040028u));
    ui_detail::copySafeStringIntoFixed(&info->mName, *event_name, 0x1003fd88u, 0x1003fd88u);

    info->mMaxHp = 4000;
    const f32 ratio = botw::abi::call<f32>(0x02e181d0u, 0u);
    const f32 hp_f = 4000.0f * ratio;
    if (hp_f < 2147483648.0f) {
        info->mHp = static_cast<u32>(detail::floatToS32(hp_f));
    } else {
        info->mHp = static_cast<u32>(detail::floatToS32(hp_f - 2147483648.0f)) + 0x80000000u;
    }
    info->mId = mBossGaugeId;

    botw::GuestLocal<sead::SafeString> gauge_type(sead::SafeString::fromGuestAddr(0x10040050u));
    botw::abi::call<void>(0x030b0cb8u, &info->mGaugeType, gauge_type.ptr());

    const s32 prev = static_cast<s32>(mPrevGaugeRate);
    const f32 delta = (prev < 0) ? 0.0f : static_cast<f32>(rate - prev);
    botw::abi::call<void>(0x02fbd324u, ui, info.ptr(), delta);
}

void EventPlayUiBossHpAction::leave_() {
    void* ptr_1 = detail::readPtr(this, 0x14);
    detail::vcallAt<void>(ptr_1, 0xc, 0x264);
}

BOTW_EXPORT(0x021b0110, &EventPlayUiBossHpAction::enter_);
BOTW_EXPORT(0x021b0424, &EventPlayUiBossHpAction::calc_);
BOTW_EXPORT(0x021b0878, &EventPlayUiBossHpAction::leave_);
BOTW_EXPORT(0x021b00b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b088c, &EventPlayUiBossHpAction::loadParams_);
BOTW_EXPORT(0x021b161c, &EventPlayUiBossHpAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
