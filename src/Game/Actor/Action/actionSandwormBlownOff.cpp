// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormBlownOff.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct SandwormBlownOffMtx34 {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(SandwormBlownOffMtx34, 0x30);

inline void* getSandwormBoneNode(void* skeleton_holder, s16 index) {
    const u32 count = detail::readField<u32>(skeleton_holder, 0x1c);
    const u32 uidx = static_cast<u32>(static_cast<s32>(index));
    void* slot = nullptr;
    if (uidx < count) {
        void* array = detail::readPtr(skeleton_holder, 0x24);
        slot = detail::readPtr(array, static_cast<s32>(uidx * 4u));
    }
    return detail::readPtr(slot, 0x00);
}

inline void playSandwormAS(SandwormBlownOff* self, sead::SafeString& name, f32 blend_time) {
    name.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, self, name.cstr(), 0u, 0u, 0u, blend_time);
}

} // namespace

SandwormBlownOff* SandwormBlownOff::construct(SandwormBlownOff* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SandwormBlownOff*>(detail::allocObject(0x98u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10097774u);

    for (s32 off = 0x10; off < 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x20; off <= 0x38; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }

    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x40));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x60));

    const u32 f_val = detail::readGlobal<u32>(0x100976b4u);
    for (s32 off = 0x80; off < 0x90; off += 4)
        detail::writeField<u32>(self, off, f_val);
    detail::writeField<u32>(self, 0x90, 0u);
    detail::writeField<u8>(self, 0x94, 1u);
    return self;
}

bool SandwormBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3bcu, 0x1048a3c0u, 0x10097654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097634u>>(type);
}

bool SandwormBlownOff::init_(sead::Heap* heap) { return true; }

void SandwormBlownOff::loadParams_() {
    getStaticParam(&mLimitDamage_s, "LimitDamage");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mDamageASName_s, "DamageASName");
    getStaticParam(&mSmallDamageASName_s, "SmallDamageASName");
    getStaticParam(&mDamageRigidName_s, "DamageRigidName");
}

