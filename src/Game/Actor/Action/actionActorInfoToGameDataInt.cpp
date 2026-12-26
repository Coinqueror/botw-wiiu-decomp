// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActorInfoToGameDataInt.h"

#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void ActorInfoToGameDataInt::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataIntToName_d, "GameDataIntToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

bool ActorInfoToGameDataInt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048726cu, 0x10487270u, 0x10014b64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014b54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014b44u>>(type);
}

bool ActorInfoToGameDataInt::oneShot_() {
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
            actor, ui_detail::kActorRttiGuardAddr, ui_detail::kActorRttiSlotAddr, 0x10014b74u);
        if (checked) {
            auto* actor_name = detail::fieldPtr<sead::SafeString>(checked, 0x04);
            if (ui_detail::safeStringEqual(mActorName_d, *actor_name)) {
                botw::GuestLocal<sead::SafeString> life_key(
                    sead::SafeString::fromGuestAddr(0x10014b84u));
                s32 value = 0;
                if (ui_detail::findSubstring(mParameterName_d, *life_key) >= 0) {
                    const auto* life_ptr = detail::vcallAt<const be<s32>*>(checked, 0xe8, 0x2bc);
                    value = life_ptr ? static_cast<s32>(*life_ptr) : 1;
                }
                botw::abi::call<void>(0x0320400cu, gdt, value, &mGameDataIntToName_d);
            }
        }
        *filter = 13;
        actor = botw::abi::call<void*>(0x0378f55cu, actor_mgr, iter, actor, filter.ptr());
    }

    botw::abi::call<void>(0x0378f778u, actor_mgr);
    return true;
}

BOTW_EXPORT(0x020b1ae0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b1b34, &ActorInfoToGameDataInt::oneShot_);
BOTW_EXPORT(0x020b1f00, &ActorInfoToGameDataInt::loadParams_);
BOTW_EXPORT(0x020b2584, &ActorInfoToGameDataInt::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
