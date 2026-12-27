// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <cstring>

#include "botw/globals.h"
#include "utility/aglParameterIO.h"

namespace ksys::res::detail {

static constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
static constexpr u32 kHeapMgrGetCurrentHeap = 0x030aa1acu;
static constexpr u32 kSearchResListIndex = 0x03adf278u;
static constexpr u32 kSearchResObjIndex = 0x03adf2c8u;
static constexpr u32 kSearchResParamIndex = 0x03adea7cu;
static constexpr u32 kSafeStrAssureTermination = 0x030b0fbcu;
static constexpr u32 kSafeStrAppendWithFormat = 0x030b0f34u;
static constexpr u32 kMemMove = 0x04004fd0u;

#if BOTW_GUEST_LAYOUT
template <u32 Addr> inline const char* rodataStr(const char*) {
    return botw::guest_to_host<const char>(Addr);
}
#else
template <u32 Addr> inline const char* rodataStr(const char* text) { return text; }
#endif

inline void* resolveHeap(void* heap) {
#if BOTW_GUEST_LAYOUT
    if (!heap) {
        void* mgr = botw::global_at<gptr<void>, kHeapMgrInstance>();
        heap = botw::abi::call<void*>(kHeapMgrGetCurrentHeap, mgr);
    }
#endif
    return heap;
}

inline void* heapAlloc(void* heap, u32 size, s32 align = 4) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(heap) + 0x0cu);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x34u);
    return botw::abi::call<void*>(fn, heap, size, align);
#else
    (void)heap;
    (void)size;
    (void)align;
    return nullptr;
#endif
}

inline void heapAdjust(void* heap) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(heap) + 0x0cu);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
    botw::abi::call<void>(fn, heap);
#else
    (void)heap;
#endif
}

inline u32 calcParamNameHash(const sead::SafeString& name) {
    return botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, &name);
}

inline u32 calcParamNameHash(const char* name) {
    botw::GuestLocal<sead::SafeString> ss(name);
    return botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, ss.ptr());
}

inline agl::utl::ResParameterListData* searchResList(const agl::utl::ResParameterList& list,
                                                     const sead::SafeString& name) {
    const u32 hash = calcParamNameHash(name);
    const s32 idx = botw::abi::call<s32>(kSearchResListIndex, &list, hash);
    if (idx == -1)
        return nullptr;
#if BOTW_GUEST_LAYOUT
    const u32 base = list.mPtr.raw();
    const u32 lists_off = static_cast<u32>(*botw::guest_to_host<be<u16>>(base + 0x06u)) << 2;
    const u32 elem_addr = base + lists_off + static_cast<u32>(idx) * 12u;
    return elem_addr ? botw::guest_to_host<agl::utl::ResParameterListData>(elem_addr) : nullptr;
#else
    auto* data = list.ptr();
    return reinterpret_cast<agl::utl::ResParameterListData*>(
        reinterpret_cast<u8*>(data) + data->getListsOffset() + static_cast<u32>(idx) * 12u);
#endif
}

inline agl::utl::ResParameterListData* searchResList(const agl::utl::ResParameterList& list,
                                                     const char* name) {
    botw::GuestLocal<sead::SafeString> ss(name);
    return searchResList(list, *ss);
}

inline agl::utl::ResParameterObjData* searchResObj(const agl::utl::ResParameterList& list,
                                                   const char* name) {
    const u32 hash = calcParamNameHash(name);
    const s32 idx = botw::abi::call<s32>(kSearchResObjIndex, &list, hash);
    if (idx == -1)
        return nullptr;
#if BOTW_GUEST_LAYOUT
    const u32 base = list.mPtr.raw();
    const u32 objs_off = static_cast<u32>(*botw::guest_to_host<be<u16>>(base + 0x0au)) << 2;
    const u32 elem_addr = base + objs_off + static_cast<u32>(idx) * 8u;
    return elem_addr ? botw::guest_to_host<agl::utl::ResParameterObjData>(elem_addr) : nullptr;
#else
    auto* data = list.ptr();
    return reinterpret_cast<agl::utl::ResParameterObjData*>(
        reinterpret_cast<u8*>(data) + data->getObjectsOffset() + static_cast<u32>(idx) * 8u);
#endif
}

inline agl::utl::ResParameterData* searchResParam(const agl::utl::ResParameterObj& obj,
                                                  const char* name) {
    const u32 hash = calcParamNameHash(name);
    const s32 idx = botw::abi::call<s32>(kSearchResParamIndex, &obj, hash);
    if (idx == -1)
        return nullptr;
#if BOTW_GUEST_LAYOUT
    const u32 base = obj.mPtr.raw();
    const u32 params_off = static_cast<u32>(*botw::guest_to_host<be<u16>>(base + 0x06u)) << 2;
    const u32 elem_addr = base + params_off + static_cast<u32>(idx) * 8u;
    return elem_addr ? botw::guest_to_host<agl::utl::ResParameterData>(elem_addr) : nullptr;
#else
    auto* data = obj.ptr();
    return reinterpret_cast<agl::utl::ResParameterData*>(
        reinterpret_cast<u8*>(data) + data->getParametersOffset() + static_cast<u32>(idx) * 8u);
#endif
}

inline const char* readResParamCStrUnchecked(const agl::utl::ResParameterData* param) {
#if BOTW_GUEST_LAYOUT
    const u32 param_addr = param ? botw::host_to_guest(param) : 0u;
    const u32 off =
        (static_cast<u32>(*botw::guest_to_host<be<u32>>(param_addr + 4u)) << 2) & 0x03fffffcu;
    const u32 addr = param_addr + off;
    return addr ? botw::guest_to_host<const char>(addr) : nullptr;
#else
    return reinterpret_cast<const char*>(reinterpret_cast<const u8*>(param) + param->getOffset());
#endif
}

