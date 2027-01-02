// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatWaitEx.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

bool WaterFloatWaitEx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af9cu, 0x1048af98u, 0x100bbb9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048af90u, 0x1048af94u, 0x100bbb8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bbb7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bbb6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bbb5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bbb4cu>>(type);
}

bool WaterFloatWaitEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245f5e4u, this, heap);
}

void WaterFloatWaitEx::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0245f5e8u, this, params);
    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (!body) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> lin_vel{};
    void* motion = botw::abi::call<void*>(0x0344e73cu, body);
    botw::abi::call<void>(0x034aaad0u, motion, lin_vel.ptr());

    const f32 zero = detail::readGlobal<f32>(0x100bbbacu);
    const f32 thirty = detail::readGlobal<f32>(0x100bbbb8u);
    const f32 one = detail::readGlobal<f32>(0x100bbbbcu);
    const f32 point_six = detail::readGlobal<f32>(0x100bbbc0u);

    const f32 vx = static_cast<f32>(lin_vel->x);
    const f32 vz = static_cast<f32>(lin_vel->z);
    detail::writeField<u32>(this, 0x70, detail::readField<u32>(lin_vel.ptr(), 0x00));
    detail::writeField<f32>(this, 0x74, zero);
    detail::writeField<u32>(this, 0x78, detail::readField<u32>(lin_vel.ptr(), 0x08));

    f32 speed = std::fmaf(vx, vx, vz * vz);
    if (speed > zero) {
        const f32 inv = detail::invSqrt(speed);
        detail::writeField<f32>(this, 0x70, detail::readField<f32>(this, 0x70) * inv);
        detail::writeField<f32>(this, 0x74, detail::readField<f32>(this, 0x74) * inv);
        detail::writeField<f32>(this, 0x78, detail::readField<f32>(this, 0x78) * inv);
        speed *= inv;
    }

    const f32 max_vel = static_cast<f32>(*detail::ptrOf(mAdditionalVelocityMax_s)) * thirty;
    f32 capped_speed = zero;
    if (!(speed < zero)) {
        capped_speed = (speed > max_vel) ? max_vel : speed;
    }

    void* cur_actor = detail::ptrOf(mActor);
    const f32 fx = detail::readField<f32>(cur_actor, 0x200);
    const f32 fy = detail::readField<f32>(cur_actor, 0x210);
    const f32 fz = detail::readField<f32>(cur_actor, 0x220);
    const f32 dx = detail::readField<f32>(this, 0x70);
    const f32 dy = detail::readField<f32>(this, 0x74);
    const f32 dz = detail::readField<f32>(this, 0x78);

    const f32 dot_xy = fx * dx + fy * dy;
    const f32 dot = std::fmaf(fz, dz, dot_xy);
    f32 weight = (dot + one) * point_six;
    const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));

    if (weight < zero) {
        weight = zero;
    } else if (weight > one) {
        weight = one;
    }

    if (len_sq > zero) {
        const f32 target_mag = capped_speed * weight;
        const f32 scaled_inv = detail::scaledInvSqrt(len_sq, target_mag);
        detail::writeField<f32>(this, 0x70, dx * scaled_inv);
        detail::writeField<f32>(this, 0x74, dy * scaled_inv);
        detail::writeField<f32>(this, 0x78, dz * scaled_inv);
    }

    botw::GuestLocal<sead::Vector3f> ang_vel{};
    botw::abi::call<void>(0x0344e698u, body, ang_vel.ptr());
    detail::writeField<u32>(this, 0x7c, detail::readField<u32>(ang_vel.ptr(), 0x00));
    detail::writeField<u32>(this, 0x80, detail::readField<u32>(ang_vel.ptr(), 0x04));
    detail::writeField<u32>(this, 0x84, detail::readField<u32>(ang_vel.ptr(), 0x08));
}

