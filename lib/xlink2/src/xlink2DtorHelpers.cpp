// Verified against Wii U v208.
#include "basis/seadDestroySteps.h"
#include "botw/globals.h"

namespace {

// The destructors of singletons also clear the global pointer to the instance.
template <u32 InstanceAddr> [[maybe_unused]] void clearInstance() {
#if BOTW_GUEST_LAYOUT
    botw::global_at<be<u32>, InstanceAddr>() = 0u;
#endif
}

[[maybe_unused]] void deleteIfRequested(u8* self, u32 flags) {
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

template <u32 InstanceAddr, u32 Dtor> [[maybe_unused]] void destroySingleton(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    botw::abi::call<void>(Dtor, self);
    clearInstance<InstanceAddr>();
    deleteIfRequested(self, flags);
}

template <u32 InstanceAddr, u32 Dtor, u32 LockOffset>
[[maybe_unused]] void destroyLockedSingleton(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    botw::abi::call<void>(Dtor, self);
    clearInstance<InstanceAddr>();
    botw::abi::call<void>(0x030bb614u, self + LockOffset, 2u);
    deleteIfRequested(self, flags);
}

template <u32 InstanceAddr, u32 Dtor, u32 VtableAddr>
[[maybe_unused]] void destroyVirtualSingleton(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self) = VtableAddr;
    botw::abi::call<void>(Dtor, self);
    clearInstance<InstanceAddr>();
    deleteIfRequested(self, flags);
}

} // namespace
using namespace sead::destroy;

BOTW_EXPORT(0x03b9d0b4, (&destroyObject<Call<0x00u, 0x03b9d004u>>));
BOTW_EXPORT(0x03bc658c, &destroySingleton<0x1047f090u, 0x03bc654cu>);
BOTW_EXPORT(0x03bac52c, (&destroyObject<SetVTable<0x17cu, 0x103c89d0u>, Call<0x00u, 0x03bac45cu>,
                                        Call<0xf0u, 0x03bd6eb8u, 2u>>));
BOTW_EXPORT(0x03bbb110, (&destroyObject<SetVTable<0x00u, 0x103cce48u>, Call<0x00u, 0x03bbb0b4u>,
                                        Call<0x28u, 0x030bb614u, 2u>>));
BOTW_EXPORT(0x03bb82a4,
            (&destroyObject<SetVTable<0x04u, 0x103cc968u>, SetVTable<0x14u, 0x103cc9a0u>,
                            SetVTable<0x10u, 0x103cc988u>, Call<0x00u, 0x03bb80f8u>>));
BOTW_EXPORT(0x03bbe610,
            (&destroyObject<SetVTable<0x08u, 0x103cd3bcu>, SetVTable<0x50u, 0x103cd4c4u>,
                            SetVTable<0x38u, 0x103cd49cu>, Call<0x00u, 0x03bbe54cu>>));
BOTW_EXPORT(0x03ba7f10, (&destroyObject<SetVTable<0x00u, 0x103c86b0u>, Call<0x00u, 0x03ba7d24u>,
                                        Call<0xc0u, 0x030bb614u, 2u>, Call<0x84u, 0x030bb614u, 2u>,
                                        Call<0x48u, 0x030bb614u, 2u>>));
BOTW_EXPORT(0x03ba9588, (&destroyObject<SetVTable<0x00u, 0x103c87d8u>, Call<0x8cu, 0x03bd6eb8u, 2u>,
                                        Call<0x48u, 0x030bb614u, 2u>>));
BOTW_EXPORT(0x03bb1980, (&destroyObject<SetVTable<0x00u, 0x103c8b88u>, Call<0x00u, 0x03bb1884u>,
                                        Call<0x00u, 0x03bb18d4u>, Call<0x2cu, 0x030bb79cu, 2u>>));
BOTW_EXPORT(0x03bb4c8c, &destroyLockedSingleton<0x1047f078u, 0x03bb4c2cu, 0x10u>);
BOTW_EXPORT(0x03bc1bf8,
            (&destroyObject<SetVTable<0x08u, 0x103cd700u>, SetVTable<0x50u, 0x103cd808u>,
                            SetVTable<0x38u, 0x103cd7e0u>, Call<0x00u, 0x03bc1b94u>,
                            Call<0x130u, 0x030bb614u, 2u>, Call<0x00u, 0x03bbe610u, 0u>>));
BOTW_EXPORT(0x03bc4e34,
            (&destroyObject<SetVTable<0x38u, 0x103cd9a8u>, Call<0x50u, 0x03bc52d4u, 2u>>));
BOTW_EXPORT(0x03bc9798, &destroyVirtualSingleton<0x1047f094u, 0x03bc972cu, 0x103ce144u>);
