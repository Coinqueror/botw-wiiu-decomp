// Verified against Wii U v208.
#include <iterator>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }
[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] u32 branchlessFn_039a28f4(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 4u);
    return v0;
}

[[maybe_unused]] u32 branchlessFn_039a2908(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 48);
    [[maybe_unused]] const u32 v2 = readU32(a0 + 4u);
    [[maybe_unused]] const u32 v3 = (v2 + v1);
    return v3;
}

[[maybe_unused]] u32 branchlessFn_039a9944(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039a9638u, a0, a1, 0x4u, 0x3u, 0x0u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x039a9638u, a0, a1, 0x1u, 0x4u, 0x3u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 branchlessFn_039ad994(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 4u);
    return v0;
}

[[maybe_unused]] u32 branchlessFn_039ad9a8(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 580);
    [[maybe_unused]] const u32 v2 = readU32(a0 + 4u);
    [[maybe_unused]] const u32 v3 = (v2 + v1);
    return v3;
}

[[maybe_unused]] u32 branchlessFn_039c97c8(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 4u);
    return v0;
}

[[maybe_unused]] u32 branchlessFn_039c97dc(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 276);
    [[maybe_unused]] const u32 v2 = readU32(a0 + 4u);
    [[maybe_unused]] const u32 v3 = (v2 + v1);
    return v3;
}

[[maybe_unused]] u32 branchlessFn_039e71e4(u32 a0, u8* a1, u32 a2, u32 a3, [[maybe_unused]] u32 a4,
                                           u32 a5, u32 a6, f32 f1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x039df96cu, a2, a0, a3, a5, a6, f1);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU32(a1);
    [[maybe_unused]] const u32 v2 = (c0 << 3);
    [[maybe_unused]] const u32 v3 = (v1 & 0xffffff87u);
    [[maybe_unused]] const u32 v4 = (v3 | v2);
    writeU32(a1, v4);
    return c0;
}

[[maybe_unused]] void branchlessFn_03a04a70(u32 a0, u8* a1) {
    [[maybe_unused]] const u32 v0 = readU32(a1);
}

[[maybe_unused]] void branchlessFn_03a04a88(u32 a0, u8* a1) {
    [[maybe_unused]] const u32 v0 = readU32(a1);
}

// Declares the members of a uniform block.
[[maybe_unused]] void branchlessFn_03a0c918(u32 a0, u32 a1) {
    struct Member {
        u32 type;
        u32 count;
    };
    static constexpr Member kMembers[] = {
        {6, 3}, {6, 4}, {6, 4}, {6, 3}, {6, 1}, {6, 1}, {6, 1}, {6, 1},  {6, 1},
        {6, 1}, {6, 1}, {6, 3}, {6, 4}, {6, 4}, {6, 3}, {6, 6}, {6, 1},  {6, 16},
        {6, 1}, {6, 1}, {6, 4}, {6, 1}, {6, 1}, {7, 1}, {6, 1}, {6, 56}, {2, 1},
        {2, 1}, {1, 1}, {1, 1}, {3, 1}, {3, 1}, {3, 1}, {6, 3}, {6, 16}};
    botw::abi::call<void>(0x03a837f4u, a0, u32(std::size(kMembers)), a1);
    for (const auto& member : kMembers) {
        botw::abi::call<void>(0x03a83d34u, a0, member.type, member.count, 0u, 1u);
    }
}

[[maybe_unused]] u32 branchlessFn_03a16b28(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 20u);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(v0 + 0x00030000u);
    [[maybe_unused]] const u32 v2 = static_cast<u32>(v1 + 15068u);
    return v2;
}

[[maybe_unused]] u32 branchlessFn_03a16ba8(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 20u);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(v0 + 0x00030000u);
    [[maybe_unused]] const u32 v2 = static_cast<u32>(v1 + 15088u);
    return v2;
}

[[maybe_unused]] u32 branchlessFn_03a25b90(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 184u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a0d668u, v0, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a25b48u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn_03a266d0(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a274ccu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU16(a0 + 30u);
    [[maybe_unused]] const u32 v2 = (v1 & 0xffffbfffu);
    writeU16(a0 + 30u, static_cast<u16>(v2));
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03a29e2c(u8* a0, u32 a1, u8* a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a262f4u, a0, a1, a2);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU16(a0 + 30u);
    [[maybe_unused]] const u32 v2 = (v1 & 0xffffdfffu);
    writeU16(a0 + 30u, static_cast<u16>(v2));
    [[maybe_unused]] const u32 v3 = readU32(a2 + 12u);
    writeU32(a0 + 60u, v3);
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03a34888(u8* a0, u32 a1, u32 a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a351f4u, a0, a1, a2);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 260u, 0x00000000u);
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03a36a04(u8* a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a369c0u, a0, a1);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 36u, c0);
    return c0;
}

[[maybe_unused]] void branchlessFn_03a38670() { writeGuestU32(0x10596344u, 0xfe00ff60u); }

[[maybe_unused]] u32 branchlessFn_03a4740c(u32 a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a43bacu, a0, a1);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a43fe0u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a44a70u, a0, a1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

} // namespace

BOTW_EXPORT(0x039a28f4, &branchlessFn_039a28f4);
BOTW_EXPORT(0x039a2908, &branchlessFn_039a2908);
BOTW_EXPORT(0x039a9944, &branchlessFn_039a9944);
BOTW_EXPORT(0x039ad994, &branchlessFn_039ad994);
BOTW_EXPORT(0x039ad9a8, &branchlessFn_039ad9a8);
BOTW_EXPORT(0x039c97c8, &branchlessFn_039c97c8);
BOTW_EXPORT(0x039c97dc, &branchlessFn_039c97dc);
BOTW_EXPORT(0x039e71e4, &branchlessFn_039e71e4);
BOTW_EXPORT(0x03a04a70, &branchlessFn_03a04a70);
BOTW_EXPORT(0x03a04a88, &branchlessFn_03a04a88);
BOTW_EXPORT(0x03a0c918, &branchlessFn_03a0c918);
BOTW_EXPORT(0x03a16b28, &branchlessFn_03a16b28);
BOTW_EXPORT(0x03a16ba8, &branchlessFn_03a16ba8);
BOTW_EXPORT(0x03a25b90, &branchlessFn_03a25b90);
BOTW_EXPORT(0x03a266d0, &branchlessFn_03a266d0);
BOTW_EXPORT(0x03a29e2c, &branchlessFn_03a29e2c);
BOTW_EXPORT(0x03a34888, &branchlessFn_03a34888);
BOTW_EXPORT(0x03a36a04, &branchlessFn_03a36a04);
BOTW_EXPORT(0x03a38670, &branchlessFn_03a38670);
BOTW_EXPORT(0x03a4740c, &branchlessFn_03a4740c);