void SandwormBlownOff::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    const f32 neg_one = detail::readGlobal<f32>(0x100976b8u);
    if (body != nullptr) {
        const f32 zero = detail::readGlobal<f32>(0x100976b4u);
        const f32 one = detail::readGlobal<f32>(0x100976d4u);
        bool is_submerged = false;

        if (botw::abi::call<s32>(0x02b16fe8u, body) != 0) {
            const s16 bone_a0 = detail::readField<s16>(this, 0x40);
            const s16 bone_a1 = detail::readField<s16>(this, 0x42);
            const s16 bone_b0 = detail::readField<s16>(this, 0x60);
            const s16 bone_b1 = detail::readField<s16>(this, 0x62);
            if (bone_a0 != -1 && bone_a1 != -1 && bone_b0 != -1 && bone_b1 != -1) {
                void* skeleton_holder = detail::readPtr(actor, 0x330);
                if (skeleton_holder != nullptr) {
                    botw::GuestLocal<SandwormBlownOffMtx34> bone_mtx{};
                    botw::GuestLocal<sead::Vector3f> pos_a{};
                    botw::GuestLocal<sead::Vector3f> pos_b{};

                    void* node_a = getSandwormBoneNode(skeleton_holder, bone_a0);
                    detail::vcallAt<void>(node_a, 0x74, 0x74, bone_mtx.ptr(),
                                          static_cast<s32>(bone_a1));
                    detail::writeField<u32>(pos_a.ptr(), 0x00,
                                            detail::readField<u32>(bone_mtx.ptr(), 0x0c));
                    detail::writeField<u32>(pos_a.ptr(), 0x04,
                                            detail::readField<u32>(bone_mtx.ptr(), 0x1c));
                    detail::writeField<u32>(pos_a.ptr(), 0x08,
                                            detail::readField<u32>(bone_mtx.ptr(), 0x2c));

                    void* node_b = getSandwormBoneNode(skeleton_holder, bone_b0);
                    detail::vcallAt<void>(node_b, 0x74, 0x74, bone_mtx.ptr(),
                                          static_cast<s32>(bone_b1));
                    detail::writeField<u32>(pos_b.ptr(), 0x00,
                                            detail::readField<u32>(bone_mtx.ptr(), 0x0c));
                    detail::writeField<u32>(pos_b.ptr(), 0x04,
                                            detail::readField<u32>(bone_mtx.ptr(), 0x1c));
                    detail::writeField<u32>(pos_b.ptr(), 0x08,
                                            detail::readField<u32>(bone_mtx.ptr(), 0x2c));

                    botw::GuestLocal<sead::Vector3f> body_pos{};
                    botw::abi::call<void>(0x0344c0b8u, body, body_pos.ptr());
                    body_pos->y = static_cast<f32>(body_pos->y) + one;

                    if (botw::abi::call<s32>(0x02393060u, this, body_pos.ptr(), pos_a.ptr(),
                                             pos_b.ptr()) != 0) {
                        detail::writeField<f32>(this, 0x80, detail::readGlobal<f32>(0x100976d8u));
                        is_submerged = true;
                    }
                }
            }
        }

        if (!is_submerged && detail::readField<f32>(this, 0x80) > zero) {
            const f32 dt = detail::getWorldDelta();
            const f32 rem = detail::readField<f32>(this, 0x80) - dt;
            detail::writeField<f32>(this, 0x80, rem);
            if (rem > zero)
                is_submerged = true;
        }

        if (is_submerged) {
            if (detail::readGlobal<u32>(0x10488d50u) == 0u) {
                detail::writeGlobal<u32>(0x10488d50u, 1u);
                detail::writeGlobal<u32>(0x1048a3b0u, 0x100976a4u);
            }
            void* cur_actor = detail::ptrOf(mActor);
            if (cur_actor != nullptr &&
                detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x1048a3b0u)) != 0u) {
                detail::writeField<f32>(cur_actor, 0xf34, detail::readGlobal<f32>(0x100976dcu));
            }

            botw::GuestLocal<sead::Vector3f> forward{};
            forward->x = zero;
            forward->y = zero;
            forward->z = neg_one;
            botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(actor, 0x1f8), forward.ptr(),
                                  forward.ptr());

            botw::GuestLocal<sead::Vector3f> vel{};
            botw::abi::call<void>(0x0344a890u, body, vel.ptr());
            const f32 dot_xy = static_cast<f32>(vel->x) * static_cast<f32>(forward->x) +
                               static_cast<f32>(vel->y) * static_cast<f32>(forward->y);
            f32 speed = std::fmaf(static_cast<f32>(vel->z), static_cast<f32>(forward->z), dot_xy);

            const f32 dt1 = detail::getWorldDelta();
            const f32 blend =
                botw::abi::call<f32>(0x0421067cu, detail::readGlobal<f32>(0x100976e0u), dt1);
            const f32 factor = one - blend;

            const f32 dt2 = detail::getWorldDelta();
            const f32 max_step = detail::readGlobal<f32>(0x100976e4u) * dt2;

            const f32 dt3 = detail::getWorldDelta();
            const f32 min_step = detail::readGlobal<f32>(0x100976e8u) * dt3;

            const f32 target_speed = detail::readGlobal<f32>(0x100976ecu);
            const f32 diff = target_speed - speed;
            const f32 abs_diff = std::fabs(diff);
            if (abs_diff <= min_step) {
                forward->x = static_cast<f32>(forward->x) * target_speed;
                forward->y = static_cast<f32>(forward->y) * target_speed;
                forward->z = static_cast<f32>(forward->z) * target_speed;
            } else {
                const f32 delta = abs_diff * factor;
                if (delta > max_step)
                    speed = (diff >= zero) ? (speed + max_step) : (speed - max_step);
                else if (delta < min_step)
                    speed = (diff >= zero) ? (speed + min_step) : (speed - min_step);
                else
                    speed = std::fmaf(diff, factor, speed);
                forward->x = static_cast<f32>(forward->x) * speed;
                forward->y = static_cast<f32>(forward->y) * speed;
                forward->z = static_cast<f32>(forward->z) * speed;
            }

            if (static_cast<f32>(forward->x) != zero || static_cast<f32>(forward->y) != zero ||
                static_cast<f32>(forward->z) != zero) {
                detail::writeField<u32>(forward.ptr(), 0x04,
                                        detail::readField<u32>(vel.ptr(), 0x04));
                botw::abi::call<void>(0x0344ae90u, body, forward.ptr());
            } else {
                botw::abi::call<void>(0x02b73a54u, body, detail::readGlobal<f32>(0x100976f0u));
            }
            botw::abi::call<void>(0x02b744a0u, body, detail::readGlobal<f32>(0x100976ccu));
        } else {
            botw::abi::call<void>(0x02b73a54u, body, detail::readGlobal<f32>(0x100976f0u));
            botw::abi::call<void>(0x02b744a0u, body, detail::readGlobal<f32>(0x100976ccu));
        }
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x84));
    if (detail::readField<f32>(this, 0x84) > detail::readGlobal<f32>(0x100976f4u)) {
        const s32* hp_ptr = detail::vcallAt<const s32*>(actor, 0xe8, 0x2bc);
        const s32 cur_hp = hp_ptr ? detail::readField<s32>(hp_ptr, 0x00) : 1;
        const s32 damage_taken = detail::readField<s32>(this, 0x90) - cur_hp;
        if (damage_taken >= static_cast<s32>(*detail::ptrOf(mLimitDamage_s)))
            detail::setFinished(this);
    } else {
        detail::setFinished(this);
    }

    void* hit_info = botw::abi::call<void*>(0x02b62bc8u, actor);
    if (detail::readField<u8>(this, 0x94) == 0u && hit_info != nullptr &&
        (detail::readField<u16>(hit_info, 0x18e) & 2u) != 0u) {
        const u8 empty_term = detail::readGlobal<u8>(0x10263a00u);
        bool hit_damage_rigid = false;
        if (static_cast<u8>(*mDamageRigidName_s.cstr()) != empty_term) {
            void* mgr = botw::abi::call<void*>(0x02c19610u);
            detail::vcallAt<void>(mgr, 0x04, 0x1c);
            mDamageRigidName_s.callAssureTermination();
            void* rigid = botw::abi::call<void*>(
                0x037a7f44u, actor, detail::readField<u32>(mgr, 0x00), mDamageRigidName_s.cstr());
            if (rigid != nullptr && detail::vcallAt<u32>(hit_info, 0x1c, 0x134, rigid) != 0u)
                hit_damage_rigid = true;
        }

        if (hit_damage_rigid) {
            if (static_cast<u8>(*mDamageASName_s.cstr()) != empty_term)
                playSandwormAS(this, mDamageASName_s, neg_one);
        } else {
            if (static_cast<u8>(*mSmallDamageASName_s.cstr()) != empty_term)
                playSandwormAS(this, mSmallDamageASName_s, neg_one);
        }

        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u)
            return;
        playSandwormAS(this, mASName_s, neg_one);
        return;
    }

    detail::writeField<u8>(this, 0x94, 0u);
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
        playSandwormAS(this, mASName_s, neg_one);
}

void SandwormBlownOff::leave_() {
    detail::writeField<u16>(this, 0x62, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(this, 0x40, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(this, 0x42, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(this, 0x60, static_cast<u16>(0xffffffffu));
    auto* gval_1 = detail::readGlobalPtr(0x10488d50u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048a3b0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0xf34, 0.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x10488d50u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x1048a3b0u, static_cast<u32>(0x100976a4u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048a3b0u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0xf34, 0.0f);
        return;
    }
}

BOTW_EXPORT(0x02392cc4, &SandwormBlownOff::construct);
BOTW_EXPORT(0x023931dc, &SandwormBlownOff::calc_);
BOTW_EXPORT(0x023938c4, &SandwormBlownOff::leave_);
BOTW_EXPORT(0x02393d80, &SandwormBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02392eac, &SandwormBlownOff::init_);
BOTW_EXPORT(0x02393964, &SandwormBlownOff::loadParams_);

} // namespace uking::action