void WaterFloatWaitEx::calc_() {
    botw::abi::call<void>(0x0245f720u, this);
    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (!body) {
        detail::setFailed(this);
        return;
    }

    const f32 dt1 = detail::getWorldDelta();
    const f32 pos_decay = botw::abi::call<f32>(
        0x0421067cu, static_cast<f32>(*detail::ptrOf(mAdditionalPosReduceRatio_s)), dt1);
    const f32 add_lx = detail::readField<f32>(this, 0x70) * pos_decay;
    const f32 add_ly = detail::readField<f32>(this, 0x74) * pos_decay;
    const f32 add_lz = detail::readField<f32>(this, 0x78) * pos_decay;
    detail::writeField<f32>(this, 0x70, add_lx);
    detail::writeField<f32>(this, 0x74, add_ly);
    detail::writeField<f32>(this, 0x78, add_lz);

    botw::GuestLocal<sead::Vector3f> lin_vel{};
    botw::abi::call<void>(0x0344a890u, body, lin_vel.ptr());
    botw::GuestLocal<sead::Vector3f> new_lin_vel{};
    new_lin_vel->x = static_cast<f32>(lin_vel->x) + add_lx;
    new_lin_vel->y = static_cast<f32>(lin_vel->y) + add_ly;
    new_lin_vel->z = static_cast<f32>(lin_vel->z) + add_lz;
    botw::abi::call<void>(0x0344ae90u, body, new_lin_vel.ptr());

    const f32 ang_decay = botw::abi::call<f32>(
        0x0421067cu, static_cast<f32>(*detail::ptrOf(mAdditionalAngleReduceRatio_s)), dt1);
    const f32 add_ax = detail::readField<f32>(this, 0x7c) * ang_decay;
    const f32 add_ay = detail::readField<f32>(this, 0x80) * ang_decay;
    const f32 add_az = detail::readField<f32>(this, 0x84) * ang_decay;
    detail::writeField<f32>(this, 0x7c, add_ax);
    detail::writeField<f32>(this, 0x80, add_ay);
    detail::writeField<f32>(this, 0x84, add_az);

    botw::GuestLocal<sead::Vector3f> ang_vel{};
    botw::abi::call<void>(0x0344e698u, body, ang_vel.ptr());
    botw::GuestLocal<sead::Vector3f> new_ang_vel{};
    new_ang_vel->x = static_cast<f32>(ang_vel->x) + add_ax;
    new_ang_vel->y = static_cast<f32>(ang_vel->y) + add_ay;
    new_ang_vel->z = static_cast<f32>(ang_vel->z) + add_az;
    botw::abi::call<void>(0x0344afc8u, body, new_ang_vel.ptr());

    if (botw::abi::call<s32>(0x0245ff0cu, this, 0u, 0u, 0u, 0u, 0u) == 0)
        return;

    const u8 water_flag = detail::readField<u8>(body, 0x158);
    const u16 body_flags = detail::readField<u16>(body, 0xe6);
    if (water_flag == 1u || (body_flags & 0x10u) != 0u) {
        const f32 zero = detail::readGlobal<f32>(0x100bbbacu);
        const f32 down = detail::readGlobal<f32>(0x100bbbc8u);
        const f32 mass_scale = botw::abi::call<f32>(0x0344b76cu, body);
        botw::GuestLocal<sead::Vector3f> impulse{};
        impulse->x = zero * mass_scale;
        impulse->y = down * mass_scale;
        impulse->z = zero * mass_scale;
        botw::abi::call<void>(0x0344b794u, body, impulse.ptr());
    }

    const f32 dt2 = detail::getWorldDelta();
    const f32 flow_x = detail::readField<f32>(body, 0x14c) * dt2;
    const f32 flow_y = detail::readField<f32>(body, 0x150) * dt2;
    const f32 flow_z = detail::readField<f32>(body, 0x154) * dt2;
    const f32 mass_scale = botw::abi::call<f32>(0x0344b76cu, body);
    const f32 rate = static_cast<f32>(*detail::ptrOf(mWaterEffectSpeedRate_s));

    botw::GuestLocal<sead::Vector3f> flow_impulse{};
    flow_impulse->x = (flow_x * mass_scale) * rate;
    flow_impulse->y = (flow_y * mass_scale) * rate;
    flow_impulse->z = (flow_z * mass_scale) * rate;
    botw::abi::call<void>(0x0344b794u, body, flow_impulse.ptr());
}

void WaterFloatWaitEx::leave_() { botw::abi::tail_call<void>(0x0245f7c0u, this); }

void WaterFloatWaitEx::loadParams_() {
    botw::abi::call<void>(0x0245f7c4u, this); // uking::action::WaterFloatWait::loadParams_
    getStaticParam(&mAdditionalPosReduceRatio_s, "AdditionalPosReduceRatio");
    getStaticParam(&mAdditionalAngleReduceRatio_s, "AdditionalAngleReduceRatio");
    getStaticParam(&mAdditionalVelocityMax_s, "AdditionalVelocityMax");
    getStaticParam(&mWaterEffectSpeedRate_s, "WaterEffectSpeedRate");
}

BOTW_EXPORT(0x02460470, &WaterFloatWaitEx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0245fc48, &WaterFloatWaitEx::init_);
BOTW_EXPORT(0x0245fc4c, &WaterFloatWaitEx::enter_);
BOTW_EXPORT(0x0245ff88, &WaterFloatWaitEx::calc_);
BOTW_EXPORT(0x024602d0, &WaterFloatWaitEx::leave_);
BOTW_EXPORT(0x024602d4, &WaterFloatWaitEx::loadParams_);

} // namespace uking::action
