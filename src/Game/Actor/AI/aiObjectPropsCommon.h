// Shared dual-mode helpers for uking::ai object and prop reconstructions.
#pragma once

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "math/seadVector.h"

namespace uking::ai::props {

struct Matrix34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(Matrix34f, 0x30);

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtbl{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct ActorHandle {
    u8 flag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> actor{};
    u8 flag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ActorHandle, 0x0c);

struct BaseProcLinkView {
    gptr<void> mgr{};
    be<s32> id{};
    u8 flag{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(BaseProcLinkView, 0x0c);

struct PhysicsActorLinkView {
    BOTW_PAD(0x00, 0x04);
    gptr<void> actor{};
};
BOTW_CHECK_OFFSET(PhysicsActorLinkView, actor, 0x04);

struct ContactBodyView {
    BOTW_PAD(0x00, 0x04);
    gptr<PhysicsActorLinkView> link{};
    BOTW_PAD(0x08, 0x3c);
    u8 active{};
};
BOTW_CHECK_OFFSET(ContactBodyView, link, 0x04);
BOTW_CHECK_OFFSET(ContactBodyView, active, 0x44);

inline constexpr u32 kSafeStringVtbl = 0x10263910u;

inline f32 getCoreSlotDeltaTime(u32 table_offset) {
    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* dt_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(mgr, table_offset + idx * 4u));
    return static_cast<f32>(*dt_ptr);
}

inline f32 dotVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    const f32 xy = static_cast<f32>(a.x) * static_cast<f32>(b.x) +
                   static_cast<f32>(a.y) * static_cast<f32>(b.y);
    return std::fma(static_cast<f32>(a.z), static_cast<f32>(b.z), xy);
}

inline f32 lengthSqVec3(const sead::Vector3f& v) {
    const f32 y2 = static_cast<f32>(v.y) * static_cast<f32>(v.y);
    const f32 xy2 = std::fma(static_cast<f32>(v.x), static_cast<f32>(v.x), y2);
    return std::fma(static_cast<f32>(v.z), static_cast<f32>(v.z), xy2);
}

inline f32 normalizeVec3(sead::Vector3f& v) {
    const f32 len_sq = lengthSqVec3(v);
    if (len_sq > 0.0f) {
        const f32 inv = 1.0f / std::sqrt(len_sq);
        v.x = static_cast<f32>(v.x) * inv;
        v.y = static_cast<f32>(v.y) * inv;
        v.z = static_cast<f32>(v.z) * inv;
        return len_sq * inv;
    }
    return len_sq;
}

inline sead::Vector3f readActorPos(const void* actor) {
    return {fieldAt<be<f32>>(actor, 0x204u), fieldAt<be<f32>>(actor, 0x214u),
            fieldAt<be<f32>>(actor, 0x224u)};
}

inline void storeStringView(SafeStringView& out, const char* guest_str) {
#if BOTW_GUEST_LAYOUT
    out.cstr = gptr<const char>::from_raw(botw::host_to_guest(guest_str));
#else
    out.cstr = guest_str;
#endif
    out.vtbl = kSafeStringVtbl;
}

template <u32 GuestAddr> inline void storeRodataStringView(SafeStringView& out, const char* lit) {
    storeStringView(out, rodataStr<GuestAddr>(lit));
}

inline bool isCurrentChild(const ksys::act::ai::Ai* self, const char* guest_str) {
    botw::GuestLocal<SafeStringView> key;
    storeStringView(*key.ptr(), guest_str);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

template <u32 GuestAddr>
inline bool isCurrentChildRodata(const ksys::act::ai::Ai* self, const char* lit) {
    return isCurrentChild(self, rodataStr<GuestAddr>(lit));
}

inline void changeChild(ksys::act::ai::Ai* self, const char* guest_str) {
    botw::abi::call<void>(kAiChangeChildByName, self, guest_str, 0u);
}

inline void* getCurrentChild(const ksys::act::ai::Ai* self) {
    return virtualCall<void*>(self, 0x0cu, 25u);
}

inline void* readPtrArrayEntry(const void* obj, u32 field_offset, u32 idx) {
    auto* arr = rawPtr(fieldAt<gptr<gptr<void>>>(obj, field_offset));
    return rawPtr(arr[idx]);
}

inline void* readPtrArrayEntryClamped(const void* obj, u32 field_offset, u32 idx, u32 count) {
    return readPtrArrayEntry(obj, field_offset, idx < count ? idx : 0u);
}

inline bool hasPhysicsHolder(const void* actor) {
    void* holder = virtualCall<void*>(actor, 0xe8u, 127u);
    return holder != nullptr && virtualCall<u32>(holder, 0x0u, 2u) != 0u;
}

} // namespace uking::ai::props
