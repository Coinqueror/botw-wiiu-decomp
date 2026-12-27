// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsElectricWeakPointWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

namespace {

constexpr u32 kPartNameTableAddr = 0x104bcae8u;
constexpr u32 kPartPrefixAddr = 0x104bcabcu;

void queryAndLinkTarget(void* target_link, const gptr<ksys::act::Actor>& actor,
                        const char* empty_str) {
    void* search_mgr = detail::readGlobalPtr(0x1047c244u);
    if (search_mgr == nullptr)
        return;
    if (botw::abi::call<u32>(0x0378da88u, target_link) != 0u)
        return;

    botw::GuestLocal<detail::LocalStorage<0x30>> pos;
    botw::GuestLocal<be<u32>> found_proc(0u);
    botw::abi::call<void>(0x033927c8u, pos.ptr(), empty_str, detail::ptrOf(actor), found_proc.ptr(),
                          detail::globalPtr(0x10549dd0u));

    botw::GuestLocal<detail::LocalStorage<4>> count_arg;
    detail::writeField<u32>(count_arg.ptr(), 0x00, 8u);

    botw::GuestLocal<detail::LocalStorage<16>> filter;
    detail::writeGuestPtr(filter.ptr(), 0x00, 0x10092d20u);
    detail::writeGuestPtr(filter.ptr(), 0x04, detail::guestAddrOf(pos.ptr()));
    detail::writeField<u16>(filter.ptr(), 0x08, 0u);
    detail::writeField<u16>(filter.ptr(), 0x0a, 0xffffu);
    detail::writeGuestPtr(filter.ptr(), 0x0c, 0x03392aa4u);

    botw::abi::call<void>(0x0378fb68u, search_mgr, detail::globalPtr(0x104bcc44u), filter.ptr(),
                          count_arg.ptr());
    const u32 target_id = static_cast<u32>(*found_proc);
    if (target_id != 0u) {
        botw::abi::call<void>(0x0378dce8u, target_link, target_id, 0u);
    }
}

void sendWeakpointBreakMsg(void* msg_ctx, bool has_target, void* actor_target,
                           void* unlock_mgr = nullptr) {
    botw::GuestLocal<detail::LocalStorage<12>> handle;
    detail::writeField<u8>(handle.ptr(), 0x00, 0u);
    detail::writeField<u32>(handle.ptr(), 0x04, 0u);
    detail::writeField<u8>(handle.ptr(), 0x08, 0u);
    if (has_target) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), actor_target);
    }
    if (unlock_mgr != nullptr) {
        botw::abi::call<void>(0x030bb69cu, unlock_mgr);
    }
    botw::GuestLocal<be<u32>> msg_id(0x08000088u);
    void* msg_obj = botw::abi::call<void*>(0x030e0414u, handle.ptr());
    botw::abi::call<void>(0x037d6ab8u, msg_ctx, msg_obj, msg_id.ptr(), 0u, 1u);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

} // namespace

bool RemainsElectricWeakPointWait::init_(sead::Heap* heap) {
    (void)heap;
    const u32 name_cstr = botw::abi::call<u32>(0x0379a190u, detail::ptrOf(mActor));
    if (name_cstr == 0u)
        return true;

    botw::GuestLocal<sead::SafeString> actor_name;
    detail::writeField<u32>(actor_name.ptr(), 0x00, name_cstr);
    detail::writeGuestPtr(actor_name.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);

    const u8 nul = horse_detail::nullByte();
    for (s32 i = 0; i < 4; ++i) {
        auto* entry =
            detail::globalPtr<sead::SafeString>(kPartNameTableAddr + static_cast<u32>(i) * 8u);
        entry->callAssureTermination();
        const char* suffix = entry->cstr();
        s32 suffix_len = 0;
        while (suffix_len < 0x80000 && static_cast<u8>(suffix[suffix_len]) != nul) {
            ++suffix_len;
        }
        if (suffix_len == 0) {
            mPartIndex = i;
            return true;
        }

        actor_name->callAssureTermination();
        const char* full = actor_name->cstr();
        s32 full_len = 0;
        while (full_len < 0x80000 && static_cast<u8>(full[full_len]) != nul) {
            ++full_len;
        }
        if (full_len < suffix_len)
            continue;

        const s32 start = full_len - suffix_len;
        bool match = true;
        for (s32 k = 0; k < suffix_len; ++k) {
            if (static_cast<u8>(full[start + k]) != static_cast<u8>(suffix[k])) {
                match = false;
                break;
            }
        }
        if (match) {
            mPartIndex = i;
            return true;
        }
    }
    return true;
}

void RemainsElectricWeakPointWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x3fc);
    if (comp != nullptr) {
        if (detail::readGlobal<u32>(0x10486254u) == 0u) {
            detail::writeGlobal<u32>(0x10486254u, 1u);
            detail::writeGuestPtr(detail::globalPtr(0x10486510u), 0x00, 0x10092cb8u);
        }
        if (detail::vcallAt<u32>(comp, 0x1c, 0x0c, detail::globalPtr(0x10486510u)) != 0u) {
            detail::vcallAt<void>(comp, 0x1c, 0x5c, 0u, mHitState);
        }
    }

    void* search_mgr = detail::readGlobalPtr(0x1047c244u);
    if (search_mgr != nullptr && botw::abi::call<u32>(0x0378da88u, mTargetLink) == 0u) {
        botw::GuestLocal<detail::LocalStorage<0x30>> pos;
        botw::GuestLocal<be<u32>> found_proc(0u);
        botw::abi::call<void>(0x033927c8u, pos.ptr(), horse_detail::rodataStr<0x10092d64u>(""),
                              detail::ptrOf(mActor), found_proc.ptr(),
                              detail::globalPtr(0x10549dd0u));

        botw::GuestLocal<detail::LocalStorage<4>> count_arg;
        detail::writeField<u32>(count_arg.ptr(), 0x00, 8u);

        botw::GuestLocal<detail::LocalStorage<16>> filter;
        detail::writeGuestPtr(filter.ptr(), 0x00, 0x10092d20u);
        detail::writeGuestPtr(filter.ptr(), 0x04, detail::guestAddrOf(pos.ptr()));
        detail::writeField<u16>(filter.ptr(), 0x08, 0u);
        detail::writeField<u16>(filter.ptr(), 0x0a, 0xffffu);
        detail::writeGuestPtr(filter.ptr(), 0x0c, 0x03392aa4u);

        botw::abi::call<void>(0x0378fb68u, search_mgr, detail::globalPtr(0x104bcc44u), filter.ptr(),
                              count_arg.ptr());
        const u32 target_id = static_cast<u32>(*found_proc);
        if (target_id != 0u) {
            botw::abi::call<void>(0x0378dce8u, mTargetLink, target_id, 0u);
        }
    }

    const s32 part_idx = static_cast<s32>(mPartIndex);
    if (part_idx >= 0) {
        void* game_data = detail::readGlobalPtr(0x1046d5b0u);
        if (game_data != nullptr) {
            auto* prefix = detail::globalPtr<sead::SafeString>(kPartPrefixAddr);
            prefix->callAssureTermination();
            const u32 prefix_cstr = detail::readGlobal<u32>(kPartPrefixAddr);

            const u32 clamped = static_cast<u32>(part_idx) < 4u ? static_cast<u32>(part_idx) : 0u;
            auto* suffix = detail::globalPtr<sead::SafeString>(kPartNameTableAddr + clamped * 8u);
            suffix->callAssureTermination();
            const u32 suffix_cstr = detail::readGlobal<u32>(kPartNameTableAddr + clamped * 8u);

            botw::GuestLocal<detail::LocalStorage<44>> flag_name;
            botw::abi::call<void>(0x02377134u, flag_name.ptr(),
                                  horse_detail::rodataStr<0x10092d5cu>("%s_%s"), prefix_cstr,
                                  suffix_cstr);
            botw::GuestLocal<be<u32>> out_val(0u);
            void* holder = detail::readPtr(game_data, 0x710);
            const u8 flag_byte = detail::readField<u8>(game_data, 0x714);
            botw::abi::call<void>(0x0320fadcu, detail::readPtr(holder, 0x00), out_val.ptr(),
                                  flag_name.ptr(), flag_byte, 1u);
            if (be<u32>* dst = detail::vcallAt<be<u32>*>(detail::ptrOf(mActor), 0xe8, 0x2bc)) {
                *dst = static_cast<u32>(*out_val);
            }
        }
    }

    botw::abi::call<void>(0x02c1b560u, detail::ptrOf(mActor), 1u);
}

void RemainsElectricWeakPointWait::calc_() {
    if (botw::abi::call<u32>(0x0378da88u, mTargetLink) == 0u) {
        queryAndLinkTarget(mTargetLink, mActor, horse_detail::rodataStr<0x10092d88u>(""));
    }
    botw::abi::call<void>(0x02376788u, this);

    void* comp = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (comp == nullptr)
        return;
    if (detail::vcallAt<s32>(comp, 0x1c, 0x24) <= 0)
        return;

    be<s32>* hp = detail::vcallAt<be<s32>*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    if (static_cast<s32>(*hp) > 0) {
        botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor),
                              horse_detail::rodataStr<0x10092da8u>("WeakpointAttack_BL"), 0u);
        return;
    }

    botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor),
                          horse_detail::rodataStr<0x10092d98u>("WeakpointBreak"), 0u);
    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                          horse_detail::rodataStr<0x10092d8cu>("Disappear"), 2u, 0u);

    if (botw::abi::call<u32>(0x0378da88u, mTargetLink) == 0u)
        return;

    if (detail::readField<s32>(mTargetLink, 0x04) == -1) {
        sendWeakpointBreakMsg(mMsgContext, true, nullptr);
        return;
    }

    void* mgr = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(mTargetLink, 0x00));
    void* obj = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(mTargetLink, 0x00),
                                       detail::readField<s32>(mTargetLink, 0x04),
                                       detail::readField<u8>(mTargetLink, 0x08));
    const bool has_obj = obj != nullptr;
    if (obj != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGuestPtr(detail::globalPtr(0x10485cdcu), 0x00, 0x10092c50u);
        }
        if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
            obj = nullptr;
        }
    }
    sendWeakpointBreakMsg(mMsgContext, has_obj, obj, mgr);
}

bool RemainsElectricWeakPointWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a238u, 0x1048a23cu, 0x10092c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10092b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092b60u>>(type);
}

BOTW_EXPORT(0x023763c0, &RemainsElectricWeakPointWait::init_);
BOTW_EXPORT(0x02376540, &RemainsElectricWeakPointWait::enter_);
BOTW_EXPORT(0x023769d4, &RemainsElectricWeakPointWait::calc_);
BOTW_EXPORT(0x0237774c, &RemainsElectricWeakPointWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
