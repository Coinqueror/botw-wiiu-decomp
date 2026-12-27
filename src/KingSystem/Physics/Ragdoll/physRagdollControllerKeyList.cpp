// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/Ragdoll/physRagdollControllerKeyList.h"

#include "KingSystem/Physics/System/physParamParse.h"

namespace ksys::phys {

namespace {

template <typename T, u32 VtableAddr> T* constructRagdollKeyObj(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    return self;
}

} // namespace

RagdollControllerKey::RagdollControllerKey()
    : key("", "key", "", "", this, kParamStrVtable),
      hierarchy_gain(0.0f, "hierarchy_gain", "", "", this, kParamF32Vtable),
      velocity_damping(0.0f, "velocity_damping", "", "", this, kParamF32Vtable),
      acceleration_gain(0.0f, "acceleration_gain", "", "", this, kParamF32Vtable),
      velocity_gain(0.0f, "velocity_gain", "", "", this, kParamF32Vtable),
      position_gain(0.0f, "position_gain", "", "", this, kParamF32Vtable),
      position_max_linear_velocity(0.0f, "position_max_linear_velocity", "", "", this,
                                   kParamF32Vtable),
      position_max_angular_velocity(0.0f, "position_max_angular_velocity", "", "", this,
                                    kParamF32Vtable),
      snap_gain(0.0f, "snap_gain", "", "", this, kParamF32Vtable),
      snap_max_linear_velocity(0.0f, "snap_max_linear_velocity", "", "", this, kParamF32Vtable),
      snap_max_angular_velocity(0.0f, "snap_max_angular_velocity", "", "", this, kParamF32Vtable),
      snap_max_linear_distance(0.0f, "snap_max_linear_distance", "", "", this, kParamF32Vtable),
      snap_max_angular_distance(0.0f, "snap_max_angular_distance", "", "", this, kParamF32Vtable) {
#if BOTW_GUEST_LAYOUT
    key.mValue.mStringTop = botw::guest_to_host<sead::SafeString>(0x10549fecu)->mStringTop;
#endif
}

bool RagdollControllerKeyList::parse_(u8* data, u32 actual_file_size, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    (void)actual_file_size;
    if (!data)
        return false;

    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(kResParameterArchiveCtor, archive.ptr(), data);

    botw::GuestLocal<agl::utl::ResParameterList> root_list(detail::getRootList(*archive));

    botw::GuestLocal<sead::SafeString> list_name(sead::SafeString::fromGuestAddr(0x10332e2cu));
    const u32 hash = botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, list_name.ptr());
    const s32 idx = botw::abi::call<s32>(kSearchListIndexFn, root_list.ptr(), hash);
    if (idx == -1)
        return false;

    auto* list_data = detail::getLists(root_list->mPtr) + static_cast<u32>(idx);
    if (!list_data)
        return false;

    const s32 num_keys = list_data->getNumObjects();
    if (num_keys <= 0)
        return false;

    auto* buf = detail::tryAllocArray<RagdollControllerKey>(detail::heapOrCurrent(heap), num_keys);
    if (buf) {
        for (s32 i = 0; i < num_keys; ++i)
            constructRagdollKeyObj<RagdollControllerKey, RagdollControllerKey::kObjVtable>(&buf[i]);
        mKeys.mBuffer = buf;
        mKeys.mSize = num_keys;
    }

    auto* objects = detail::getObjects(list_data);
    for (s32 i = 0; i < num_keys; ++i)
        detail::applyResObj(&mKeys[static_cast<u32>(i)], &objects[i]);
    return true;
#else
    (void)data;
    (void)actual_file_size;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x038d3fdc,
            &constructRagdollKeyObj<RagdollControllerKey, RagdollControllerKey::kObjVtable>);
BOTW_EXPORT(0x038d450c, &RagdollControllerKeyList::parse_);

} // namespace ksys::phys
