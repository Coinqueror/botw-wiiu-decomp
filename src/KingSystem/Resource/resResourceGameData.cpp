// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/resResourceGameData.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"
#include "prim/seadSafeString.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kByamlTryGetStringByKey = 0x0396c384u;
static constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;
static constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
static constexpr u32 kGetDebugHeap = 0x037d36acu;
static constexpr u32 kHeapAllocNew = 0x0308e5b4u;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kSetIsOneTrigger = 0x0324d20cu;
static constexpr u32 kSetIsProgramReadable = 0x0324d17cu;
static constexpr u32 kSetIsProgramWritable = 0x0324d1acu;
static constexpr u32 kSetIsSave = 0x0324d1dcu;
static constexpr u32 kSetIsEventAssociated = 0x0324d23cu;
static constexpr u32 kSetResetType = 0x0324d26cu;
#endif
} // namespace

bool GameData::loadDebugData(gdt::FlagDebugData* data, const al::ByamlIter& iter) {
#if BOTW_GUEST_LAYOUT
    if (!data)
        return false;

    struct Locals {
        gptr<const char> data_name;
        be<s32> delete_rev;
        sead::SafeString temp_in;
        sead::SafeString temp_empty;
        sead::SafeString temp_out;
    };
    botw::GuestLocal<Locals> loc;
    loc->data_name = detail::rodataStr<0x10298a88u>("");
    loc->delete_rev = -1;

    u32 ok = botw::abi::call<u32>(kByamlTryGetStringByKey, &iter, &loc->data_name,
                                  detail::rodataStr<0x10298a98u>("DataName"));
    ok &= botw::abi::call<u32>(kByamlTryGetIntByKey, &iter, &loc->delete_rev,
                               detail::rodataStr<0x10298a8cu>("DeleteRev"));

    detail::initSafeString(&loc->temp_empty, detail::rodataStr<0x10298a88u>(""),
                           sead::SafeString::kWiiUVtable);
    botw::abi::call<void>(kSafeStringAssign, data, &loc->temp_empty);

    void* debug_heap = botw::abi::call<void*>(kGetDebugHeap);
    const char* name_cstr = loc->data_name.get();
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    if (debug_heap != nullptr && static_cast<u8>(*name_cstr) != nul) {
        detail::initSafeString(&loc->temp_in, loc->data_name.get(), sead::SafeString::kWiiUVtable);
        const s32 len = detail::safeStrLen(&loc->temp_in);
        void* heap_now = botw::abi::call<void*>(kGetDebugHeap);
        char* dst = botw::abi::call<char*>(kHeapAllocNew, static_cast<u32>(len + 1), heap_now, 4u);
        const char* src = loc->data_name.get();
        if (len > 0) {
            s32 i = 0;
            for (; i < len; ++i) {
                const char ch = src[i];
                dst[i] = ch;
                if (static_cast<u8>(ch) == 0u) {
                    ++i;
                    break;
                }
            }
            for (; i < len; ++i) {
                dst[i] = 0;
            }
        }
        dst[len] = static_cast<char>(nul);
        detail::initSafeString(&loc->temp_out, dst, sead::SafeString::kWiiUVtable);
        botw::abi::call<void>(kSafeStringAssign, data, &loc->temp_out);
    }

    auto* rev_out = reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(data) + 0x08);
    *rev_out = static_cast<s32>(loc->delete_rev);
    return (ok & 1u) != 0u;
#else
    (void)data;
    (void)iter;
    return false;
#endif
}

bool GameData::loadFlagProperties(gdt::FlagProperties* properties, const al::ByamlIter& iter) {
#if BOTW_GUEST_LAYOUT
    struct LocalFlags {
        be<bool> is_one_trigger;
        be<bool> is_program_readable;
        be<bool> is_program_writable;
        be<bool> is_save;
        be<bool> is_event_associated;
        u8 pad[3];
        be<s32> reset_type;
    };
    botw::GuestLocal<LocalFlags> locals;
    locals->is_one_trigger = false;
    locals->is_program_readable = false;
    locals->is_program_writable = false;
    locals->is_save = false;
    locals->is_event_associated = false;
    locals->reset_type = 0;

    u32 ok = 1u;
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_one_trigger,
                               botw::guest_rodata_cstr("IsOneTrigger"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_program_readable,
                               botw::guest_rodata_cstr("IsProgramReadable"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_program_writable,
                               botw::guest_rodata_cstr("IsProgramWritable"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_save,
                               botw::guest_rodata_cstr("IsSave"));
    ok &= botw::abi::call<u32>(kByamlTryGetBoolByKey, &iter, &locals->is_event_associated,
                               botw::guest_rodata_cstr("IsEventAssociated"));
    ok &= botw::abi::call<u32>(kByamlTryGetIntByKey, &iter, &locals->reset_type,
                               botw::guest_rodata_cstr("ResetType"));

    botw::abi::call<void>(kSetIsOneTrigger, properties, static_cast<bool>(locals->is_one_trigger));
    botw::abi::call<void>(kSetIsProgramReadable, properties,
                          static_cast<bool>(locals->is_program_readable));
    botw::abi::call<void>(kSetIsProgramWritable, properties,
                          static_cast<bool>(locals->is_program_writable));
    botw::abi::call<void>(kSetIsSave, properties, static_cast<bool>(locals->is_save));
    botw::abi::call<void>(kSetIsEventAssociated, properties,
                          static_cast<bool>(locals->is_event_associated));
    botw::abi::call<void>(kSetResetType, properties, static_cast<s32>(locals->reset_type));
    return (ok & 1u) != 0u;
#else
    (void)properties;
    (void)iter;
    return false;
#endif
}

BOTW_EXPORT(0x0323ed68, &GameData::loadDebugData);
BOTW_EXPORT(0x0323ef7c, &GameData::loadFlagProperties);

} // namespace ksys::res
