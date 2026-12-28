#include "Game/Actor/AI/aiDragonTurn.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using DragonTurnActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x104867c4u, 0x104867c0u, 0x100e45b0u>;

constexpr u32 kDragonTurnVfrMgrAddr = 0x1047c258u;
constexpr u32 kDragonTurnVfrSlotTableAddr = 0x1054aba0u;
constexpr u32 kDragonTurnAltTargetFlagAddr = 0x10463204u;
constexpr u32 kDragonTurnZeroVecAddr = 0x10549dd0u;
constexpr u32 kDragonTurnSetVec3SetterAddr = 0x02580b48u;
constexpr u32 kDragonTurnSetDynamicParamAddr = 0x02580e98u;
constexpr u32 kDragonTurnVec3LerpAddr = 0x0257f2d8u;

f32 selectGe(f32 cond, f32 ifGe, f32 ifLt) { return (cond >= 0.0f) ? ifGe : ifLt; }

f32 getDragonTurnVfrScale() {
    void* mgr = rawPtr(botw::global_at<gptr<void>, kDragonTurnVfrMgrAddr>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(
        *botw::guest_to_host<be<u32>>(kDragonTurnVfrSlotTableAddr + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u)
            ? static_cast<u32>(botw::global_at<be<u32>[3], kDragonTurnVfrSlotTableAddr>()[core_id])
            : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* scale_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(mgr, 0xc0u + idx * 4u));
    return static_cast<f32>(*scale_ptr);
}

bool isZeroVec3(const sead::Vector3f& v) { return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f; }

sead::Vector3f subtractVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    sead::Vector3f out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    return out;
}

sead::Vector3f addVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    sead::Vector3f out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    return out;
}

sead::Vector3f scaleVec3(const sead::Vector3f& v, f32 s) {
    sead::Vector3f out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    return out;
}

f32 vec3Length(const sead::Vector3f& v) {
    botw::GuestLocal<sead::Vector3f> tmp(v);
    return botw::abi::call<f32>(0x03c6fcf0u, tmp.ptr());
}

void normalizeVec3(sead::Vector3f& v) {
    const f32 x = v.x;
    const f32 y = v.y;
    const f32 z = v.z;
    const f32 sq_len = std::fma(z, z, std::fma(x, x, y * y));
    if (sq_len > 0.0f) {
        const f32 inv = invSqrt(sq_len);
        v.x = x * inv;
        v.y = y * inv;
        v.z = z * inv;
    }
}

void dragonTurnVec3Lerp(sead::Vector3f* out, const sead::Vector3f* a, const sead::Vector3f* b,
                        f32 t) {
    botw::abi::call<void>(kDragonTurnVec3LerpAddr, out, a, b, t);
}

struct DragonTurnMatrix34f {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(DragonTurnMatrix34f, 0x30);

struct DragonTurnRaycastQuery {
    u8 raw[0x80];
};

} // namespace

bool DragonTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb04u, 0x1048bb00u, 0x100e4560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e4550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e4540u>>(type);
}

void DragonTurn::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAvoidStartDistance_s, "AvoidStartDistance");
    getDynamicParam(&mTargetVec_d, "TargetVec");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

sead::Vector3f DragonTurn::computeTargetPos_() const {
    const f32 turn_rate = static_cast<f32>(mTurnRate);
    sead::Vector3f target_pos{};
    if (botw::global_at<u8, kDragonTurnAltTargetFlagAddr>() != 0u) {
        const auto* base = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        target_pos.x = static_cast<f32>(base->x);
        target_pos.y = std::fma(30.0f, turn_rate, static_cast<f32>(base->y));
        target_pos.z = static_cast<f32>(base->z);
        return target_pos;
    }

    if (isZeroVec3(mOffsetPos)) {
        const f32 weight = 1.0f - turn_rate;
        const auto* target_vec = rawPtr(mTargetVec_d);
        const auto* base_pos = rawPtr(mTargetPos_d);
        const sead::Vector3f offset = scaleVec3(*target_vec, weight);
        target_pos = addVec3(*base_pos, offset);
        target_pos.y = std::fma(30.0f, turn_rate, static_cast<f32>(target_pos.y));
        return target_pos;
    }

    target_pos.x = static_cast<f32>(mOffsetPos.x);
    target_pos.y = std::fma(30.0f, turn_rate, static_cast<f32>(mOffsetPos.y));
    target_pos.z = static_cast<f32>(mOffsetPos.z);
    return target_pos;
}

