// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonReturn.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using DragonReturnActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x104867c4u, 0x104867c0u, 0x100e3c58u>;

constexpr u32 kDragonReturnVfrMgrAddr = 0x1047c258u;
constexpr u32 kDragonReturnVfrSlotTableAddr = 0x1054aba0u;
constexpr u32 kDragonReturnZeroVecAddr = 0x10549dd0u;
constexpr u32 kDragonReturnSetVec3SetterAddr = 0x02578c20u;
constexpr u32 kDragonReturnSetDynamicParamAddr = 0x02578de0u;
constexpr u32 kDragonReturnVec3LerpAddr = 0x02577614u;
constexpr u32 kDragonReturnPackCtorCbAddr = 0x02578c88u;
constexpr u32 kDragonReturnPackDtorCbAddr = 0x02578d24u;
constexpr u32 kDragonReturnAnimFrameGetterAddr = 0x037162d8u;

f32 selectGe(f32 cond, f32 if_ge, f32 if_lt) { return (cond >= 0.0f) ? if_ge : if_lt; }

f32 getDragonReturnVfrScale() {
    void* mgr = rawPtr(botw::global_at<gptr<void>, kDragonReturnVfrMgrAddr>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(
        *botw::guest_to_host<be<u32>>(kDragonReturnVfrSlotTableAddr + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(
                             botw::global_at<be<u32>[3], kDragonReturnVfrSlotTableAddr>()[core_id])
                       : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* scale_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(mgr, 0xc0u + idx * 4u));
    return static_cast<f32>(*scale_ptr);
}

sead::Vector3f addVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    sead::Vector3f out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    return out;
}

sead::Vector3f subtractVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    sead::Vector3f out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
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

void normalizeXZ(sead::Vector3f& v) {
    const f32 x = v.x;
    const f32 z = v.z;
    const f32 sq_len = std::fma(x, x, z * z);
    if (sq_len > 0.0f) {
        const f32 inv = invSqrt(sq_len);
        v.x = x * inv;
        v.y = static_cast<f32>(v.y) * inv;
        v.z = z * inv;
    }
}

void dragonReturnVec3Lerp(sead::Vector3f* out, const sead::Vector3f* a, const sead::Vector3f* b,
                          f32 t) {
    botw::abi::call<void>(kDragonReturnVec3LerpAddr, out, a, b, t);
}

struct DragonReturnMatrix34f {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(DragonReturnMatrix34f, 0x30);

struct DragonReturnMemberFuncPtr {
    be<u32> delta{};
    be<u32> addr{};
};
BOTW_CHECK_SIZE(DragonReturnMemberFuncPtr, 0x08);

struct DragonReturnRaycastQuery {
    u8 raw[0x80];
};

struct DragonReturnParamPackBuf {
    u8 raw[0x688];
};

} // namespace

bool DragonReturn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048baf8u, 0x1048baf4u, 0x100e3c08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e3bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e3be8u>>(type);
}

bool DragonReturn::init_(sead::Heap* heap) { return true; }

void DragonReturn::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mChangeMoveHeight_s, "ChangeMoveHeight");
    getStaticParam(&mFinishHeight_s, "FinishHeight");
    getStaticParam(&mAngle_s, "Angle");
    getStaticParam(&mAvoidStartDistance_s, "AvoidStartDistance");
    getStaticParam(&mReturnStartFrame_s, "ReturnStartFrame");
}

void DragonReturn::initTargetDir_() {
    botw::abi::call<bool>(0x03192054u, &mTargetDir);
    mTargetDir.y = 0.0f;
    normalizeXZ(mTargetDir);

    const f32 angle = static_cast<f32>(*rawPtr(mAngle_s));
    mTargetDir.y = botw::abi::call<f32>(0x04210340u, angle);
    normalizeVec3(mTargetDir);
    mHasInitDir = 1u;
}

