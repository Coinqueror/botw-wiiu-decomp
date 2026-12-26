// Dual-mode Wii U / native layout helpers for UI, dialog, event, game-data, and area actions.
#pragma once

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "prim/seadSafeString.h"

namespace uking::action::ui_detail {

constexpr u32 kUiManagerPtrAddr = 0x1047b054u;
constexpr u32 kScreenManagerPtrAddr = 0x1047e650u;
constexpr u32 kGameDataManagerPtrAddr = 0x1046d5b0u;
constexpr u32 kEventManagerPtrAddr = 0x1046d3acu;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kFixedSafeStringInitAddr = 0x030b0fbcu;
constexpr u32 kSafeStringFormatAddr = 0x030b0e10u;
constexpr u32 kMemcpyAddr = 0x0200bfccu;
constexpr u32 kOpenSmallTitleAddr = 0x035fe90cu;
constexpr u32 kOpenTitleOrMessageAddr = 0x035ff8fcu;
constexpr u32 kActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kActorRttiSlotAddr = 0x10485cdcu;

inline bool isActionActive(const ksys::act::ai::Action* self) {
    return detail::vcallAt<u32>(self, 0x0c, 0x2c) == 0u &&
           detail::vcallAt<u32>(self, 0x0c, 0x24) == 0u;
}

inline char nullChar() { return static_cast<char>(detail::readGlobal<u8>(kNullCharAddr)); }

inline s32 calcSafeStringLength(const char* str) {
    const u8 nul = detail::readGlobal<u8>(kNullCharAddr);
    if (static_cast<u8>(str[0]) == nul)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        if (len > 0x80000)
            return 0;
        ++str;
        if (static_cast<u8>(*str) == nul)
            return len;
    }
}

inline bool safeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    rhs.callAssureTermination();
    const char* a = lhs.cstr();
    const char* b = rhs.cstr();
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(kNullCharAddr);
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

inline s32 findSubstring(const sead::SafeString& haystack, const sead::SafeString& needle) {
    haystack.callAssureTermination();
    const s32 hay_len = calcSafeStringLength(haystack.cstr());
    needle.callAssureTermination();
    const s32 needle_len = calcSafeStringLength(needle.cstr());
    if (hay_len < needle_len)
        return -1;

    const u8 nul = detail::readGlobal<u8>(kNullCharAddr);
    const s32 max_pos = hay_len - needle_len;
    for (s32 pos = 0; pos <= max_pos; ++pos) {
        botw::GuestLocal<sead::SafeString> sub(sead::SafeString(haystack.cstr() + pos));
        sub->callAssureTermination();
        needle.callAssureTermination();
        const char* a = sub->cstr();
        const char* b = needle.cstr();
        bool match = true;
        if (a != b) {
            for (s32 i = 0; i < needle_len; ++i) {
                const u8 ca = static_cast<u8>(a[i]);
                const u8 cb = static_cast<u8>(b[i]);
                if (ca != cb) {
                    match = false;
                    break;
                }
                if (ca == nul)
                    break;
            }
        }
        if (match)
            return pos;
    }
    return -1;
}

inline s32 findLastSubstring(const sead::SafeString& haystack, const sead::SafeString& needle) {
    haystack.callAssureTermination();
    const s32 hay_len = calcSafeStringLength(haystack.cstr());
    needle.callAssureTermination();
    const s32 needle_len = calcSafeStringLength(needle.cstr());
    if (hay_len < needle_len)
        return -1;

    const u8 nul = detail::readGlobal<u8>(kNullCharAddr);
    for (s32 pos = hay_len - needle_len; pos >= 0; --pos) {
        botw::GuestLocal<sead::SafeString> sub(sead::SafeString(haystack.cstr() + pos));
        sub->callAssureTermination();
        sub->callAssureTermination();
        needle.callAssureTermination();
        const char* a = sub->cstr();
        const char* b = needle.cstr();
        bool match = true;
        if (a != b) {
            for (s32 i = 0; i < needle_len; ++i) {
                const u8 ca = static_cast<u8>(a[i]);
                const u8 cb = static_cast<u8>(b[i]);
                if (ca != cb) {
                    match = false;
                    break;
                }
                if (ca == nul)
                    break;
            }
        }
        if (match)
            return pos;
    }
    return -1;
}

