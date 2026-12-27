// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalASPlayCheckMoveDir.h"

#include "Game/Actor/Action/actionHorseAnimalHelpers.h"
#include "Game/Actor/Action/actionMath.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalASPlayCheckMoveDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873b8u, 0x104873b4u, 0x10016e84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10016e74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016e64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016e54u>>(type);
}

bool AnimalASPlayCheckMoveDir::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e7c74u, this, heap);
}
void AnimalASPlayCheckMoveDir::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021e7c7cu, this, params);
}
void AnimalASPlayCheckMoveDir::leave_() { botw::abi::tail_call<void>(0x021e8108u, this); }
void AnimalASPlayCheckMoveDir::loadParams_() { botw::abi::tail_call<void>(0x021e810cu, this); }

BOTW_EXPORT(0x020c1488, &AnimalASPlayCheckMoveDir::init_);
void AnimalASPlayCheckMoveDir::calc_() {
    constexpr f32 kTurnScale = 30.0f;
    constexpr f32 kEpsilon = 1.1920928955078125e-7f;
    botw::abi::call<void>(0x021e7facu, this);

    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    void* nav = botw::abi::call<void*>(0x037966a8u, actor);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x424);
    if (!as_list || !nav || !comp) {
        detail::setFailed(this);
        return;
    }

    if (((detail::readField<u32>(comp, 0x00) >> 2) & 1u) != 0u) {
        botw::abi::call<void>(0x0344a2b8u, nav, 1.0f);
        botw::abi::call<void>(0x0344a2c8u, nav, 0.0f);
        return;
    }

    const auto* raw_dir = botw::abi::call<const sead::Vector3f*>(0x0370eda4u, as_list);
    botw::GuestLocal<sead::Vector3f> src_dir(*raw_dir);
    botw::GuestLocal<sead::Vector3f> move_dir;
    botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(actor, 0x1f8), src_dir.ptr(),
                          move_dir.ptr());

    f32 mx = static_cast<f32>(move_dir->x);
    f32 my = static_cast<f32>(move_dir->y);
    f32 mz = static_cast<f32>(move_dir->z);
    const f32 mlen_sq = std::fma(mz, mz, std::fma(mx, mx, my * my));
    f32 mlen = mlen_sq;
    if (mlen_sq > 0.0f) {
        const f32 inv = detail::invSqrt(mlen_sq);
        mx *= inv;
        my *= inv;
        mz *= inv;
        mlen = mlen_sq * inv;
        move_dir->x = mx;
        move_dir->y = my;
        move_dir->z = mz;
    }

    if (botw::abi::call<u32>(0x02b6882cu, actor, move_dir.ptr(), 0u, 1u, 0u, mlen) != 0u) {
        src_dir->x = 0.0f;
        src_dir->y = 0.0f;
        src_dir->z = 0.0f;
    }

    botw::GuestLocal<sead::Vector3f> mtx_col2(sead::Vector3f(detail::readField<f32>(actor, 0x200),
                                                             detail::readField<f32>(actor, 0x210),
                                                             detail::readField<f32>(actor, 0x220)));
    botw::GuestLocal<sead::Vector3f> fwd;
    botw::abi::call<void>(0x02b6659cu, fwd.ptr(), actor);

    f32 nx = -static_cast<f32>(fwd->x);
    f32 ny = -static_cast<f32>(fwd->y);
    f32 nz = -static_cast<f32>(fwd->z);
    const f32 nlen_sq = std::fma(nz, nz, std::fma(nx, nx, ny * ny));
    f32 nlen = nlen_sq;
    if (nlen_sq > 0.0f) {
        const f32 inv = detail::invSqrt(nlen_sq);
        nx *= inv;
        ny *= inv;
        nz *= inv;
        nlen = nlen_sq * inv;
    }

    botw::GuestLocal<sead::Vector3f> up_vec(sead::Vector3f(nx, ny, nz));
    if (nlen < kEpsilon) {
        up_vec->x = detail::readGlobal<f32>(0x10549de8u);
        up_vec->y = detail::readGlobal<f32>(0x10549decu);
        up_vec->z = detail::readGlobal<f32>(0x10549df0u);
    }

    botw::GuestLocal<sead::Vector3f> basis(*mtx_col2);
    botw::abi::call<void>(0x037cfcc4u, basis.ptr(), basis.ptr(), up_vec.ptr());
    f32 bx = static_cast<f32>(basis->x);
    f32 by = static_cast<f32>(basis->y);
    f32 bz = static_cast<f32>(basis->z);
    const f32 blen_sq = std::fma(bz, bz, std::fma(bx, bx, by * by));
    if (blen_sq > 0.0f) {
        const f32 inv = detail::invSqrt(blen_sq);
        bx *= inv;
        by *= inv;
        bz *= inv;
        basis->x = bx;
        basis->y = by;
        basis->z = bz;
    }
    botw::abi::call<void>(0x0344a29cu, nav, basis.ptr());

    const f32 dir_x = static_cast<f32>(src_dir->x);
    const f32 dir_z = static_cast<f32>(src_dir->z);
    if (dir_x == 0.0f && dir_z == 0.0f) {
        botw::abi::call<void>(0x03448b44u, nav, 0.0f);
        botw::abi::call<void>(0x0344a2b8u, nav, 1.0f);
        botw::abi::call<void>(0x0344a2c8u, nav, 0.0f);
    } else if (std::fabs(dir_z) >= std::fabs(dir_x)) {
        botw::abi::call<void>(0x03448b44u, nav, dir_z * kTurnScale);
        botw::abi::call<void>(0x0344a2b8u, nav, 1.0f);
        f32 ratio = dir_x / dir_z;
        if (ratio < -1.0f)
            ratio = -1.0f;
        else if (ratio > 1.0f)
            ratio = 1.0f;
        botw::abi::call<void>(0x0344a2c8u, nav, ratio);
    } else {
        botw::abi::call<void>(0x03448b44u, nav, dir_x * kTurnScale);
        f32 ratio = dir_z / dir_x;
        if (ratio < -1.0f)
            ratio = -1.0f;
        else if (ratio > 1.0f)
            ratio = 1.0f;
        botw::abi::call<void>(0x0344a2b8u, nav, ratio);
        botw::abi::call<void>(0x0344a2c8u, nav, 1.0f);
    }

    void* vel_src = botw::abi::call<void*>(0x0370edecu, as_list);
    botw::GuestLocal<detail::LocalStorage<0x30>> rot_mtx;
    botw::abi::call<void>(0x037d045cu, rot_mtx.ptr(), basis.ptr(), detail::globalPtr(0x10549de8u),
                          detail::globalPtr(0x10549dd0u), 0u);
    botw::GuestLocal<sead::Vector3f> vel_out;
    botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), vel_src, vel_out.ptr());
    botw::abi::call<void>(0x0344afc8u, nav, vel_out.ptr());
}

BOTW_EXPORT(0x020c148c, &AnimalASPlayCheckMoveDir::enter_);
BOTW_EXPORT(0x020c1490, &AnimalASPlayCheckMoveDir::calc_);
BOTW_EXPORT(0x020c19d0, &AnimalASPlayCheckMoveDir::leave_);
BOTW_EXPORT(0x020c19d4, &AnimalASPlayCheckMoveDir::loadParams_);
BOTW_EXPORT(0x020c1434, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e7c20u>);
BOTW_EXPORT(0x020c1acc, &AnimalASPlayCheckMoveDir::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c13d0,
            &constructActionWithPad<AnimalASPlayCheckMoveDir, 0x10016eb8u, 0x021e7b34u, 0x24u>);

} // namespace uking::action
