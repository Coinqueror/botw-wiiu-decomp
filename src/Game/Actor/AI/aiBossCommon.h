// Shared dual-mode helpers for Guardian and Lynel AI methods.
#pragma once

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai::boss {

struct GhsMemberFnPtr {
    be<s16> delta{};
    be<s16> vtable_index{};
    be<u32> addr{};
};
BOTW_CHECK_SIZE(GhsMemberFnPtr, 0x08);

template <u32 KeyAddr, u32 LeafFnAddr, u32 RecurseFnAddr>
inline void propagateVec3Param(ksys::act::ai::ActionBase* child, const char* key_literal,
                               const sead::Vector3f* value) {
    struct TargetCallback {
        GhsMemberFnPtr fn{};
    };
    botw::GuestLocal<sead::SafeString> key(rodataStr<KeyAddr>(key_literal));
    botw::GuestLocal<TargetCallback> cb{};
    cb->fn.delta = 0;
    cb->fn.vtable_index = -1;
    cb->fn.addr = LeafFnAddr;
    do {
        if ((fieldAt<u8>(child, 0x0bu) & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(child, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0cu, 29u, i);
                botw::GuestLocal<TargetCallback> sub_cb(*cb.ptr());
                botw::abi::call<void>(RecurseFnAddr, sub, value, key.ptr(), sub_cb.ptr());
            }
            return;
        }
        botw::abi::call<void>(LeafFnAddr, reinterpret_cast<u8*>(child) + 0x04u, value, key.ptr());
        if ((fieldAt<u8>(child, 0x0bu) & 0x10u) == 0u)
            return;
        child = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0cu, 25u);
    } while (child != nullptr);
}

inline f32 chooseRandomRangeF32(u32 lo, u32 hi) {
    const u32 chosen = (lo == hi) ? lo : (lo + randomU32(globalRandom(), hi - lo));
    return static_cast<f32>(static_cast<s32>(chosen));
}

} // namespace uking::ai::boss