sead::Vector3f DragonTurn::computeMoveDir_(const sead::Vector3f& front_dir,
                                           const sead::Vector3f& dir_to_target, f32 near_ratio,
                                           f32 clamped_scale, bool is_behind, bool is_close) const {
    botw::GuestLocal<sead::Vector3f> move_dir;
    if (is_behind && !is_close) {
        botw::GuestLocal<sead::Vector3f> front_local(front_dir);
        botw::GuestLocal<sead::Vector3f> target_local(dir_to_target);
        botw::GuestLocal<sead::Vector3f> axis;
        botw::abi::call<void>(0x03c6fc8cu, front_local.ptr(), target_local.ptr(), axis.ptr());
        botw::abi::call<bool>(0x020175c4u);

        const f32 angle = 0.06f * clamped_scale;
        botw::GuestLocal<DragonTurnMatrix34f> rot_mtx;
        botw::abi::call<void>(0x02017804u, rot_mtx.ptr(), axis.ptr(), angle);
        const auto& zero_vec = botw::global_at<sead::Vector3f, kDragonTurnZeroVecAddr>();
        rot_mtx->m[0][3] = zero_vec.x;
        rot_mtx->m[1][3] = zero_vec.y;
        rot_mtx->m[2][3] = zero_vec.z;
        botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), front_local.ptr(), move_dir.ptr());
    } else {
        const f32 rem = 1.0f - static_cast<f32>(mTurnRate);
        const f32 weight = selectGe(rem - 0.1f, rem, 0.1f);
        const f32 blend = (near_ratio * weight) * clamped_scale;
        botw::GuestLocal<sead::Vector3f> front_local(front_dir);
        botw::GuestLocal<sead::Vector3f> target_local(dir_to_target);
        dragonTurnVec3Lerp(move_dir.ptr(), front_local.ptr(), target_local.ptr(), blend);
    }

    sead::Vector3f result = *move_dir;
    normalizeVec3(result);
    return result;
}

f32 DragonTurn::updateAvoidance_(void* dragon, const sead::Vector3f& actor_pos,
                                 sead::Vector3f& move_dir, f32 ray_len) {
    const f32 avoid_dist = static_cast<f32>(mAvoidDistance);
    const f32 cast_dist = selectGe(avoid_dist - ray_len, ray_len, avoid_dist);

    botw::GuestLocal<DragonTurnRaycastQuery> query;
    botw::GuestLocal<be<u32>> filter(15u);
    botw::abi::call<void>(0x034cc1f8u, query.ptr(), 0u, filter.ptr());

    constexpr u32 kLayers[] = {8u, 2u, 10u, 9u, 16u};
    for (u32 layer : kLayers) {
        botw::GuestLocal<be<u32>> layer_val(layer);
        botw::abi::call<void>(0x034c9b4cu, query.ptr(), layer_val.ptr());
    }

    botw::GuestLocal<sead::Vector3f> origin(actor_pos);
    botw::GuestLocal<sead::Vector3f> dir(move_dir);
    botw::abi::call<void>(0x034c9e7cu, query.ptr(), origin.ptr(), dir.ptr(), cast_dist);
    fieldAt<be<u32>>(query.ptr(), 0x54u) = 0u;

    f32 avoid_factor = 0.0f;
    if (botw::abi::call<u32>(0x034cc2ccu, query.ptr(), 0u) != 0u) {
        botw::GuestLocal<sead::Vector3f> hit_pos;
        botw::GuestLocal<sead::Vector3f> hit_normal;
        botw::abi::call<void>(0x034c9f68u, query.ptr(), hit_pos.ptr());
        botw::abi::call<void>(0x034ca034u, query.ptr(), hit_normal.ptr());

        const auto* mtx = botw::abi::call<const DragonTurnMatrix34f*>(0x0200fa54u, dragon);
        sead::Vector3f up_bias;
        up_bias.x = static_cast<f32>(mtx->m[0][1]);
        up_bias.y = static_cast<f32>(mtx->m[1][1]);
        up_bias.z = static_cast<f32>(mtx->m[2][1]);
        *hit_normal = addVec3(*hit_normal, up_bias);
        normalizeVec3(*hit_normal);

        dragonTurnVec3Lerp(&mAvoidDir, &mAvoidDir, hit_normal.ptr(), 0.02f);
        botw::abi::call<bool>(0x020175c4u);

        mAvoidDistance = vec3Length(subtractVec3(actor_pos, *hit_pos));
        const f32 hit_dist = vec3Length(subtractVec3(*hit_pos, actor_pos));
        const f32 start_dist = static_cast<f32>(*rawPtr(mAvoidStartDistance_s));
        avoid_factor = (start_dist - hit_dist) / start_dist;
        botw::abi::call<bool>(0x020175c4u);
    } else {
        botw::GuestLocal<sead::Vector3f> move_local(move_dir);
        dragonTurnVec3Lerp(&mAvoidDir, &mAvoidDir, move_local.ptr(), 0.01f);
        const f32 cur_avoid = static_cast<f32>(mAvoidDistance);
        const f32 start_dist = static_cast<f32>(*rawPtr(mAvoidStartDistance_s));
        mAvoidDistance = std::fma(start_dist - cur_avoid, 0.01f, cur_avoid);
        botw::abi::call<bool>(0x020175c4u);
    }

    botw::abi::call<void>(0x034cc278u, query.ptr(), 2u);
    return avoid_factor;
}