template <s32 N>
inline void initFixedSafeString(botw::GuestLocal<sead::FixedSafeString<N>>& str,
                                u32 final_vtbl_addr = 0u, bool clear_first = false) {
    str->mStringTop = str->mBuffer;
#if BOTW_GUEST_LAYOUT
    str->mVtable = gptr<const void>::from_raw(kFixedSafeStringVtblAddr);
#endif
    str->mBufferSize = N;
    botw::abi::call<void>(kFixedSafeStringInitAddr, str.ptr());
    if (clear_first)
        str->mBuffer[0] = nullChar();
#if BOTW_GUEST_LAYOUT
    if (final_vtbl_addr != 0u)
        str->mVtable = gptr<const void>::from_raw(final_vtbl_addr);
#else
    (void)final_vtbl_addr;
#endif
}

template <s32 N>
inline void copySafeStringIntoFixed(sead::FixedSafeString<N>* dst, const sead::SafeString& src,
                                    u32 copy_vtbl_addr, u32 final_vtbl_addr,
                                    s32 explicit_len = -1) {
#if BOTW_GUEST_LAYOUT
    dst->mVtable = gptr<const void>::from_raw(copy_vtbl_addr);
#else
    (void)copy_vtbl_addr;
#endif
    src.callAssureTermination();
    char* dst_buf = const_cast<char*>(detail::ptrOf(dst->mStringTop));
    const char* src_buf = detail::ptrOf(src.mStringTop);
    if (dst_buf != src_buf) {
        s32 len = explicit_len;
        if (len < 0) {
            src.callAssureTermination();
            len = calcSafeStringLength(src.cstr());
        }
        const s32 cap = static_cast<s32>(dst->mBufferSize);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(kMemcpyAddr, dst_buf, src_buf, static_cast<u32>(len), 0u);
        dst_buf[len] = nullChar();
    }
#if BOTW_GUEST_LAYOUT
    dst->mVtable = gptr<const void>::from_raw(final_vtbl_addr);
#else
    (void)final_vtbl_addr;
#endif
}

inline void* ensureRttiAndCheck(void* obj, s32 vptr_offset, u32 guard_addr, u32 rtti_addr,
                                u32 type_node_addr) {
    auto* guard = detail::globalPtr<be<u32>>(guard_addr);
    auto* rtti = detail::globalPtr<be<u32>>(rtti_addr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = type_node_addr;
    }
    if (obj && detail::vcallAt<u32>(obj, vptr_offset, 0x14, rtti) == 0u)
        return nullptr;
    return obj;
}

inline void* ensureActorRttiAndCheck(void* actor, u32 guard_addr, u32 rtti_addr,
                                     u32 type_node_addr) {
    auto* guard = detail::globalPtr<be<u32>>(guard_addr);
    auto* rtti = detail::globalPtr<be<u32>>(rtti_addr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = type_node_addr;
    }
    if (actor && detail::vcallAt<u32>(actor, 0xe8, 0x0c, rtti) == 0u)
        return nullptr;
    return actor;
}

struct ScreenManagerView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mScreenCount;
    gptr<gptr<void>> mScreens;
};
BOTW_CHECK_OFFSET(ScreenManagerView, mScreenCount, 0x14);
BOTW_CHECK_OFFSET(ScreenManagerView, mScreens, 0x18);

inline void* acquireUiScreen(u32 screen_index, u32 guard_addr, u32 rtti_addr, u32 type_node_addr) {
    auto* mgr = detail::readGlobalPtr<ScreenManagerView>(kScreenManagerPtrAddr);
    const u32 idx = static_cast<u32>(mgr->mScreenCount) > screen_index ? screen_index : 0u;
    void* screen = detail::ptrOf(detail::ptrOf(mgr->mScreens)[idx]);
    return ensureRttiAndCheck(screen, 0x0c, guard_addr, rtti_addr, type_node_addr);
}

} // namespace uking::action::ui_detail
