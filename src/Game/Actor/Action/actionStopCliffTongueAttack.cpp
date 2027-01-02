// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopCliffTongueAttack.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

f32 readCliffTongueWorldDelta() { return detail::getWorldDelta(); }

f32 stepCliffTongueAngle(f32 current, f32 target, f32 damp_base, bool snap_to_zero) {
    const f32 kOne = 1.0f;
    const f32 kDegToRad = 0.01745329238474369f;
    const f32 kMaxStepRad = 0.20943951606750488f;

    const f32 factor =
        kOne - botw::abi::call<f32>(0x0421067cu, damp_base, readCliffTongueWorldDelta());
    const f32 max_step = kMaxStepRad * readCliffTongueWorldDelta();
    const f32 min_step = kDegToRad * readCliffTongueWorldDelta();
    const f32 diff = snap_to_zero ? -current : (target - current);
    const f32 abs_diff = std::fabs(diff);
    if (abs_diff <= min_step)
        return target;

    const f32 raw_step = abs_diff * factor;
    if (raw_step > max_step)
        return (diff < 0.0f) ? (current - max_step) : (current + max_step);
    if (raw_step < min_step)
        return (diff < 0.0f) ? (current - min_step) : (current + min_step);
    return std::fmaf(diff, factor, current);
}

void writeEmptyCliffTongueString(sead::SafeString* out) {
    detail::writeGuestPtr(out, 0x0, 0x10263a00u);
    detail::writeGuestPtr(out, 0x4, 0x10263910u);
}

} // namespace

bool StopCliffTongueAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a994u, 0x1048a990u, 0x100aa0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f4cu, 0x10489f50u, 0x100aa090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aa080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aa070u>>(type);
}

bool StopCliffTongueAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023415ecu, this, heap);
}

void StopCliffTongueAttack::loadParams_() {
    botw::abi::call<void>(0x02341794u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mRigidName_s, "RigidName");
}

void StopCliffTongueAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023415f4u, this);
    f32 fres_1 = botw::abi::call<f32>(0x02950a18u, detail::ptrOf(mActor));
    detail::writeField<f32>(this, 0x38, fres_1);
    f32 fres_2 = botw::abi::call<f32>(0x02950a5cu, detail::ptrOf(mActor));
    detail::writeField<f32>(this, 0x3c, fres_2);
    detail::writeField<u32>(this, 0x34, static_cast<u32>(0u));
}

void StopCliffTongueAttack::leave_() {
    botw::abi::call<void>(0x0234174cu, this);
    botw::abi::call<void>(0x02c19c50u, detail::ptrOf(mActor), &mRigidName_s);
    botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
}

