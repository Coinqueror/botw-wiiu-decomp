// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDriven.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void MoveByAnimeDriven::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mHasRegisteredBone = 0u;
    void* actor = detail::ptrOf(mActor);
    void* as_ctrl = detail::readPtr(actor, 0x394);
    if (as_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    const u32 as_name = detail::vcallAt<u32>(this, 0x0c, 0x104);
#if BOTW_GUEST_LAYOUT
    const u32 ignore_same = detail::ptrOf(mIsIgnoreSameAS_s)->raw_be();
#else
    const u32 ignore_same = detail::readBool(*detail::ptrOf(mIsIgnoreSameAS_s)) ? 1u : 0u;
#endif
    botw::abi::call<void>(0x037946f0u, this, as_name, ignore_same, 0u, 0u, -1.0f);

    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x022fae54u;
    if (botw::abi::call<u32>(0x03712d8cu, as_ctrl, 0u, 0u, pmf.ptr()) == 0u) {
        detail::setFailed(this);
        return;
    }

    if (static_cast<u8>(mTargetBoneName_s.cstr()[0]) != horse_detail::nullByte()) {
        botw::GuestLocal<sead::SafeString> cur_bone;
        detail::writeGuestPtr(cur_bone.ptr(), 0x00, 0x1007cf78u);
        detail::writeGuestPtr(cur_bone.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);

        const s16 model_idx = detail::readField<s16>(as_ctrl, 0x0c);
        const s16 bone_idx = detail::readField<s16>(as_ctrl, 0x0e);
        if (model_idx != -1 && bone_idx != -1) {
            void* model_list = detail::readPtr(detail::ptrOf(mActor), 0x330);
            const u32 count = detail::readField<u32>(model_list, 0x1c);
            void* unit = nullptr;
            if (static_cast<u32>(model_idx) < count) {
                void* arr = detail::readPtr(model_list, 0x24);
                unit = detail::readPtr(arr, static_cast<s32>(model_idx) * 4);
            }
            void* model = detail::readPtr(unit, 0x00);
            botw::GuestLocal<sead::SafeString> bone_name;
            detail::vcallAt<void>(model, 0x74, 0x44, bone_name.ptr());
            botw::abi::call<void>(0x030b0cb8u, cur_bone.ptr(), bone_name.ptr());
        }

        if (!horse_detail::safeStringEqual(*cur_bone.ptr(), mTargetBoneName_s)) {
            botw::abi::call<void>(0x0370ea1cu, as_ctrl, &mTargetBoneName_s);
            mHasRegisteredBone = 1u;

            botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_recheck;
            pmf_recheck->delta = 0;
            pmf_recheck->index = -1;
            pmf_recheck->fn_or_vptr_off = 0x022fae54u;
            if (botw::abi::call<u32>(0x03712d8cu, as_ctrl, 0u, 0u, pmf_recheck.ptr()) == 0u ||
                detail::readField<s16>(as_ctrl, 0x0c) == -1 ||
                detail::readField<s16>(as_ctrl, 0x0e) == -1) {
                detail::setFailed(this);
                return;
            }
        }
    }

    if (detail::readBool(*detail::ptrOf(mIsChangeable_s))) {
        mFlags.set(Flag_Changeable);
    }
}

void MoveByAnimeDriven::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* as_ctrl = detail::readPtr(actor, 0x394);
    void* char_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (as_ctrl == nullptr || char_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    u32 as_name = 0u;
    if (botw::abi::call<u32>(0x0344a464u, char_ctrl) != 3u) {
        detail::vcallAt<void>(this, 0x0c, 0x10c);
        as_name = detail::vcallAt<u32>(this, 0x0c, 0x104);
    } else {
        botw::GuestLocal<sead::Vector3f> delta;
        void* raw_delta = botw::abi::call<void*>(0x0370eda4u, as_ctrl);
        delta->x = detail::readField<f32>(raw_delta, 0x00);
        delta->y = detail::readField<f32>(raw_delta, 0x04);
        delta->z = detail::readField<f32>(raw_delta, 0x08);

        botw::GuestLocal<sead::Vector3f> rot;
        void* raw_rot = botw::abi::call<void*>(0x0370edecu, as_ctrl);
        rot->x = detail::readField<f32>(raw_rot, 0x00);
        rot->y = detail::readField<f32>(raw_rot, 0x04);
        rot->z = detail::readField<f32>(raw_rot, 0x08);

        botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8),
                              delta.ptr(), delta.ptr());

        f32 dx = static_cast<f32>(delta->x);
        f32 dy = static_cast<f32>(delta->y);
        f32 dz = static_cast<f32>(delta->z);
        const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        f32 len = len_sq;
        if (len_sq > 0.0f) {
            const f32 inv = detail::invSqrt(len_sq);
            dx *= inv;
            dy *= inv;
            dz *= inv;
            len = len_sq * inv;
            delta->x = dx;
            delta->y = dy;
            delta->z = dz;
        }
        if (dx == 0.0f && dy == 0.0f && dz == 0.0f) {
            delta->x = detail::readField<f32>(char_ctrl, 0x34);
            delta->y = detail::readField<f32>(char_ctrl, 0x38);
            delta->z = detail::readField<f32>(char_ctrl, 0x3c);
        }

        botw::abi::call<void>(0x0344a2b8u, char_ctrl, 1.0f);
        botw::abi::call<void>(0x0344a2c8u, char_ctrl, 0.0f);
        botw::abi::call<void>(0x0344a29cu, char_ctrl, delta.ptr());
        botw::abi::call<void>(0x03448b44u, char_ctrl, len * 30.0f);

        rot->x = static_cast<f32>(rot->x) * 30.0f;
        rot->y = static_cast<f32>(rot->y) * 30.0f;
        rot->z = static_cast<f32>(rot->z) * 30.0f;
        botw::abi::call<void>(0x0344afc8u, char_ctrl, rot.ptr());

        as_name = detail::vcallAt<u32>(this, 0x0c, 0x104);
    }

    auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
    botw::GuestLocal<sead::SafeString> wanted;
    detail::writeField<u32>(wanted.ptr(), 0x00, as_name);
    detail::writeGuestPtr(wanted.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);

    if (horse_detail::safeStringEqual(*cur_as, *wanted.ptr()) &&
        botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        detail::setFinished(this);
    }
}

void MoveByAnimeDriven::loadParams_() {
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

bool MoveByAnimeDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x1007cf64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007cf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007cf44u>>(type);
}

void MoveByAnimeDriven::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x28);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x28, static_cast<u8>(0u));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::tail_call<void>(0x0370ebdcu, val_2);
}

BOTW_EXPORT(0x022fa48c, &MoveByAnimeDriven::enter_);
BOTW_EXPORT(0x022fa8e0, &MoveByAnimeDriven::calc_);
BOTW_EXPORT(0x022fac4c, &MoveByAnimeDriven::leave_);
BOTW_EXPORT(0x022fa430, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022fac6c, &MoveByAnimeDriven::loadParams_);
BOTW_EXPORT(0x022fae64, &MoveByAnimeDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
