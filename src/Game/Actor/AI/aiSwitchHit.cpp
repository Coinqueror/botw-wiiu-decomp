#include "Game/Actor/AI/aiSwitchHit.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

void SwitchHit::calc_() {
    botw::abi::call<void>(0x029129e8u, this);
    void* actor = rawPtr(mActor);
    mTimerReached = 0u;
    mIsActive = 0u;

    const void* sub = rawPtr(fieldAt<gptr<void>>(actor, 0x488u));
    const bool positive = sub != nullptr && static_cast<f32>(fieldAt<be<f32>>(sub, 0x14u)) > 0.0f;
    const bool active = botw::abi::call<u32>(0x02c19808u, actor) != 0u || positive;
    mIsActive = active ? 1u : 0u;

    const f32 dt = props::getCoreSlotDeltaTime(0xc0u);
    mTimerReached = static_cast<u8>(
        botw::abi::call<u32>(0x02034490u, &mTimer, static_cast<f32>(*rawPtr(mParam20)), dt));
    botw::abi::call<void>(0x029129e8u, this);

    if (botw::abi::call<u32>(0x0339a0e0u, actor) == 0u)
        return;
    if (props::isCurrentChildRodata<0x10163094u>(this, "オン待機") && mTimerReached != 0u &&
        botw::abi::call<u32>(0x0339a0d0u, actor) == 0u) {
        virtualCall<void>(this, 0x0cu, 41u);
    }
}

void SwitchHit::leave_() { botw::abi::call<void>(0x02912b24u, this); }

bool SwitchHit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd8cu, 0x1048dd90u, 0x10163080u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dd74u, 0x1048dd78u, 0x10163070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163050u>>(type);
}

BOTW_EXPORT(0x02913c5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02912918u>);
BOTW_EXPORT(0x02913d94, &SwitchHit::calc_);
BOTW_EXPORT(0x02913f44, &SwitchHit::leave_);
BOTW_EXPORT(0x029142b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029142f4, &aiPostLeave);
BOTW_EXPORT(0x02914304, &SwitchHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