void DragonTurn::propagateVec3Param_(ksys::act::ai::ActionBase* child, const sead::Vector3f& value,
                                     const char* key_name) const {
    botw::GuestLocal<sead::Vector3f> value_local(value);
    botw::GuestLocal<sead::SafeString> key_local(key_name);
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = kDragonTurnSetVec3SetterAddr;

    auto* cur = child;
    do {
        const u8 flags = fieldAt<u8>(cur, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(cur, 0x0cu, 23);
            for (s32 i = 0; i < count; ++i) {
                void* sub = virtualCall<void*>(cur, 0x0cu, 29, i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                botw::abi::call<void>(kDragonTurnSetDynamicParamAddr, sub, value_local.ptr(),
                                      key_local.ptr(), pmf_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(kDragonTurnSetVec3SetterAddr, reinterpret_cast<u8*>(cur) + 4u,
                              value_local.ptr(), key_local.ptr());
        if ((fieldAt<u8>(cur, 0x0bu) & 0x10u) == 0u)
            return;
        cur = virtualCall<ksys::act::ai::ActionBase*>(cur, 0x0cu, 25);
    } while (cur != nullptr);
}

void DragonTurn::calc_() {
    if (virtualCall<bool>(this, 0x0cu, 4) || virtualCall<bool>(this, 0x0cu, 3))
        return;

    void* dragon = dynamicCast<DragonTurnActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (dragon == nullptr)
        return;

    botw::GuestLocal<sead::Vector3f> front_dir;
    botw::abi::call<void>(0x02013eb8u, dragon, front_dir.ptr());

    const f32 vfr_scale = getDragonTurnVfrScale();
    const f32 clamped_scale = selectGe(vfr_scale - 1.0f, 1.0f, vfr_scale);

    const sead::Vector3f target_pos = computeTargetPos_();
    const sead::Vector3f actor_pos = actorPosition(dragon);
    const sead::Vector3f delta = subtractVec3(target_pos, actor_pos);
    const f32 dist_to_target = vec3Length(delta);

    const bool is_moving = aiIsCurrentChildRaw(this, rodataStr<0x100e461cu>("移動"));
    if (is_moving) {
        f32 near_ratio = (1000.0f - dist_to_target) / 1000.0f;
        const bool is_close = dist_to_target < 30.0f;
        if (near_ratio < 0.1f)
            near_ratio = 0.1f;
        else if (near_ratio > 0.2f)
            near_ratio = 0.2f;

        sead::Vector3f dir_to_target = delta;
        normalizeVec3(dir_to_target);
        const f32 dot =
            std::fma(front_dir->z, dir_to_target.z,
                     std::fma(front_dir->x, dir_to_target.x, front_dir->y * dir_to_target.y));
        const bool is_behind = dot < 0.5f;
        botw::abi::call<bool>(0x020175c4u);

        sead::Vector3f move_dir = computeMoveDir_(*front_dir, dir_to_target, near_ratio,
                                                  clamped_scale, is_behind, is_close);

        f32 avoid_factor = 0.0f;
        if (!(static_cast<f32>(*rawPtr(mAvoidStartDistance_s)) < 0.0f)) {
            const f32 ray_len = vec3Length(delta);
            avoid_factor = updateAvoidance_(dragon, actor_pos, move_dir, ray_len);
        }

        const f32 avoid_blend = static_cast<f32>(mAvoidBlend);
        if (avoid_blend > 0.0f) {
            const sead::Vector3f scaled_avoid =
                scaleVec3(scaleVec3(mAvoidDir, avoid_blend), clamped_scale);
            move_dir = addVec3(move_dir, scaled_avoid);
            normalizeVec3(move_dir);
        }
        const f32 target_delta = std::fma(0.5f, avoid_factor, -static_cast<f32>(mAvoidBlend));
        mAvoidBlend = std::fma(target_delta * 0.01f, clamped_scale, static_cast<f32>(mAvoidBlend));

        const f32 speed_scale = getDragonTurnVfrScale();
        const f32 speed = botw::abi::call<f32>(0x0257f2bcu, this) * speed_scale;
        const sead::Vector3f combined_target =
            addVec3(*rawPtr(mTargetPos_d), *rawPtr(mTargetVec_d));
        botw::abi::call<bool>(0x020175c4u);

        if (!is_behind) {
            const f32 target_vec_len = botw::abi::call<f32>(0x03c6fcf0u, rawPtr(mTargetVec_d));
            if (isZeroVec3(mOffsetPos)) {
                const f32 turn_rate = static_cast<f32>(mTurnRate);
                if (dist_to_target < target_vec_len * turn_rate)
                    mTurnRate = turn_rate * 0.75f;
            } else {
                botw::abi::call<void>(0x0379241cu, &mOffsetTimer, -1.0f);
                if (static_cast<f32>(mOffsetTimer) < 0.0f || dist_to_target < 50.0f) {
                    mOffsetPos.x = 0.0f;
                    mOffsetPos.y = 0.0f;
                    mOffsetPos.z = 0.0f;
                    mTurnRate = 1.0f;
                }
            }
        }

        const sead::Vector3f cur_pos = actorPosition(dragon);
        sead::Vector3f next_pos = addVec3(cur_pos, scaleVec3(move_dir, speed));

        if (is_close) {
            const f32 t = dist_to_target / 30.0f;
            botw::GuestLocal<sead::Vector3f> combined_local(combined_target);
            botw::GuestLocal<sead::Vector3f> next_local(next_pos);
            botw::GuestLocal<sead::Vector3f> lerped_pos;
            dragonTurnVec3Lerp(lerped_pos.ptr(), combined_local.ptr(), next_local.ptr(), t);

            sead::Vector3f step_dir = subtractVec3(*lerped_pos, actorPosition(dragon));
            normalizeVec3(step_dir);
            next_pos = addVec3(actorPosition(dragon), scaleVec3(step_dir, speed));

            sead::Vector3f norm_target_vec = *rawPtr(mTargetVec_d);
            normalizeVec3(norm_target_vec);
            botw::GuestLocal<sead::Vector3f> target_vec_local(norm_target_vec);
            botw::GuestLocal<sead::Vector3f> move_local(move_dir);
            dragonTurnVec3Lerp(move_local.ptr(), target_vec_local.ptr(), move_local.ptr(), t);
            move_dir = *move_local;
            normalizeVec3(move_dir);

            const f32 cur_dist = vec3Length(subtractVec3(combined_target, actorPosition(dragon)));
            if (cur_dist < speed ||
                !(cur_dist > vec3Length(subtractVec3(next_pos, actorPosition(dragon))))) {
                move_dir = norm_target_vec;
                next_pos = combined_target;
                aiSetFinished(this);
            }
        }

        auto* target_child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
        propagateVec3Param_(target_child, next_pos, rodataStr<0x100e4624u>("TargetPos"));

        auto* front_child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
        sead::Vector3f neg_move_dir;
        neg_move_dir.x = -move_dir.x;
        neg_move_dir.y = -move_dir.y;
        neg_move_dir.z = -move_dir.z;
        propagateVec3Param_(front_child, neg_move_dir, rodataStr<0x100e4630u>("FrontDir"));
    }

    const f32 blend_scale = getDragonTurnVfrScale();
    const f32 next_blend = std::fma(0.01f, blend_scale, static_cast<f32>(mSpeedBlend));
    mSpeedBlend = selectGe(1.0f - next_blend, next_blend, 1.0f);
}

BOTW_EXPORT(0x0258061c, &DragonTurn::loadParams_);
BOTW_EXPORT(0x0257f394, &DragonTurn::calc_);
BOTW_EXPORT(0x0257eba4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02580fe4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02581020, &aiPostLeave);
BOTW_EXPORT(0x0258102c, &DragonTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
