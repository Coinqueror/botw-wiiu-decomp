// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseElectricParalysis.h"

#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

void HorseElectricParalysis::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    horse_detail::enterHorseStop(this, mASName_s, detail::ptrOf(mIsEnableThrowOffAttack_d),
                                 mThrowOffAttackRigidBodyName_s, 0x1006bef8u, &mTimer, &mBody);
}

void HorseElectricParalysis::calc_() {
    botw::abi::call<void>(0x023fe96cu, this);
    void* body = detail::ptrOf(mBody);
    const f32 delay = static_cast<f32>(*detail::ptrOf(mPauseDelayFrames_s));
    if (static_cast<f32>(mTimer) < delay) {
        if (body && !botw::abi::call<bool>(0x03485c18u, body) &&
            !botw::abi::call<bool>(0x03486c10u, body)) {
            botw::abi::call<void>(0x03485e4cu, body);
        }
    } else {
        if (void* comp = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424)) {
            const u16 flags = detail::readField<u16>(comp, 0x3e);
            detail::writeField<u16>(comp, 0x3e, static_cast<u16>(flags | 8u));
        }
        horse_detail::setAllAsAnimRate(detail::ptrOf(mActor), 0x1006be70u, 0.0f);
        if (body && (botw::abi::call<bool>(0x03485c18u, body) ||
                     botw::abi::call<bool>(0x03486c10u, body))) {
            botw::abi::call<void>(0x03485f68u, body);
        }
    }

    botw::abi::call<void>(0x0379241cu, &mTimer, 1.0f);
    void* horse =
        dynamicCastActor<void, horse_detail::kHorseRttiGuardAddr, horse_detail::kHorseRttiSlotAddr,
                         0x1006bee8u>(detail::ptrOf(mActor));
    if (horse && ((detail::readField<u16>(horse, 0xb4c) >> 4) & 1u) == 0u)
        detail::setFinished(this);
}

void HorseElectricParalysis::leave_() {
    horse_detail::leaveHorseStop(this, detail::ptrOf(mCanRiddenWhenLeave_s), 0x1006bef8u,
                                 0x1006be70u, detail::ptrOf(mBody), false);
}

bool HorseElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487468u, 0x1048746cu, 0x1006beb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006bea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006be98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006be88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006be78u>>(type);
}

void HorseElectricParalysis::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
    getStaticParam(&mCanRiddenWhenLeave_s, "CanRiddenWhenLeave");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mThrowOffAttackRigidBodyName_s, "ThrowOffAttackRigidBodyName");
    getDynamicParam(&mIsEnableThrowOffAttack_d, "IsEnableThrowOffAttack");
}

BOTW_EXPORT(0x022807ec, &HorseElectricParalysis::enter_);
BOTW_EXPORT(0x0228099c, &HorseElectricParalysis::calc_);
BOTW_EXPORT(0x02280b8c, &HorseElectricParalysis::leave_);
BOTW_EXPORT(0x02280d48, &HorseElectricParalysis::loadParams_);
BOTW_EXPORT(0x02280790, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022811e8, &HorseElectricParalysis::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