sead::Vector3f DragonReturn::computeMoveDir_(const sead::Vector3f& front_dir,
                                             const sead::Vector3f& desired_dir, f32 clamped_scale,
                                             bool is_behind) const {
    botw::GuestLocal<sead::Vector3f> move_dir;
    if (is_behind) {
        botw::GuestLocal<sead::Vector3f> front_local(front_dir);
        botw::GuestLocal<sead::Vector3f> desired_local(desired_dir);
        botw::GuestLocal<sead::Vector3f> axis;
        botw::abi::call<void>(0x03c6fc8cu, front_local.ptr(), desired_local.ptr(), axis.ptr());
        botw::abi::call<bool>(0x020175c4u);

        const f32 angle = 0.01f * clamped_scale;
        botw::GuestLocal<DragonReturnMatrix34f> rot_mtx;
        botw::abi::call<void>(0x02017804u, rot_mtx.ptr(), axis.ptr(), angle);
        const auto& zero_vec = botw::global_at<sead::Vector3f, kDragonReturnZeroVecAddr>();
        rot_mtx->m[0][3] = zero_vec.x;
        rot_mtx->m[1][3] = zero_vec.y;
        rot_mtx->m[2][3] = zero_vec.z;
        botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), front_local.ptr(), move_dir.ptr());
    } else {
        const f32 rate = static_cast<f32>(*rawPtr(mRotateRate_s)) * clamped_scale;
        botw::GuestLocal<sead::Vector3f> front_local(front_dir);
        botw::GuestLocal<sead::Vector3f> desired_local(desired_dir);
        dragonReturnVec3Lerp(move_dir.ptr(), front_local.ptr(), desired_local.ptr(), rate);
    }

    sead::Vector3f result = *move_dir;
    normalizeVec3(result);
    return result;
}

f32 DragonReturn::updateAvoidance_(void* dragon, const sead::Vector3f& actor_pos,
                                   sead::Vector3f& move_dir) {
    const f32 cast_dist = static_cast<f32>(mAvoidDistance);

    botw::GuestLocal<DragonReturnRaycastQuery> query;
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

        const auto* mtx = botw::abi::call<const DragonReturnMatrix34f*>(0x0200fa54u, dragon);
        sead::Vector3f up_bias;
        up_bias.x = static_cast<f32>(mtx->m[0][1]);
        up_bias.y = static_cast<f32>(mtx->m[1][1]);
        up_bias.z = static_cast<f32>(mtx->m[2][1]);
        *hit_normal = addVec3(*hit_normal, up_bias);
        normalizeVec3(*hit_normal);

        dragonReturnVec3Lerp(&mAvoidDir, &mAvoidDir, hit_normal.ptr(), 0.02f);
        botw::abi::call<bool>(0x020175c4u);

        mAvoidDistance = vec3Length(subtractVec3(actor_pos, *hit_pos));
        const f32 hit_dist = vec3Length(subtractVec3(*hit_pos, actor_pos));
        const f32 start_dist = static_cast<f32>(*rawPtr(mAvoidStartDistance_s));
        avoid_factor = (start_dist - hit_dist) / start_dist;
        botw::abi::call<bool>(0x020175c4u);
    } else {
        botw::GuestLocal<sead::Vector3f> move_local(move_dir);
        dragonReturnVec3Lerp(&mAvoidDir, &mAvoidDir, move_local.ptr(), 0.01f);
        const f32 cur_avoid = static_cast<f32>(mAvoidDistance);
        const f32 start_dist = static_cast<f32>(*rawPtr(mAvoidStartDistance_s));
        mAvoidDistance = std::fma(start_dist - cur_avoid, 0.01f, cur_avoid);
        botw::abi::call<bool>(0x020175c4u);
    }

    botw::abi::call<void>(0x034cc278u, query.ptr(), 2u);
    return avoid_factor;
}

