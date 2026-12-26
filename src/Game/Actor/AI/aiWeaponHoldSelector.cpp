#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"
#include "Game/Actor/AI/aiWeaponHoldSelector.h"

namespace uking::ai {

namespace {

struct WeaponEquipSlot {
    BOTW_PAD(0x00, 0x0c);
    u8 mIsSheathed{};
    BOTW_PAD(0x0d, 0x03);
};
BOTW_CHECK_SIZE(WeaponEquipSlot, 0x10);
BOTW_CHECK_OFFSET(WeaponEquipSlot, mIsSheathed, 0x0c);

bool isWeaponSheathed(ksys::act::Actor* actor, gptr<const be<u32>> idx_ptr) {
    if (auto* slots = virtualCall<const WeaponEquipSlot*>(rawPtr(actor), 0xe8u, 97u)) {
        const u32 idx = static_cast<u32>(*rawPtr(idx_ptr));
        const WeaponEquipSlot& slot = (idx < 6u) ? slots[idx] : slots[0];
        return slot.mIsSheathed != 0u;
    }
    return false;
}

} // namespace

void WeaponHoldSelector::calc_() {
    auto* child = static_cast<ksys::act::ai::ActionBase*>(props::getCurrentChild(this));
    const char* sheath_str = rodataStr<0x1017107cu>("納刀");
    const char* draw_str = rodataStr<0x10171084u>("抜刀");

    auto is_child_exact = [&](const char* name) {
        botw::GuestLocal<props::SafeStringView> key;
        props::storeStringView(*key.ptr(), name);
        return botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) == 1u;
    };

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        if (!aiIsChildChangeable(child))
            return;
        if (isWeaponSheathed(rawPtr(mActor), mWeaponIdx_s)) {
            if (!is_child_exact(sheath_str))
                props::changeChild(this, sheath_str);
        } else {
            if (!is_child_exact(draw_str))
                props::changeChild(this, draw_str);
        }
        return;
    }

    if (isWeaponSheathed(rawPtr(mActor), mWeaponIdx_s)) {
        if (!is_child_exact(sheath_str)) {
            props::changeChild(this, sheath_str);
            return;
        }
    } else {
        if (!is_child_exact(draw_str)) {
            props::changeChild(this, draw_str);
            return;
        }
    }

    if (aiIsChildFinished(child))
        aiSetFinished(this);
    else
        aiSetFailed(this);
}

void WeaponHoldSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    struct EquipSlot {
        BOTW_PAD(0x00, 0xc);
        u8 mIsSheathed{};
        BOTW_PAD(0xd, 0x3);
    };
    BOTW_CHECK_SIZE(EquipSlot, 0x10);
    BOTW_CHECK_OFFSET(EquipSlot, mIsSheathed, 0xc);

    if (auto* slots = virtualCall<const EquipSlot*>(rawPtr(mActor), 0xe8u, 97u)) {
        const u32 idx = static_cast<u32>(*rawPtr(mWeaponIdx_s));
        const EquipSlot& slot = (idx < 6u) ? slots[idx] : slots[0];
        if (slot.mIsSheathed != 0u) {
            aiChangeChildRaw(this, rodataStr<0x1017106cu>("納刀"), params);
            return;
        }
    }
    aiChangeChildRaw(this, rodataStr<0x10171074u>("抜刀"), params);
}

bool WeaponHoldSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e244u, 0x1048e248u, 0x1017105cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017104cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1017103cu>>(type);
}

BOTW_EXPORT(0x029707dc, (&constructAiZero<WeaponHoldSelector, kAiCtor, 0x101710a0u>));
BOTW_EXPORT(0x02970848, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029708a4, &WeaponHoldSelector::enter_);
BOTW_EXPORT(0x02970944, &WeaponHoldSelector::calc_);
BOTW_EXPORT(0x02970c40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02970c7c, &aiPostLeave);
BOTW_EXPORT(0x02970c88, &WeaponHoldSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