inline const char* readResParamCStrOrDefault(const agl::utl::ResParameterData* param,
                                             const char* def_val) {
    if (!param)
        return def_val;
    return readResParamCStrUnchecked(param);
}

inline u32 readResParamU32(const agl::utl::ResParameterData* param) {
#if BOTW_GUEST_LAYOUT
    const u32 param_addr = botw::host_to_guest(param);
    const u32 off =
        (static_cast<u32>(*botw::guest_to_host<be<u32>>(param_addr + 4u)) << 2) & 0x03fffffcu;
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(param_addr + off));
#else
    return static_cast<u32>(
        *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(param) + param->getOffset()));
#endif
}

inline void constructParamListWithVtable(agl::utl::IParameterList* list, u32 vtbl) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(agl::utl::kIParameterListCtor, list);
    list->mVtable = gptr<const void>::from_raw(vtbl);
#else
    (void)list;
    (void)vtbl;
#endif
}

inline void constructParamObjWithVtable(agl::utl::IParameterObj* obj, u32 vtbl) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, obj);
    obj->mVtable = gptr<const void>::from_raw(vtbl);
#else
    (void)obj;
    (void)vtbl;
#endif
}

inline void initSafeString(sead::SafeString* s, const char* cstr, u32 vtbl) {
    s->mStringTop = cstr;
#if BOTW_GUEST_LAYOUT
    s->mVtable = gptr<const void>::from_raw(vtbl);
#else
    (void)vtbl;
#endif
}

inline void initFixedString32(sead::FixedSafeString<32>* s, u32 vtbl) {
    s->mStringTop = s->mBuffer;
    s->mBufferSize = 32;
#if BOTW_GUEST_LAYOUT
    s->mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(kSafeStrAssureTermination, s);
    s->mVtable = gptr<const void>::from_raw(vtbl);
#else
    (void)vtbl;
#endif
}

inline s32 safeStrLen(const sead::SafeString* s) {
    s->callAssureTermination();
    const char* p = s->cstr();
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
#else
    const u8 nul = 0;
#endif
    if (static_cast<u8>(*p) == nul)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        if (len > sead::SafeString::kMaxLength)
            return 0;
        ++p;
        if (static_cast<u8>(*p) == nul)
            return len;
    }
}

inline void bufferedStrCopy(sead::BufferedSafeString* dst, const sead::SafeString* src) {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
#else
    const u8 nul = 0;
#endif
    src->callAssureTermination();
    const char* dst_ptr = dst->cstr();
    const char* src_ptr = src->cstr();
    if (dst_ptr == src_ptr)
        return;
    s32 len = safeStrLen(src);
    const s32 cap = static_cast<s32>(dst->mBufferSize);
    if (len >= cap)
        len = cap - 1;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kMemMove, const_cast<char*>(dst_ptr), src_ptr, static_cast<u32>(len), 0u);
#else
    std::memmove(const_cast<char*>(dst_ptr), src_ptr, static_cast<size_t>(len));
#endif
    const_cast<char*>(dst_ptr)[len] = static_cast<char>(nul);
}

inline void bufferedStrAppend(sead::BufferedSafeString* dst, const sead::SafeString* src) {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
#else
    const u8 nul = 0;
#endif
    const s32 orig_len = safeStrLen(dst);
    const s32 cap = static_cast<s32>(dst->mBufferSize);
    const s32 start = (orig_len >= cap) ? 0 : orig_len;
    const s32 src_len = safeStrLen(src);
    const s32 rem = cap - start;
    const s32 copy_len = (src_len >= rem) ? (rem - 1) : src_len;
    if (copy_len > 0) {
        src->callAssureTermination();
        const char* dst_ptr = dst->cstr();
        const char* src_ptr = src->cstr();
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kMemMove, const_cast<char*>(dst_ptr) + start, src_ptr,
                              static_cast<u32>(copy_len), 0u);
#else
        std::memmove(const_cast<char*>(dst_ptr) + start, src_ptr, static_cast<size_t>(copy_len));
#endif
        const s32 end = start + copy_len;
        if (end <= orig_len) {
            const_cast<char*>(dst_ptr)[end] = static_cast<char>(nul);
        }
    }
}

inline void bufferedStrTrim(sead::BufferedSafeString* dst, s32 len) {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
#else
    const u8 nul = 0;
#endif
    const s32 cap = static_cast<s32>(dst->mBufferSize);
    if (len >= cap) {
        if (len >= 0)
            len = 0;
        const_cast<char*>(dst->cstr())[len] = static_cast<char>(nul);
    } else {
        safeStrLen(dst);
    }
}

inline void bufferedStrAppendIndex(sead::BufferedSafeString* dst, const char* fmt, s32 idx) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kSafeStrAppendWithFormat, dst, fmt, idx);
#else
    (void)dst;
    (void)fmt;
    (void)idx;
#endif
}

inline void addListVirtual(agl::utl::IParameterList* parent, agl::utl::IParameterList* child,
                           const sead::SafeString& name) {
    botw::abi::call<void>(agl::utl::kIParameterListAddList, parent, child, &name);
}

inline void addObjVirtual(agl::utl::IParameterList* parent, agl::utl::IParameterObj* child,
                          const sead::SafeString& name) {
    botw::abi::call<void>(agl::utl::kIParameterListAddObj, parent, child, &name);
}

inline void initParamWithMeta(agl::utl::ParameterBase* param, const char* name, const char* label,
                              const char* meta, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name(name);
    botw::GuestLocal<sead::SafeString> ss_label(label);
    botw::GuestLocal<sead::SafeString> ss_meta(meta);
    param->initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
}

} // namespace ksys::res::detail
