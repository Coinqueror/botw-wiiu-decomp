// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIdleAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

namespace {

bool isActorNamedPlayer(const void* actor, u32 ro_addr, const char* literal) {
    auto* name = detail::fieldPtr<const sead::SafeString>(actor, 0x04);
    botw::GuestLocal<sead::SafeString> target;
    detail::writeField<u32>(target.ptr(), 0x00, ro_addr);
    detail::writeField<u32>(target.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
    (void)literal;
#if !BOTW_GUEST_LAYOUT
    *target.ptr() = sead::SafeString(literal);
#endif
    return horse_detail::safeStringEqual(*name, *target.ptr());
}

bool isCurrentEventEqual(u32 ro_addr, const char* literal) {
    void* event_mgr = detail::readGlobalPtr(0x1046d3acu);
    const u32 cur_cstr = botw::abi::call<u32>(0x031ca3a4u, event_mgr);
    botw::GuestLocal<sead::SafeString> cur;
    botw::GuestLocal<sead::SafeString> target;
    detail::writeField<u32>(cur.ptr(), 0x00, cur_cstr);
    detail::writeField<u32>(cur.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
    detail::writeField<u32>(target.ptr(), 0x00, ro_addr);
    detail::writeField<u32>(target.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
    (void)literal;
#if !BOTW_GUEST_LAYOUT
    *target.ptr() = sead::SafeString(literal);
#endif
    return horse_detail::safeStringEqual(*cur.ptr(), *target.ptr());
}

bool isCurrentEventEqual(botw::GuestLocal<sead::SafeString>& cur, u32 ro_addr,
                         const char* literal) {
    botw::GuestLocal<sead::SafeString> target;
    detail::writeField<u32>(target.ptr(), 0x00, ro_addr);
    detail::writeField<u32>(target.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
    (void)literal;
#if !BOTW_GUEST_LAYOUT
    *target.ptr() = sead::SafeString(literal);
#endif
    return horse_detail::safeStringEqual(*cur.ptr(), *target.ptr());
}

} // namespace

void IdleAction::loadParams_() { getDynamicParam(&mDisablePhysics_d, "DisablePhysics"); }

bool IdleAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe04u, 0x104925ecu, 0x10281e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281e20u>>(type);
}

void IdleAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (detail::readBool(*detail::ptrOf(mDisablePhysics_d))) {
        const u32 saved = botw::abi::call<u32>(0x037af7f8u, actor);
        mSavedPhysicsDisabled = static_cast<u8>((saved >> 24) & 0xffu);
    }

    if (!isActorNamedPlayer(actor, 0x1028203cu, "GameROMPlayer"))
        return;
    if (!isCurrentEventEqual(0x1028204cu, "Demo143_4"))
        return;

    void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (ctrl == nullptr)
        return;
    void* zero_vec = detail::globalPtr(0x10549dd0u);
    botw::abi::call<void>(0x0344ae90u, ctrl, zero_vec);
    botw::abi::call<void>(0x0344afc8u, ctrl, zero_vec);
    botw::abi::call<void>(0x0344b964u, ctrl, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8));
    botw::abi::call<void>(0x0344a078u, ctrl);
}

void IdleAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

void IdleAction::leave_() {
    void* actor = detail::ptrOf(mActor);
    if (detail::readBool(*detail::ptrOf(mDisablePhysics_d))) {
        botw::abi::call<void>(0x037af9d8u, actor, &mSavedPhysicsDisabled);
    }

    if (!isActorNamedPlayer(actor, 0x10282058u, "GameROMPlayer"))
        return;

    void* event_mgr = detail::readGlobalPtr(0x1046d3acu);
    const u32 cur_cstr = botw::abi::call<u32>(0x031ca3a4u, event_mgr);
    botw::GuestLocal<sead::SafeString> cur;
    detail::writeField<u32>(cur.ptr(), 0x00, cur_cstr);
    detail::writeField<u32>(cur.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);

    const bool matched = isCurrentEventEqual(cur, 0x10282068u, "Demo143_4") ||
                         isCurrentEventEqual(cur, 0x10282074u, "Demo720_0");
    if (!matched)
        return;

    if (void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344a064u, ctrl);
    }
}

BOTW_EXPORT(0x03115208, &IdleAction::enter_);
BOTW_EXPORT(0x03115444, &IdleAction::calc_);
BOTW_EXPORT(0x031154b4, &IdleAction::leave_);
BOTW_EXPORT(0x031151ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03115708, &IdleAction::loadParams_);
BOTW_EXPORT(0x031161fc, &IdleAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
