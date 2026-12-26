// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaInOutSendMessage.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

bool AreaInOutSendMessage::init_(sead::Heap* heap) {
    constexpr u32 kHeapMgrPtrAddr = 0x1046c8b0u;
    constexpr u32 kGetAllocHeapAddr = 0x030aa1acu;
    constexpr u32 kHandleCtorAddr = 0x0378dca0u;
    constexpr u32 kHandleSize = 12u;

    for (s32 i = 0; i < 2; ++i) {
        const s32 count = static_cast<s32>(*detail::ptrOf(mBufferNum_s));
        if (count <= 0)
            continue;
        void* alloc_heap = heap;
        if (!alloc_heap) {
            alloc_heap =
                botw::abi::call<void*>(kGetAllocHeapAddr, detail::readGlobalPtr(kHeapMgrPtrAddr));
        }
        void* buf = detail::vcallAt<void*>(alloc_heap, 0x0c, 0x34,
                                           static_cast<u32>(count) * kHandleSize, 4u);
        if (!buf)
            continue;
        for (s32 j = 0; j < count; ++j) {
            void* elem = detail::addOffset(buf, j * static_cast<s32>(kHandleSize));
            if (elem)
                botw::abi::call<void>(kHandleCtorAddr, elem);
        }
        mLists[i].mBuffer = buf;
        mLists[i].mCount = count;
    }
    return true;
}

void AreaInOutSendMessage::loadParams_() { getStaticParam(&mBufferNum_s, "BufferNum"); }

bool AreaInOutSendMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487654u, 0x10487658u, 0x1001c070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1001c050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c030u>>(type);
}

BOTW_EXPORT(0x020deab4, &AreaInOutSendMessage::init_);
BOTW_EXPORT(0x020deda0, &AreaInOutSendMessage::loadParams_);

BOTW_EXPORT(0x020deec0, &AreaInOutSendMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