void DragonReturn::propagateVec3Param_(ksys::act::ai::ActionBase* child,
                                       const sead::Vector3f& value, const char* key_name) const {
    botw::GuestLocal<sead::Vector3f> value_local(value);
    botw::GuestLocal<sead::SafeString> key_local(key_name);
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = kDragonReturnSetVec3SetterAddr;

    auto* cur = child;
    do {
        const u8 flags = fieldAt<u8>(cur, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(cur, 0x0cu, 23);
            for (s32 i = 0; i < count; ++i) {
                void* sub = virtualCall<void*>(cur, 0x0cu, 29, i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                botw::abi::call<void>(kDragonReturnSetDynamicParamAddr, sub, value_local.ptr(),
                                      key_local.ptr(), pmf_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(kDragonReturnSetVec3SetterAddr, reinterpret_cast<u8*>(cur) + 4u,
                              value_local.ptr(), key_local.ptr());
        if ((fieldAt<u8>(cur, 0x0bu) & 0x10u) == 0u)
            return;
        cur = virtualCall<ksys::act::ai::ActionBase*>(cur, 0x0cu, 25);
    } while (cur != nullptr);
}

void DragonReturn::tryChangeToHighAltitude_(void* dragon, const sead::Vector3f& front_dir,
                                            const sead::Vector3f& actor_pos) {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
    if (virtualCall<bool>(child, 0x0cu, 4) || virtualCall<bool>(child, 0x0cu, 3) ||
        !virtualCall<bool>(child, 0x0cu, 5))
        return;

    if (!(actor_pos.y > static_cast<f32>(*rawPtr(mChangeMoveHeight_s))))
        return;

    if (!aiIsCurrentChildRaw(this, rodataStr<0x100e3cb8u>("移動")))
        return;

    const f32 speed = botw::abi::call<f32>(0x025775f8u, this);
    const sead::Vector3f step = scaleVec3(front_dir, speed);
    const f32 vfr_scale = getDragonReturnVfrScale();
    const sead::Vector3f next_pos = addVec3(actor_pos, scaleVec3(step, vfr_scale));

    botw::GuestLocal<DragonReturnParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, kDragonReturnPackCtorCbAddr);
    fieldAt<be<u32>>(pack.ptr(), 0x684u) = 0u;

    botw::GuestLocal<sead::Vector3f> pos_local(next_pos);
    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x100e3cdcu>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos_local.ptr(), target_key.ptr(), -1);

    sead::Vector3f neg_front;
    neg_front.x = -front_dir.x;
    neg_front.y = -front_dir.y;
    neg_front.z = -front_dir.z;
    botw::GuestLocal<sead::Vector3f> front_local(neg_front);
    botw::GuestLocal<sead::SafeString> front_key(rodataStr<0x100e3ce8u>("FrontDir"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), front_local.ptr(), front_key.ptr(), -1);

    botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x100e3cc0u>("高高度飛行"),
                          pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, kDragonReturnPackDtorCbAddr, 0u, 0u);
}

void DragonReturn::updateCloudEffect_(void* dragon, const sead::Vector3f& actor_pos) {
    const f32 finish_y = static_cast<f32>(*rawPtr(mFinishHeight_s));
    if (!(actor_pos.y > finish_y - 600.0f))
        return;

    if (mCloudStarted == 0u) {
        botw::abi::call<void>(0x0383e968u, dragon, rodataStr<0x100e3cd0u>("DragonCloud"), 2u,
                              &mCloudEffectHandle);
        mCloudStarted = 1u;
    }

    sead::Vector3f move_dir;
    move_dir.x = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x25cu));
    move_dir.y = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x260u));
    move_dir.z = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x264u));
    normalizeVec3(move_dir);

    const f32 target_y = static_cast<f32>(*rawPtr(mFinishHeight_s));
    sead::Vector3f probe_pos = actorPosition(rawPtr(mActor));
    f32 step = 100.0f;
    for (s32 i = 0; i < 1000; ++i) {
        probe_pos = addVec3(probe_pos, scaleVec3(move_dir, step));
        const f32 diff = static_cast<f32>(probe_pos.y) - target_y;
        if (std::fabs(diff) < 1.0f)
            break;
        if ((diff > 0.0f && step > 0.0f) || (!(diff > 0.0f) && step < 0.0f))
            step *= -0.5f;
    }

    botw::GuestLocal<sead::Vector3f> pos_local(probe_pos);
    botw::abi::call<void>(0x0383f3d8u, &mCloudEffectHandle, pos_local.ptr());
}

