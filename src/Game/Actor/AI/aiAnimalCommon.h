// Shared Wii U v208 helpers for uking::ai Animal classes.
#pragma once

#include <cmath>
#include <cstring>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionMath.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace uking::ai::animal {

inline constexpr f32 kTimerEpsilon = 1.1920929e-07f; // 0x34000000

struct Timer3f {
    be<f32> cur{};
    be<f32> prev{};
    be<f32> step{};
};
BOTW_CHECK_SIZE(Timer3f, 0x0c);

struct GhsMemberFnPtr {
    be<s16> delta{};
    be<s16> vindex{};
    be<u32> addr{};
};
BOTW_CHECK_SIZE(GhsMemberFnPtr, 0x08);

inline s32 truncateToS32(f32 value) {
    const f64 d = static_cast<f64>(value);
    if (std::isnan(d))
        return static_cast<s32>(0x80000000u);
    if (d >= 2147483647.0)
        return 0x7fffffff;
    if (d <= -2147483648.0)
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(d);
}

inline f32 readOrInitNavNan() {
#if BOTW_GUEST_LAYOUT
    auto& initialized = botw::global_at<be<u32>, 0x10485d38u>();
    auto& nan_bits = botw::global_at<be<u32>, 0x10486b1cu>();
    if (static_cast<u32>(initialized) == 0u) {
        nan_bits = 0x7fc00000u;
        initialized = 1u;
    }
    f32 value{};
    const u32 bits = static_cast<u32>(nan_bits);
    std::memcpy(&value, &bits, sizeof(value));
    return value;
#else
    return std::numeric_limits<f32>::quiet_NaN();
#endif
}

inline void resetNavMeshCharacter(void* nav) {
    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(0x030bb668u, lock);
    auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
    flags = (static_cast<u32>(flags) | 0x00010000u) & 0xffdfefffu;
    fieldAt<u8>(nav, 0x248u) = 0u;
    const f32 nan1 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x15cu) = nan1;
    fieldAt<be<f32>>(nav, 0x160u) = nan1;
    fieldAt<be<f32>>(nav, 0x164u) = nan1;
    const f32 nan2 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x168u) = nan2;
    fieldAt<be<f32>>(nav, 0x16cu) = nan2;
    fieldAt<be<f32>>(nav, 0x170u) = nan2;
    fieldAt<be<f32>>(nav, 0x1f0u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x1f4u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x1f8u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x280u) = 0.0f;
    fieldAt<u8>(nav, 0x197u) = 0u;
    botw::abi::call<void>(0x030bb69cu, lock);
}

inline void clearNavMeshPositions(void* nav) {
    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(0x030bb668u, lock);
    const f32 nan1 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x15cu) = nan1;
    fieldAt<be<f32>>(nav, 0x160u) = nan1;
    fieldAt<be<f32>>(nav, 0x164u) = nan1;
    const f32 nan2 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x168u) = nan2;
    fieldAt<be<f32>>(nav, 0x16cu) = nan2;
    fieldAt<be<f32>>(nav, 0x170u) = nan2;
    const f32 nan3 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x174u) = nan3;
    fieldAt<be<f32>>(nav, 0x178u) = nan3;
    fieldAt<be<f32>>(nav, 0x17cu) = nan3;
    botw::abi::call<void>(0x030bb69cu, lock);
}

inline f32 horizontalDistance(f32 x0, f32 z0, f32 x1, f32 z1) {
    const f32 dx = x1 - x0;
    const f32 dz = z1 - z0;
    const f32 dist_sq = std::fma(dx, dx, dz * dz);
    const f32 inv = (dist_sq > 0.0f) ? action::detail::invSqrt(dist_sq) : 0.0f;
    return inv * dist_sq;
}

template <u32 NameAddr, u32 SetterFn, u32 RecursiveFn>
inline void propagateVec3Param(ksys::act::ai::ActionBase* child, const sead::Vector3f* value) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(NameAddr));
    GhsMemberFnPtr fn{};
    fn.delta = 0;
    fn.vindex = -1;
    fn.addr = SetterFn;

    do {
        const u8 type_flags = fieldAt<u8>(child, 0x0bu);
        if ((type_flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(child, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0cu, 29u, i);
                botw::GuestLocal<GhsMemberFnPtr> fn_copy(fn);
                botw::abi::call<u32>(RecursiveFn, sub, value, key.ptr(), fn_copy.ptr());
            }
            return;
        }
        botw::abi::call<u32>(SetterFn, reinterpret_cast<u8*>(child) + 4u, value, key.ptr());
        if ((fieldAt<u8>(child, 0x0bu) & 0x10u) == 0u)
            return;
        child = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0cu, 25u);
    } while (child != nullptr);
}

} // namespace uking::ai::animal
