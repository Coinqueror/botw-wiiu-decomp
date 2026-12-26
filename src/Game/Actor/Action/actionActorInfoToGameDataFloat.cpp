// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActorInfoToGameDataFloat.h"

#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void ActorInfoToGameDataFloat::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

bool ActorInfoToGameDataFloat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487264u, 0x10487268u, 0x100149d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100149c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100149b8u>>(type);
}

bool ActorInfoToGameDataFloat::oneShot_() {
    void* gdt = detail::readGlobalPtr(ui_detail::kGameDataManagerPtrAddr);
    if (!gdt) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return false;
    }

    void* actor_mgr = detail::readGlobalPtr(0x1047c244u);
    const u32 iter = botw::abi::call<u32>(0x0378f1dcu, actor_mgr);
    botw::GuestLocal<be<s32>> filter(13);
    void* actor = botw::abi::call<void*>(0x0378f55cu, actor_mgr, iter, nullptr, filter.ptr());

    while (actor) {
        void* checked = ui_detail::ensureActorRttiAndCheck(
            actor, ui_detail::kActorRttiGuardAddr, ui_detail::kActorRttiSlotAddr, 0x100149e8u);
        if (checked) {
            auto* actor_name = detail::fieldPtr<sead::SafeString>(checked, 0x04);
            if (ui_detail::safeStringEqual(mActorName_d, *actor_name)) {
                botw::GuestLocal<sead::SafeString> depth_key(
                    sead::SafeString::fromGuestAddr(0x100149fcu));
                f32 value = 0.0f;
                if (ui_detail::findSubstring(mParameterName_d, *depth_key) >= 0) {
                    value = botw::abi::call<f32>(0x03799940u, checked);
                }
                botw::abi::call<void>(0x032040f0u, gdt, value, &mGameDataFloatToName_d);
            }
        }
        *filter = 13;
        actor = botw::abi::call<void*>(0x0378f55cu, actor_mgr, iter, actor, filter.ptr());
    }

    botw::abi::call<void>(0x0378f778u, actor_mgr);
    return true;
}

BOTW_EXPORT(0x020b0e54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b0ea8, &ActorInfoToGameDataFloat::oneShot_);
BOTW_EXPORT(0x020b12a4, &ActorInfoToGameDataFloat::loadParams_);
BOTW_EXPORT(0x020b1928, &ActorInfoToGameDataFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
