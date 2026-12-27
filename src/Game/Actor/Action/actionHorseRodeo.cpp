// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRodeo.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

bool HorseRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489598u, 0x1048959cu, 0x1006f8e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f8c0u>>(type);
}

void HorseRodeo::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x41c);
    if (!comp) {
        detail::setFailed(this);
        return;
    }

    const u32 st = detail::readField<u32>(comp, 0x108);
    const bool state_bit3 = (st & 0x8u) != 0u;
    const bool state_bits3_5 = (st & 0x28u) != 0u;
    bool keep_rodeo = false;
    if (detail::readPtr(actor, 0xfc) == nullptr) {
        void* sub4fc = detail::readPtr(actor, 0x4fc);
        if ((sub4fc == nullptr || ((detail::readField<u32>(sub4fc, 0x00) >> 17) & 1u) == 0u) &&
            !state_bit3 && !state_bits3_5) {
            keep_rodeo = true;
        }
    }

    if (!keep_rodeo) {
        const bool flag1_off = (mStateFlags & 2u) == 0u;
        botw::abi::call<void>(0x0330beacu, actor, flag1_off ? 1u : 0u, state_bit3 ? 1u : 0u,
                              state_bits3_5 ? 1u : 0u);
        mStateFlags = static_cast<u8>(mStateFlags | 2u);
        return;
    }

    if ((mStateFlags & 2u) != 0u) {
        botw::abi::call<void>(0x03713060u, as_list, 1u, 0u, 0.0f);
        const u32 comp_bits = detail::readField<u32>(comp, 0x00);
        const u32 cmd_addr = ((comp_bits >> 11) & 1u) != 0u ? 0x1054d628u : 0x1054d640u;
        botw::abi::call<void>(0x032fe034u, detail::fieldPtr(comp, 0x08),
                              detail::globalPtr(cmd_addr), 0u);
        mStateFlags = 1u;
    }

    botw::abi::call<void>(0x02b11440u, as_list);
    if (void* nav = botw::abi::call<void*>(0x037966a8u, actor)) {
        botw::abi::call<void>(0x03309c1cu, comp, as_list, nav);
    }

    const auto send_event = [actor](const char* event_name) {
        const botw::GuestLocal<sead::SafeString> name(event_name);
        botw::abi::call<void>(0x034de3d0u, detail::readGlobalPtr(0x1046fefcu), name.ptr(),
                              detail::fieldPtr(actor, 0x04));
    };
    const auto update_soothe_count = [this, comp, &send_event] {
        const s8 result = static_cast<s8>(detail::readField<u8>(comp, 0x1e5));
        if (result < 0) {
            horse_detail::copyVec3(comp, 0xd0, horse_detail::kZeroVec3Addr);
            send_event(horse_detail::rodataStr<0x1006f918u>("HorseCaptureFailure"));
            detail::setFailed(this);
        } else {
            mSootheCount = static_cast<s32>(mSootheCount) + static_cast<s32>(result);
            if (static_cast<s32>(mSootheCount) >= botw::abi::call<s32>(0x033088f8u, comp)) {
                detail::setFinished(this);
                send_event(horse_detail::rodataStr<0x1006f904u>("HorseCaptureSuccess"));
            }
        }
        mStateFlags = static_cast<u8>(mStateFlags & ~1u);
    };

    const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
    auto* angry_as = detail::globalPtr<const sead::SafeString>(0x1054d648u);
    if (horse_detail::safeStringEqual(*cur_as, *angry_as)) {
        update_soothe_count();
        return;
    }

    if ((mStateFlags & 1u) == 0u && botw::abi::call<s32>(0x0370e3bcu, as_list, 0u, 0u) != 0) {
        const u32 comp_bits = detail::readField<u32>(comp, 0x00);
        if (((comp_bits >> 11) & 1u) != 0u) {
            botw::abi::call<void>(0x032fe034u, detail::fieldPtr(comp, 0x08), angry_as, 0u);
            update_soothe_count();
            return;
        }
        botw::GuestLocal<be<u32>> a(0u);
        botw::GuestLocal<be<u32>> b(3u);
        botw::abi::call<void>(0x032e1190u, comp, a.ptr(), b.ptr());
        botw::abi::call<void>(0x03713060u, as_list, 10u, 0u, 3.0f);
        send_event(horse_detail::rodataStr<0x1006f904u>("HorseCaptureSuccess"));
        detail::setFinished(this);
        return;
    }

    mStateFlags = static_cast<u8>(mStateFlags & ~1u);
}

void HorseRodeo::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
}

BOTW_EXPORT(0x0229d830, &HorseRodeo::calc_);
BOTW_EXPORT(0x0229dc64, &HorseRodeo::leave_);
BOTW_EXPORT(0x0229d6f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0229dd8c, &HorseRodeo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