void DragonReturn::calc_() {
    if (virtualCall<bool>(this, 0x0cu, 4) || virtualCall<bool>(this, 0x0cu, 3))
        return;

    void* dragon = dynamicCast<DragonReturnActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (dragon == nullptr)
        return;

    if (mHasInitDir == 0u)
        initTargetDir_();
    else
        botw::abi::call<bool>(0x020175c4u);

    botw::GuestLocal<sead::Vector3f> front_dir;
    botw::abi::call<void>(0x02013eb8u, dragon, front_dir.ptr());

    const f32 vfr_scale = getDragonReturnVfrScale();
    const f32 clamped_scale = selectGe(vfr_scale - 1.0f, 1.0f, vfr_scale);

    botw::GuestLocal<DragonReturnMemberFuncPtr> get_fn;
    get_fn->delta = 0x0000ffffu;
    get_fn->addr = kDragonReturnAnimFrameGetterAddr;
    void* model_sub = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    const f32 anim_frame = botw::abi::call<f32>(0x03712cfcu, model_sub, 0u, 0u, get_fn.ptr());

    const bool is_moving = aiIsCurrentChildRaw(this, rodataStr<0x100e3cb8u>("移動"));
    const bool is_flying =
        is_moving || aiIsCurrentChildRaw(this, rodataStr<0x100e3cc0u>("高高度飛行"));

    bool started_return = false;
    if (is_flying) {
        started_return = anim_frame > static_cast<f32>(*rawPtr(mReturnStartFrame_s));
        sead::Vector3f desired_dir = started_return ? mTargetDir : *front_dir;
        normalizeVec3(desired_dir);

        const f32 dot =
            std::fma(front_dir->z, desired_dir.z,
                     std::fma(front_dir->x, desired_dir.x, front_dir->y * desired_dir.y));
        const bool is_behind = dot < 0.5f;
        botw::abi::call<bool>(0x020175c4u);

        sead::Vector3f move_dir =
            computeMoveDir_(*front_dir, desired_dir, clamped_scale, is_behind);

        f32 avoid_factor = 0.0f;
        if (!(static_cast<f32>(*rawPtr(mAvoidStartDistance_s)) < 0.0f))
            avoid_factor = updateAvoidance_(dragon, actorPosition(dragon), move_dir);

        const f32 avoid_blend = static_cast<f32>(mAvoidBlend);
        if (avoid_blend > 0.0f) {
            const sead::Vector3f scaled_avoid =
                scaleVec3(scaleVec3(mAvoidDir, avoid_blend), clamped_scale);
            move_dir = addVec3(move_dir, scaled_avoid);
            normalizeVec3(move_dir);
        }

        const f32 cur_avoid_blend = static_cast<f32>(mAvoidBlend);
        const f32 delta = std::fma(0.75f, avoid_factor, -cur_avoid_blend);
        const f64 step_d = static_cast<f64>(delta) * 0.01;
        mAvoidBlend = static_cast<f32>(
            std::fma(step_d, static_cast<f64>(clamped_scale), static_cast<f64>(cur_avoid_blend)));

        const sead::Vector3f cur_pos = actorPosition(dragon);
        const f32 speed = botw::abi::call<f32>(0x025775f8u, this);
        const sead::Vector3f step = scaleVec3(move_dir, speed);
        const f32 vfr_scale_pos = getDragonReturnVfrScale();
        const sead::Vector3f next_pos = addVec3(cur_pos, scaleVec3(step, vfr_scale_pos));

        auto* target_child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
        propagateVec3Param_(target_child, next_pos, rodataStr<0x100e3cdcu>("TargetPos"));

        auto* front_child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25);
        sead::Vector3f neg_move_dir;
        neg_move_dir.x = -move_dir.x;
        neg_move_dir.y = -move_dir.y;
        neg_move_dir.z = -move_dir.z;
        propagateVec3Param_(front_child, neg_move_dir, rodataStr<0x100e3ce8u>("FrontDir"));
    }

    tryChangeToHighAltitude_(dragon, *front_dir, actorPosition(dragon));
    updateCloudEffect_(dragon, actorPosition(dragon));

    const f32 finish_y = static_cast<f32>(*rawPtr(mFinishHeight_s));
    const sead::Vector3f final_pos = actorPosition(dragon);
    if (final_pos.y > finish_y + 350.0f) {
        fieldAt<u8>(this, 0x0bu) = static_cast<u8>(fieldAt<u8>(this, 0x0bu) | 0x04u);
        aiSetFinished(this);
    }

    if (started_return) {
        const f32 next_blend = static_cast<f32>(mSpeedBlend) + 0.01f;
        mSpeedBlend = selectGe(1.0f - next_blend, next_blend, 1.0f);
    }
}

BOTW_EXPORT(0x02578f74, &DragonReturn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025772c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02577314, &DragonReturn::init_);
BOTW_EXPORT(0x025788a8, &DragonReturn::loadParams_);
BOTW_EXPORT(0x025776d0, &DragonReturn::calc_);

} // namespace uking::ai
