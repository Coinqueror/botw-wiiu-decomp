#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

// Building blocks for destructors whose classes are not reconstructed yet.
namespace sead::destroy {

/// Sets the vtable pointer at Offset back to the one of the class that is destroyed.
template <u32 Offset, u32 VTable> struct SetVTable {
    static void run(u8* self) { *reinterpret_cast<be<u32>*>(self + Offset) = VTable; }
};

/// Calls Function for the member or base class at Offset.
template <u32 Offset, u32 Function, u32... Args> struct Call {
    static void run(u8* self) { botw::abi::call<void>(Function, self + Offset, Args...); }
};

/// Calls Destructor for each of the Count elements of the array at Offset.
template <u32 Offset, u32 Count, u32 ElementSize, u32 Destructor> struct DestroyArray {
    static void run(u8* self) {
        botw::abi::call<void>(0x0420cd64u, self + Offset, Count, ElementSize, Destructor, 0u, 0u);
    }
};

template <typename... Steps> void destroyObject(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    (Steps::run(self), ...);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

} // namespace sead::destroy
