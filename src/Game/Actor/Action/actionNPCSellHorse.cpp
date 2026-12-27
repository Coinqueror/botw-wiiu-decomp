// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSellHorse.h"

#include "Game/Actor/Action/actionHorseAnimalHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCSellHorse::oneShot_() {
    void* actor = detail::ptrOf(mActor);
    void* list_holder = detail::readPtr(actor, 0x4fc);
    if (!list_holder)
        return false;
    void* list = detail::readPtr(list_holder, 0x28);
    if (!list)
        return false;

    const u32 count = detail::readField<u32>(list, 0x08);
    auto* arr = detail::readPtr<gptr<void>>(list, 0x0c);
    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);
    void* gdt = detail::readGlobalPtr(0x1046d5b0u);

    for (u32 i = 0u; i != count; ++i) {
        void* handle = detail::ptrOf(arr[i]);
        if (!handle)
            continue;
        void* target = botw::abi::call<void*>(0x0313c2dcu, handle, 0u);
        if (!target)
            continue;

        const auto* tag = botw::abi::call<const sead::SafeString*>(0x03798bf0u, target);
        const botw::GuestLocal<sead::SafeString> horse_tag(
            horse_detail::rodataStr<0x10085d14u>("Horse"));
        if (!horse_detail::safeStringEqual(*tag, *horse_tag))
            continue;

        void* horse = dynamicCastActor<void, 0x1048688cu, 0x104868f0u, 0x10085d04u>(
            static_cast<ksys::act::Actor*>(target));
        if (!horse)
            continue;

        if (botw::abi::call<u32>(0x03314cd4u, horse_mgr, horse) != 0u)
            continue;

        const botw::GuestLocal<sead::SafeString> name_key(
            horse_detail::rodataStr<0x10085d1cu>("Horse_NewName"));
        botw::GuestLocal<gptr<const char>> out_name;
        if (botw::abi::call<u32>(0x0320fc08u, detail::readPtr(detail::readPtr(gdt, 0x700), 0),
                                 out_name.ptr(), name_key.ptr(), detail::readField<u8>(gdt, 0x704),
                                 1u) == 0u) {
            return false;
        }
        botw::GuestLocal<sead::SafeString> new_name(sead::SafeString(detail::ptrOf(*out_name)));
        if (botw::abi::call<u32>(0x033152b0u, horse_mgr, horse, new_name.ptr(), 0u) != 0u)
            return true;
    }
    return false;
}

bool NPCSellHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e00u, 0x10489e04u, 0x10085ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085cd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085cc4u>>(type);
}

BOTW_EXPORT(0x023213ac, &constructAction<NPCSellHorse, 0x10085d34u>);
BOTW_EXPORT(0x02321410, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02321464, &NPCSellHorse::oneShot_);
BOTW_EXPORT(0x023217b8, &NPCSellHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
