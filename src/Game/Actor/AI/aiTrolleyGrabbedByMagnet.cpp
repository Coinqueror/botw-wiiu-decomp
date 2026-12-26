// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyGrabbedByMagnet.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

void TrolleyGrabbedByMagnet::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

bool TrolleyGrabbedByMagnet::init_(sead::Heap* heap) { return true; }

void TrolleyGrabbedByMagnet::calc_() {
    const f32 dist = static_cast<f32>(*rawPtr(mRailDist_d));
    botw::GuestLocal<sead::Vector3f> rail_pos;
    rail_pos->x = mRailPos_d->x;
    rail_pos->y = mRailPos_d->y;
    rail_pos->z = mRailPos_d->z;

    botw::GuestLocal<sead::Vector3f> rail_dir;
    rail_dir->x = mRailDir_d->x;
    rail_dir->y = mRailDir_d->y;
    rail_dir->z = mRailDir_d->z;

    void* actor = rawPtr(mActor);
    if (!props::hasPhysicsHolder(actor)) {
        if (dist >= 0.0f && dist < 1.0f)
            aiSetFinished(this);
        else
            aiSetFailed(this);
        return;
    }

    if (dist < 0.0f)
        return;

    botw::GuestLocal<sead::Vector3f> actor_pos;
    *actor_pos.ptr() = props::readActorPos(actor);

    const sead::Vector3f actor_right = {fieldAt<be<f32>>(actor, 0x200u),
                                        fieldAt<be<f32>>(actor, 0x210u),
                                        fieldAt<be<f32>>(actor, 0x220u)};
    if (props::dotVec3(actor_right, *rail_dir.ptr()) < 0.0f) {
        rail_dir->x = -static_cast<f32>(rail_dir->x);
        rail_dir->y = -static_cast<f32>(rail_dir->y);
        rail_dir->z = -static_cast<f32>(rail_dir->z);
    }

    botw::GuestLocal<sead::Vector3f> side;
    const auto& up = botw::global_at<sead::Vector3f, 0x10549de8u>();
    botw::abi::call<void>(0x03c6fc8cu, &up, rail_dir.ptr(), side.ptr());
    props::normalizeVec3(*side.ptr());

    botw::GuestLocal<sead::Vector3f> new_up;
    botw::abi::call<void>(0x03c6fc8cu, rail_dir.ptr(), side.ptr(), new_up.ptr());

    botw::GuestLocal<props::Matrix34f> mtx;
    mtx->m[0][0] = side->x;
    mtx->m[0][1] = new_up->x;
    mtx->m[0][2] = rail_dir->x;
    mtx->m[0][3] = rail_pos->x;
    mtx->m[1][0] = side->y;
    mtx->m[1][1] = new_up->y;
    mtx->m[1][2] = rail_dir->y;
    mtx->m[1][3] = rail_pos->y;
    mtx->m[2][0] = side->z;
    mtx->m[2][1] = new_up->z;
    mtx->m[2][2] = rail_dir->z;
    mtx->m[2][3] = rail_pos->z;

    void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u));
    if (phys == nullptr)
        return;

    botw::GuestLocal<sead::Vector3f> lin_vel;
    botw::GuestLocal<sead::Vector3f> ang_vel;
    botw::GuestLocal<sead::Vector3f> out_lin;
    botw::GuestLocal<sead::Vector3f> out_ang;
    botw::abi::call<void>(0x03488aecu, phys, lin_vel.ptr());
    botw::abi::call<void>(0x03488b8cu, phys, ang_vel.ptr());
    botw::abi::call<void>(0x0348b00cu, phys, out_lin.ptr(), out_ang.ptr(), mtx.ptr());

    const f32 d = botw::abi::call<f32>(0x03c6fd44u, rail_pos.ptr(), actor_pos.ptr());
    constexpr f32 kBlendMin = 1.0f;
    constexpr f32 kBlendMax = 7.0f;
    f32 u = (d - kBlendMin) / (kBlendMax - kBlendMin);
    f32 t = 0.0f;
    if (u < 0.0f) {
        t = 1.0f;
    } else {
        if (u > 1.0f)
            u = 1.0f;
        t = 1.0f - u;
    }

    const f32 ang_len = props::normalizeVec3(*out_ang.ptr());
    const f32 clamped_len =
        (ang_len >= 0.0f ? 1.0f : -1.0f) * (std::fabs(ang_len) >= 1.0f ? 1.0f : std::fabs(ang_len));
    out_ang->x = static_cast<f32>(out_ang->x) * clamped_len;
    out_ang->y = static_cast<f32>(out_ang->y) * clamped_len;
    out_ang->z = static_cast<f32>(out_ang->z) * clamped_len;

    const f32 ax = static_cast<f32>(ang_vel->x);
    const f32 ay = static_cast<f32>(ang_vel->y);
    const f32 az = static_cast<f32>(ang_vel->z);
    out_ang->x = std::fma(static_cast<f32>(out_ang->x) - ax, t, ax);
    out_ang->y = std::fma(static_cast<f32>(out_ang->y) - ay, t, ay);
    out_ang->z = std::fma(static_cast<f32>(out_ang->z) - az, t, az);

    constexpr f32 kEpsilon = 1.1920928955078125e-7f; // 0x34000000
    botw::abi::call<void>(0x03489868u, phys, out_ang.ptr(), kEpsilon);
}

bool TrolleyGrabbedByMagnet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0d4u, 0x1048e0d0u, 0x1016bfa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016bf94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016bf84u>>(type);
}

BOTW_EXPORT(0x0293fecc, &TrolleyGrabbedByMagnet::loadParams_);

BOTW_EXPORT(0x0293f95c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0293f9b0, &TrolleyGrabbedByMagnet::init_);
BOTW_EXPORT(0x0293fa08, &TrolleyGrabbedByMagnet::calc_);
BOTW_EXPORT(0x029406e8, &TrolleyGrabbedByMagnet::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
