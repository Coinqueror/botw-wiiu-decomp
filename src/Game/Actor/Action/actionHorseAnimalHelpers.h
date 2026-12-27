// Dual-mode Wii U / native layout helpers for Horse and Animal uking::action classes.
#pragma once

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actorCastView.h"
#include "prim/seadSafeString.h"

namespace uking::action::horse_detail {

constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;
constexpr u32 kHorseRttiGuardAddr = 0x10487250u;
constexpr u32 kHorseRttiSlotAddr = 0x1048724cu;
constexpr u32 kStopCompRttiGuardAddr = 0x104868d0u;
constexpr u32 kStopCompRttiSlotAddr = 0x104868ccu;
constexpr u32 kActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kActorRttiSlotAddr = 0x10485cdcu;

// Returns the string in the game's .rodata under BOTW_GUEST_LAYOUT and the literal otherwise.
template <u32 GuestAddr> inline const char* rodataStr(const char* literal) {
#if BOTW_GUEST_LAYOUT
    (void)literal;
    return botw::guest_to_host<const char>(GuestAddr);
#else
    return literal;
#endif
}

inline u8 nullByte() { return detail::readGlobal<u8>(kNullCharAddr); }

inline bool safeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    rhs.callAssureTermination();
    const char* a = lhs.cstr();
    const char* b = rhs.cstr();
    if (a == b)
        return true;
    const u8 nul = nullByte();
    for (s32 i = 0; i <= 0x80000; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

inline void* checkVtableRtti(void* obj, s32 vptr_offset, u32 guard_addr, u32 type_addr,
                             u32 type_node_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, type_node_addr);
    }
    if (!obj)
        return nullptr;
    if (detail::vcallAt<u32>(obj, vptr_offset, 0x0c, detail::globalPtr<void>(type_addr)) == 0u)
        return nullptr;
    return obj;
}

inline void setAllAsAnimRate(void* actor, u32 desc_addr, f32 rate) {
    s32 idx = 0;
    while (true) {
        void* as_list = detail::readPtr(actor, 0x394);
        const s32 count_94 = detail::readField<s32>(as_list, 0x94);
        if (count_94 < 1) {
            if (idx >= 0)
                break;
        } else {
            void* sub98 = detail::readPtr(as_list, 0x98);
            if (idx >= detail::readField<s32>(sub98, 0x18))
                break;
        }
        struct RawSafeString {
            be<u32> str;
            be<u32> vtbl;
        };
        botw::GuestLocal<RawSafeString> desc;
        desc->str = detail::readGlobal<u32>(desc_addr);
        desc->vtbl = detail::readGlobal<u32>(desc_addr + 4u);
        botw::abi::call<void>(0x0370e720u, as_list, 0u, idx, desc.ptr(), rate);
        ++idx;
    }
}

inline void copyVec3(void* dst, s32 dst_off, u32 src_guest_addr) {
    for (s32 i = 0; i < 3; ++i) {
        detail::writeField<f32>(dst, dst_off + i * 4,
                                detail::readGlobal<f32>(src_guest_addr + static_cast<u32>(i * 4)));
    }
}

inline void enterHorseStop(ksys::act::ai::Action* self, const sead::SafeString& as_name,
                           const be<bool>* enable_throw_off, const sead::SafeString& rb_name,
                           u32 comp_rtti_node, be<f32>* timer_out, gptr<void>* body_out) {
    botw::abi::call<void>(0x023fe95cu, self);
    void* actor = detail::ptrOf(self->mActor);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x424);
    if (comp) {
        if (((detail::readField<u32>(comp, 0x00) >> 2) & 1u) != 0u) {
            botw::abi::call<void>(0x032f981cu, detail::fieldPtr(comp, 0x08));
            const u32 bits = detail::readField<u32>(comp, 0x00);
            detail::writeField<u32>(comp, 0x00, bits & ~4u);
            botw::GuestLocal<be<u32>> a(0u);
            botw::GuestLocal<be<u32>> b(0u);
            botw::abi::call<void>(0x032e1190u, comp, a.ptr(), b.ptr());
        }
        if (static_cast<u8>(*as_name.cstr()) != nullByte()) {
            botw::abi::call<void>(0x032fdfbcu, detail::fieldPtr(comp, 0x08), 0u);
            botw::abi::call<void>(0x032fe034u, detail::fieldPtr(comp, 0x08), &as_name, 0u);
        }
        void* sub = checkVtableRtti(comp, 0xfc, kStopCompRttiGuardAddr, kStopCompRttiSlotAddr,
                                    comp_rtti_node);
        if (sub) {
            botw::abi::call<void>(0x0331e314u, detail::fieldPtr(sub, 0x100));
            detail::writeField<u32>(sub, 0x100, 0x200u);
        }
    }

    if (detail::readBool(*enable_throw_off) && static_cast<u8>(*rb_name.cstr()) != nullByte()) {
        const botw::GuestLocal<sead::SafeString> saddle(rodataStr<0x1006bf0cu>("Saddle_Root"));
        *body_out = botw::abi::call<void*>(0x02b111c4u, actor, &rb_name, saddle.ptr());
    } else {
        *body_out = nullptr;
    }
    *timer_out = 0.0f;
}

inline void leaveHorseStop(ksys::act::ai::Action* self, const be<bool>* can_ridden_when_leave,
                           u32 comp_rtti_node, u32 anim_desc_addr, void* body, bool is_freeze) {
    botw::abi::call<void>(0x023fec98u, self);
    void* actor = detail::ptrOf(self->mActor);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x424);
    if (comp) {
        const u16 flags3e = detail::readField<u16>(comp, 0x3e);
        detail::writeField<u16>(comp, 0x3e, static_cast<u16>(flags3e & ~8u));
        void* sub = checkVtableRtti(comp, 0xfc, kStopCompRttiGuardAddr, kStopCompRttiSlotAddr,
                                    comp_rtti_node);
        if (sub) {
            bool clear_flag = false;
            if (detail::readBool(*can_ridden_when_leave)) {
                const auto* life = detail::vcallAt<const be<s32>*>(actor, 0xe8, 0x2bc);
                clear_flag = (!life || static_cast<s32>(*life) > 0);
            }
            if (clear_flag) {
                botw::abi::call<void>(0x0331e264u, detail::fieldPtr(sub, 0x100));
                const u32 bits = detail::readField<u32>(sub, 0x100);
                detail::writeField<u32>(sub, 0x100, bits & ~0x200u);
            }
            copyVec3(sub, 0xd0, kZeroVec3Addr);
        }
    }

    setAllAsAnimRate(actor, anim_desc_addr, 1.0f);
    if (is_freeze) {
        if (void* sub3a0 = detail::readPtr(actor, 0x3a0))
            botw::abi::call<void>(0x034c4218u, sub3a0, 1u, 0u);
    }
    if (body)
        botw::abi::call<void>(0x03485f68u, body);
}

} // namespace uking::action::horse_detail
