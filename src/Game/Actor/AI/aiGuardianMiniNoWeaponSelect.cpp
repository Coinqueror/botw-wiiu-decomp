#include "Game/Actor/AI/aiGuardianMiniNoWeaponSelect.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GuardianMiniNoWeaponSelect::calc_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(cur))
            aiSetFinished(this);
        else
            aiSetFailed(this);
        return;
    }

    if (static_cast<bool>(*rawPtr(mKeepCurrent_s)))
        return;
    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildChangeable(cur))
        return;

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010a4e0u>("武器がある"))) {
        if (botw::abi::call<u32>(0x0268d458u, rawPtr(mActor)) == 0u)
            return;
        if (botw::abi::call<u32>(0x0268d628u, this) == 0u)
            botw::abi::call<void>(0x0268d808u, this, 0u);
        else
            botw::abi::call<void>(0x0268d7f8u, this, 0u);
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x1010a4f0u>("武器がない"))) {
        if (botw::abi::call<u32>(0x0268d458u, rawPtr(mActor)) == 0u)
            botw::abi::call<void>(0x0268d818u, this, 0u);
        else if (botw::abi::call<u32>(0x0268d628u, this) != 0u)
            botw::abi::call<void>(0x0268d7f8u, this, 0u);
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x1010a500u>("盾はある"))) {
        if (botw::abi::call<u32>(0x0268d458u, rawPtr(mActor)) == 0u)
            botw::abi::call<void>(0x0268d818u, this, 0u);
        else if (botw::abi::call<u32>(0x0268d628u, this) == 0u)
            botw::abi::call<void>(0x0268d808u, this, 0u);
    }
}

bool GuardianMiniNoWeaponSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c408u, 0x1048c4c4u, 0x1010a450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a430u>>(type);
}

bool GuardianMiniNoWeaponSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianMiniNoWeaponSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool GuardianMiniNoWeaponSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0268d398, (&constructAiZero<GuardianMiniNoWeaponSelect, kAiCtor, 0x1010a538u>));
BOTW_EXPORT(0x0268d404, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0268d8c4, &GuardianMiniNoWeaponSelect::calc_);
BOTW_EXPORT(0x0268ddb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0268ddf0, &aiPostLeave);
BOTW_EXPORT(0x0268ddfc, &GuardianMiniNoWeaponSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268deb8, &GuardianMiniNoWeaponSelect::isChangeable);
BOTW_EXPORT(0x0268def4, &GuardianMiniNoWeaponSelect::isFailed);
BOTW_EXPORT(0x0268df30, &GuardianMiniNoWeaponSelect::isFinished);

} // namespace uking::ai
