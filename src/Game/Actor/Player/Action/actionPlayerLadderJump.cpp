// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderJump.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

bool isCurrentASLadderUp(void* actor) {
    auto* cur =
        botw::abi::call<sead::SafeString*>(0x0370e458u, detail::readPtr(actor, 0x394), 0u, 0u);
    botw::GuestLocal<sead::SafeString> wanted;
    detail::writeGuestPtr(wanted.ptr(), 0x00, 0x101d2518u);
    detail::writeGuestPtr(wanted.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
#if !BOTW_GUEST_LAYOUT
    *wanted.ptr() = sead::SafeString("LadderUp");
#endif
    return horse_detail::safeStringEqual(*cur, *wanted.ptr());
}

} // namespace

bool PlayerLadderJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff80u, 0x10491020u, 0x101d24ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d24dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d24ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d24bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d24acu>>(type);
}

void PlayerLadderJump::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00200000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x00000010u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00000200u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00000080u);

    actor = detail::ptrOf(mActor);
    const f32 diff =
        (detail::readField<f32>(actor, 0x12cc) - detail::readField<f32>(actor, 0x12d8)) / 0.5f;
    detail::writeField<f32>(actor, 0x12b8, 0.0f);

    f32 jump_bonus = 6.0f;
    if (diff > 0.00999999978f) {
        if (diff > 0.5f) {
            detail::writeField<f32>(actor, 0x12b8, diff - 1.0f);
            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x12b8) > 0.0f) {
                detail::writeField<f32>(actor, 0x12b8, 0.0f);
            }
        } else {
            detail::writeField<f32>(actor, 0x12b8, diff);
        }
        actor = detail::ptrOf(mActor);
        if (!(detail::readField<f32>(actor, 0x12b8) > 0.0f) && isCurrentASLadderUp(actor)) {
            jump_bonus = 5.0f;
        }
    } else if (isCurrentASLadderUp(detail::ptrOf(mActor))) {
        jump_bonus = 5.0f;
    }

    actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x12cc,
                            std::fmaf(0.5f, jump_bonus, detail::readField<f32>(actor, 0x12cc)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                          horse_detail::rodataStr<0x101d2524u>("LadderJump"), 1u, -1.0f);
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xb9c,
                          static_cast<f32>(*detail::ptrOf(mEnergyJump_s)));
}

void PlayerLadderJump::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> vel;
    vel->x = 0.0f;
    vel->y = 0.0f;
    vel->z = 0.0f;

    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(actor, 0x394), 0u, 0u) != 0u) {
        detail::setFinished(this);
    } else {
        actor = detail::ptrOf(mActor);
        f32 fx = detail::readField<f32>(actor, 0x1570);
        f32 fy = detail::readField<f32>(actor, 0x1580);
        f32 fz = detail::readField<f32>(actor, 0x1590);
        const f32 len_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (len_sq > 0.0f) {
            const f32 inv = detail::invSqrt(len_sq);
            fx *= inv;
            fz *= inv;
        }
        const f32 angle = botw::abi::call<f32>(0x04210e90u, fx, fz);
        void* raw =
            botw::abi::call<void*>(0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
        vel->x = detail::readField<f32>(raw, 0x00);
        vel->y = detail::readField<f32>(raw, 0x04);
        vel->z = detail::readField<f32>(raw, 0x08);
        botw::abi::call<void>(0x037ce568u, vel.ptr(), angle);
        const f32 scale = detail::readField<f32>(detail::ptrOf(mActor), 0x12b8) / 6.0f + 1.0f;
        vel->x = static_cast<f32>(vel->x) * scale;
        vel->y = static_cast<f32>(vel->y) * scale;
        vel->z = static_cast<f32>(vel->z) * scale;
    }

    actor = detail::ptrOf(mActor);
    const f32 dt = detail::getWorldDelta(botw::abi::call<u32>(0x04005070u));
    detail::writeField<f32>(actor, 0x12d4,
                            detail::readField<f32>(actor, 0x12d4) + static_cast<f32>(vel->x) * dt);
    detail::writeField<f32>(actor, 0x12d8,
                            detail::readField<f32>(actor, 0x12d8) + static_cast<f32>(vel->y) * dt);
    detail::writeField<f32>(actor, 0x12dc,
                            detail::readField<f32>(actor, 0x12dc) + static_cast<f32>(vel->z) * dt);
    botw::abi::call<void>(0x02da1fc4u, detail::ptrOf(mActor),
                          detail::fieldPtr(detail::ptrOf(mActor), 0x12d4));
}

void PlayerLadderJump::loadParams_() { getStaticParam(&mEnergyJump_s, "EnergyJump"); }

void PlayerLadderJump::leave_() {
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x12d0);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x12c8);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x12cc);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d4, fval_2);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d8, fval_3);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12dc, fval_1);
}

BOTW_EXPORT(0x02ca4340, &PlayerLadderJump::enter_);
BOTW_EXPORT(0x02ca4640, &PlayerLadderJump::calc_);
BOTW_EXPORT(0x02ca487c, &PlayerLadderJump::leave_);
BOTW_EXPORT(0x02ca489c, &PlayerLadderJump::loadParams_);
BOTW_EXPORT(0x02ca4ba0, &PlayerLadderJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca4ce0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca42d4, &constructActionWithPad<PlayerLadderJump, 0x101d2548u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