void StopCliffTongueAttack::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02341698u, this);

    const f32 kZero = 0.0f;
    const f32 kDampChase = 0.8500000238418579f;
    const f32 kDampReturn = 0.8799999952316284f;
    const u32 state = detail::readField<u32>(this, 0x34);

    if (state == 0u) {
        botw::GuestLocal<sead::SafeString> empty_str;
        writeEmptyCliffTongueString(empty_str.ptr());
        if (botw::abi::call<u32>(0x02953354u, actor, 41u, empty_str.ptr(), 0u, 0u) != 0u)
            detail::writeField<u32>(this, 0x34, 1u);
    } else if (state == 1u) {
        void* actor_val = detail::ptrOf(mActor);
        void* target_pos = detail::ptrOf(mTargetPos_d);
        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = detail::readField<f32>(actor_val, 0x204) - detail::readField<f32>(target_pos, 0x0);
        dir->y = detail::readField<f32>(actor_val, 0x214) - detail::readField<f32>(target_pos, 0x4);
        dir->z = detail::readField<f32>(actor_val, 0x224) - detail::readField<f32>(target_pos, 0x8);

        const f32 dx = static_cast<f32>(dir->x);
        const f32 dy = static_cast<f32>(dir->y);
        const f32 dz = static_cast<f32>(dir->z);
        const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (len_sq > kZero) {
            const f32 inv = detail::invSqrt(len_sq);
            dir->x = static_cast<f32>(dir->x) * inv;
            dir->y = static_cast<f32>(dir->y) * inv;
            dir->z = static_cast<f32>(dir->z) * inv;
        }
        dir->x = -static_cast<f32>(dir->x);
        dir->y = -static_cast<f32>(dir->y);
        dir->z = -static_cast<f32>(dir->z);

        botw::GuestLocal<detail::LocalStorage<0x30>> inv_mtx;
        botw::abi::call<void>(0x03c6ff74u, detail::fieldPtr(actor_val, 0x1f8), inv_mtx.ptr());
        botw::abi::call<void>(0x03c6fe08u, inv_mtx.ptr(), dir.ptr(), dir.ptr());

        const f32 raw_yaw =
            botw::abi::call<f32>(0x04210e90u, static_cast<f32>(dir->x), static_cast<f32>(dir->z));
        const f32 target_yaw = botw::abi::call<f32>(0x037cd910u, -raw_yaw);
        const f32 lx = static_cast<f32>(dir->x);
        const f32 ly = static_cast<f32>(dir->y);
        const f32 lz = static_cast<f32>(dir->z);
        const f32 xz_sq = std::fmaf(lx, lx, lz * lz);
        const f32 xz_len = (xz_sq > kZero) ? (detail::invSqrt(xz_sq) * xz_sq) : (kZero * xz_sq);
        const f32 raw_pitch = botw::abi::call<f32>(0x04210e90u, ly, xz_len);
        const f32 target_pitch = botw::abi::call<f32>(0x037cd910u, raw_pitch);

        const f32 yaw_cur = detail::readField<f32>(this, 0x38);
        detail::writeField<f32>(this, 0x38,
                                stepCliffTongueAngle(yaw_cur, target_yaw, kDampChase, false));
        const f32 pitch_cur = detail::readField<f32>(this, 0x3c);
        detail::writeField<f32>(this, 0x3c,
                                stepCliffTongueAngle(pitch_cur, target_pitch, kDampChase, false));

        botw::GuestLocal<sead::SafeString> empty_str;
        writeEmptyCliffTongueString(empty_str.ptr());
        if (botw::abi::call<u32>(0x02953354u, actor_val, 3u, empty_str.ptr(), 0u, 0u) != 0u) {
            void* atk = botw::abi::call<void*>(0x02c199c0u, actor_val);
            const s32 raw_power = botw::abi::call<s32>(0x02b71800u, actor_val);
            const u32 atk_power = (raw_power > 0) ? static_cast<u32>(raw_power) : 1u;

            void* actor_sub = detail::readPtr(actor_val, 0x39c);
            void* sub78_a = detail::readPtr(actor_sub, 0x78);
            const u32 cnt_a = detail::readField<u32>(sub78_a, 0x240);
            const u32 arr_a = detail::readField<u32>(sub78_a, 0x244) + (cnt_a > 8u ? 0x20u : 0u);
            const u32 elem_a = detail::readGuest<u32>(arr_a);
            const u32 param_a = detail::readGuest<u32>(elem_a + 0x3cu);

            void* sub78_b = detail::readPtr(actor_sub, 0x78);
            const u32 cnt_b = detail::readField<u32>(sub78_b, 0x240);
            const u32 arr_b = detail::readField<u32>(sub78_b, 0x244) + (cnt_b > 8u ? 0x20u : 0u);
            const u32 elem_b = detail::readGuest<u32>(arr_b);
            const u32 param_b = detail::readGuest<u32>(elem_b + 0x6cu);

            botw::abi::call<void>(0x02c14f90u, atk, 0x2000u, 1u, atk_power, param_a, param_b, 1u,
                                  -1, kZero, 0u, 1u, -1);
            botw::abi::call<void>(0x02c19ac4u, actor_val, detail::fieldPtr(this, 0x24), 0u);
            detail::writeField<u32>(this, 0x34, 2u);
        }
    } else if (state == 2u) {
        botw::GuestLocal<sead::SafeString> empty_str;
        writeEmptyCliffTongueString(empty_str.ptr());
        if (botw::abi::call<u32>(0x02953444u, actor, 3u, empty_str.ptr(), 0u, 0u) != 0u) {
            botw::abi::call<void>(0x02c19c50u, actor, detail::fieldPtr(this, 0x24));
            detail::writeField<u32>(this, 0x34, 3u);
        }
    } else if (state == 3u) {
        const f32 yaw_cur = detail::readField<f32>(this, 0x38);
        detail::writeField<f32>(this, 0x38,
                                stepCliffTongueAngle(yaw_cur, kZero, kDampReturn, true));
        const f32 pitch_cur = detail::readField<f32>(this, 0x3c);
        detail::writeField<f32>(this, 0x3c,
                                stepCliffTongueAngle(pitch_cur, kZero, kDampReturn, true));
    }

    botw::abi::call<void>(0x02950958u, actor, detail::readField<f32>(this, 0x38),
                          detail::readField<f32>(this, 0x3c));
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
        detail::setFinished(this);
}

BOTW_EXPORT(0x023fedfc, &StopCliffTongueAttack::enter_);
BOTW_EXPORT(0x023fee48, &StopCliffTongueAttack::calc_);
BOTW_EXPORT(0x023ff834, &StopCliffTongueAttack::leave_);
BOTW_EXPORT(0x023ff874, &StopCliffTongueAttack::loadParams_);
BOTW_EXPORT(0x023fedf8, &StopCliffTongueAttack::init_);
BOTW_EXPORT(0x023feda4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02341598u>);
BOTW_EXPORT(0x023ffcb0, &StopCliffTongueAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
