// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordFireBallRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101565a4u>;
using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x101565e4u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(ActorLinkData, 0x0c);

struct BossFireBallView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
    BOTW_PAD(0xbf4, 0x310);
    be<u32> subF04;
};
BOTW_CHECK_OFFSET(BossFireBallView, subBf0, 0xbf0);
BOTW_CHECK_OFFSET(BossFireBallView, subF04, 0xf04);

struct FireBallMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(FireBallMatrix34, 0x30);

struct FireBallGhsPmf {
    be<s16> delta{};
    be<s16> vindex{-1};
    be<u32> fn{};
};
BOTW_CHECK_SIZE(FireBallGhsPmf, 0x08);

constexpr u32 kFireBallSetVec3Fn = 0x028ba5a8u;
constexpr u32 kFireBallSetVec3Impl = 0x028bac38u;
constexpr f32 kFireBallEps = 1.1920928955078125e-7f;
constexpr f32 kTurnRate = 0.16f;
constexpr f32 kTwoPi = 6.2831854820251465f;
constexpr f32 kKeepDistHigh = 1.1f;
constexpr f32 kKeepDistLow = 0.9f;
constexpr f32 kRiseSpeedRatio = 0.33f;
constexpr f32 kHoverDistScale = 4.0f;
constexpr f32 kHoverApproachRate = 0.1f;
constexpr f32 kHoverBlendRate = 0.01f;
constexpr f32 kHoverBlendTarget = 0.3f;

f32 getFireBallTimeScale() {
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* scale_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(world_mgr, 0xc0u + idx * 4u));
    return static_cast<f32>(*scale_ptr);
}

void propagateFireBallVec3(void* root, const sead::Vector3f* value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<FireBallGhsPmf> pmf;
    pmf->delta = 0;
    pmf->vindex = -1;
    pmf->fn = kFireBallSetVec3Fn;

    void* node = root;
    do {
        const u8 flags = fieldAt<u8>(node, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                void* child = virtualCall<void*>(node, 0x0cu, 29u, i);
                botw::abi::call<void>(kFireBallSetVec3Impl, child, value, key.ptr(), pmf.ptr());
            }
            return;
        }
        botw::abi::call<void>(kFireBallSetVec3Fn, static_cast<u8*>(node) + 0x04u, value, key.ptr());
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<void*>(node, 0x0cu, 25u);
    } while (node != nullptr);
}

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

bool SiteBossLswordFireBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db14u, 0x1048db10u, 0x10156594u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156574u>>(type);
}

void SiteBossLswordFireBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    aiChangeChildRaw(this, rodataStr<0x10156600u>("\346\272\226\345\202\231"));
    mSavedTargetPos.x = quietCopyF32(mTargetPos_d->x);
    mSavedTargetPos.y = quietCopyF32(mTargetPos_d->y);
    mSavedTargetPos.z = quietCopyF32(mTargetPos_d->z);
    mFlag50 = 0u;

    const s32 prev = static_cast<s32>(mMovePattern);
    const s32 roll = static_cast<s32>(randomU32(globalRandom(), 100u));
    s32 w1 = 43;
    s32 w2 = 13;
    if (prev == 0) {
        w1 = 43;
        w2 = 43;
    } else if (prev == 1) {
        w1 = 13;
        w2 = 43;
    }
    s32 next = 0;
    if (roll < w1) {
        next = 1;
    } else if (roll < w1 + w2) {
        next = 2;
    }
    mMovePattern = next;
    mTimer58 = 0.0f;
    mTimer5C = 0.0f;
}

void SiteBossLswordFireBallRoot::updateCreateBullet_(void* actor_phys,
                                                     const sead::Vector3f& actor_pos,
                                                     const sead::Vector3f& smoothed_target,
                                                     const sead::Vector3f& dir) {
    sead::Vector3f move_dir = dir;
    const f32 sq_len =
        std::fma(static_cast<f32>(move_dir.z), static_cast<f32>(move_dir.z),
                 std::fma(static_cast<f32>(move_dir.x), static_cast<f32>(move_dir.x),
                          static_cast<f32>(move_dir.y) * static_cast<f32>(move_dir.y)));
    f32 dist = sq_len;
    if (sq_len > 0.0f) {
        const f32 inv_len = invSqrt(sq_len);
        move_dir.x = static_cast<f32>(move_dir.x) * inv_len;
        move_dir.y = static_cast<f32>(move_dir.y) * inv_len;
        move_dir.z = static_cast<f32>(move_dir.z) * inv_len;
        dist = sq_len * inv_len;
    }

    const f32 keep_dist = static_cast<f32>(*mKeepDistance_s);
    sead::Vector3f move_vel{};
    if (dist > keep_dist * kKeepDistHigh) {
        const f32 move_speed = static_cast<f32>(*mMoveSpeed_s);
        const f32 speed = (move_speed - dist >= 0.0f) ? dist : move_speed;
        const f32 step = speed * getFireBallTimeScale();
        move_vel.x = static_cast<f32>(move_dir.x) * step;
        move_vel.y = static_cast<f32>(move_dir.y) * step;
        move_vel.z = static_cast<f32>(move_dir.z) * step;
    } else if (dist < keep_dist * kKeepDistLow) {
        const f32 move_speed = static_cast<f32>(*mMoveSpeed_s);
        const f32 speed = (move_speed - dist >= 0.0f) ? dist : move_speed;
        const f32 step = -(speed * getFireBallTimeScale());
        move_vel.x = static_cast<f32>(move_dir.x) * step;
        move_vel.y = static_cast<f32>(move_dir.y) * step;
        move_vel.z = static_cast<f32>(move_dir.z) * step;
    } else {
        botw::GuestLocal<sead::Vector3f> cur_vel;
        botw::abi::call<void>(0x0344a890u, actor_phys, cur_vel.ptr());
        const f32 time_scale = getFireBallTimeScale();
        const f32 step = static_cast<f32>(*mMoveSpeed_s) * time_scale;
        move_vel.x = static_cast<f32>(cur_vel->x) * step;
        move_vel.y = static_cast<f32>(cur_vel->y) * step;
        move_vel.z = static_cast<f32>(cur_vel->z) * step;
    }

    sead::Vector3f next_pos;
    next_pos.x = static_cast<f32>(actor_pos.x) + static_cast<f32>(move_vel.x);
    next_pos.y = static_cast<f32>(actor_pos.y) + static_cast<f32>(move_vel.y);
    next_pos.z = static_cast<f32>(actor_pos.z) + static_cast<f32>(move_vel.z);

    if (static_cast<f32>(next_pos.y) - static_cast<f32>(smoothed_target.y) <
        static_cast<f32>(*mYOffset_s)) {
        next_pos.y = std::fma(static_cast<f32>(*mMoveSpeed_s), kRiseSpeedRatio,
                              static_cast<f32>(next_pos.y));
    }

    const s32 pattern = static_cast<s32>(mMovePattern);
    if (pattern > 0) {
        const f32 speed_val = static_cast<f32>(*mMoveSpeed_s);
        const f32 hover_target = speed_val * kHoverDistScale;
        const f32 hover_step = (speed_val * kHoverApproachRate) * getFireBallTimeScale();
        botw::abi::call<void>(0x02034490u, &mTimer58, hover_target, hover_step);

        botw::GuestLocal<sead::Vector3f> hover_off;
        botw::GuestLocal<u8> hover_flag(0u);
        botw::GuestLocal<sead::Vector3f> target_copy(smoothed_target);
        if (botw::abi::call<bool>(0x02486a78u, hover_off.ptr(), hover_flag.ptr(), rawPtr(mActor),
                                  target_copy.ptr(), static_cast<f32>(mTimer58),
                                  pattern == 1 ? 1u : 0u)) {
            sead::Vector3f hover_pos;
            hover_pos.x = static_cast<f32>(next_pos.x) + static_cast<f32>(hover_off->x);
            hover_pos.y = static_cast<f32>(next_pos.y) + static_cast<f32>(hover_off->y);
            hover_pos.z = static_cast<f32>(next_pos.z) + static_cast<f32>(hover_off->z);

            botw::abi::call<void>(0x02034490u, &mTimer5C, kHoverBlendTarget,
                                  kHoverBlendRate * getFireBallTimeScale());
            const f32 alpha =
                1.0f - botw::abi::call<f32>(0x0421067cu, 1.0f - static_cast<f32>(mTimer5C),
                                            getFireBallTimeScale());
            next_pos.x = std::fma(static_cast<f32>(hover_pos.x) - static_cast<f32>(next_pos.x),
                                  alpha, static_cast<f32>(next_pos.x));
            next_pos.y = std::fma(static_cast<f32>(hover_pos.y) - static_cast<f32>(next_pos.y),
                                  alpha, static_cast<f32>(next_pos.y));
            next_pos.z = std::fma(static_cast<f32>(hover_pos.z) - static_cast<f32>(next_pos.z),
                                  alpha, static_cast<f32>(next_pos.z));
        }
    }

    botw::GuestLocal<FireBallMatrix34> mtx;
    for (int r = 0; r < 3; ++r) {
        mtx->m[r][0] = mTurnMtx[r][0];
        mtx->m[r][1] = mTurnMtx[r][1];
        mtx->m[r][2] = mTurnMtx[r][2];
    }
    mtx->m[0][3] = next_pos.x;
    mtx->m[1][3] = next_pos.y;
    mtx->m[2][3] = next_pos.z;
    botw::abi::call<void>(0x0344b07cu, actor_phys, mtx.ptr());

    auto* child =
        static_cast<const ksys::act::ai::ActionBase*>(virtualCall<void*>(this, 0x0cu, 25u));
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::Vector3f> target_copy(smoothed_target);
        botw::abi::call<void>(0x028b8fd4u, this, target_copy.ptr());
    }
}

void SiteBossLswordFireBallRoot::calc_() {
    void* actor_phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
    if (actor_phys == nullptr) {
        aiSetFailed(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> up;
    up->x = -static_cast<f32>(fieldAt<be<f32>>(actor_phys, 0x40u));
    up->y = -static_cast<f32>(fieldAt<be<f32>>(actor_phys, 0x44u));
    up->z = -static_cast<f32>(fieldAt<be<f32>>(actor_phys, 0x48u));
    const f32 sq_up = std::fma(static_cast<f32>(up->z), static_cast<f32>(up->z),
                               std::fma(static_cast<f32>(up->x), static_cast<f32>(up->x),
                                        static_cast<f32>(up->y) * static_cast<f32>(up->y)));
    f32 up_len = sq_up;
    if (sq_up > 0.0f) {
        const f32 inv_len = invSqrt(sq_up);
        up->x = static_cast<f32>(up->x) * inv_len;
        up->y = static_cast<f32>(up->y) * inv_len;
        up->z = static_cast<f32>(up->z) * inv_len;
        up_len = sq_up * inv_len;
    }
    if (up_len < kFireBallEps)
        *up = botw::global_at<sead::Vector3f, 0x10549de8u>();

    botw::abi::call<void>(0x02b7f8a0u, mTurnMtx, rawPtr(mActor));

    const sead::Vector3f cur_target = *rawPtr(mTargetPos_d);
    const f32 ratio = static_cast<f32>(*mPredictPosRate_s);
    botw::GuestLocal<sead::Vector3f> smoothed;
    smoothed->x = static_cast<f32>(cur_target.x) +
                  (static_cast<f32>(cur_target.x) - static_cast<f32>(mSavedTargetPos.x)) * ratio;
    smoothed->y = static_cast<f32>(cur_target.y) +
                  (static_cast<f32>(cur_target.y) - static_cast<f32>(mSavedTargetPos.y)) * ratio;
    smoothed->z = static_cast<f32>(cur_target.z) +
                  (static_cast<f32>(cur_target.z) - static_cast<f32>(mSavedTargetPos.z)) * ratio;
    mSavedTargetPos.x = cur_target.x;
    mSavedTargetPos.y = cur_target.y;
    mSavedTargetPos.z = cur_target.z;

    const sead::Vector3f actor_pos = actorPosition(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = static_cast<f32>(smoothed->x) - static_cast<f32>(actor_pos.x);
    dir->y = static_cast<f32>(smoothed->y) - static_cast<f32>(actor_pos.y);
    dir->z = static_cast<f32>(smoothed->z) - static_cast<f32>(actor_pos.z);
    botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), up.ptr());

    const f32 sq_dir = std::fma(static_cast<f32>(dir->z), static_cast<f32>(dir->z),
                                std::fma(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                         static_cast<f32>(dir->y) * static_cast<f32>(dir->y)));
    if (sq_dir > 0.0f) {
        const f32 inv_len = invSqrt(sq_dir);
        dir->x = static_cast<f32>(dir->x) * inv_len;
        dir->y = static_cast<f32>(dir->y) * inv_len;
        dir->z = static_cast<f32>(dir->z) * inv_len;
    }

    botw::abi::call<void>(0x02b7fe28u, mTurnMtx, dir.ptr(), up.ptr(), 1u, kTurnRate, kTwoPi, 0.0f);
    botw::abi::call<void>(0x02b81480u, mTurnMtx, actor_phys);

    botw::GuestLocal<sead::Vector3f> vel;
    botw::abi::call<void>(0x0344a890u, actor_phys, vel.ptr());
    const f32 reduce = static_cast<f32>(*mPosReduceRatio_s);
    vel->x = static_cast<f32>(vel->x) * reduce;
    vel->y = static_cast<f32>(vel->y) * reduce;
    vel->z = static_cast<f32>(vel->z) * reduce;
    botw::abi::call<void>(0x0344ae90u, actor_phys, vel.ptr());

    if (aiIsCurrentChildRaw(this, rodataStr<0x10156698u>("\346\272\226\345\202\231"))) {
        if (static_cast<u8>(*mIsThrowChildDevice_s) != 0u) {
            auto* child =
                static_cast<const ksys::act::ai::ActionBase*>(virtualCall<void*>(this, 0x0cu, 25u));
            if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
                return;
            if (static_cast<u8>(*mIsNeedCreateChildDevice_s) == 0u) {
                botw::abi::call<void>(0x028b8fd4u, this, smoothed.ptr());
                return;
            }
        }
        botw::abi::call<void>(0x028b8f14u, this, 0u);
    } else if (aiIsCurrentChildRaw(
                   this, rodataStr<0x101566a0u>("\345\274\276\347\224\237\346\210\220"))) {
        updateCreateBullet_(actor_phys, actor_pos, *smoothed, *dir);
    } else if (aiIsCurrentChildRaw(
                   this, rodataStr<0x101566acu>("\346\212\225\343\201\222\343\202\213"))) {
        auto* child = static_cast<ksys::act::ai::ActionBase*>(virtualCall<void*>(this, 0x0cu, 25u));
        propagateFireBallVec3(child, smoothed.ptr(), rodataStr<0x101566b8u>("TargetPos"));
        auto* cur =
            static_cast<const ksys::act::ai::ActionBase*>(virtualCall<void*>(this, 0x0cu, 25u));
        if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
            mFlag50 = 1u;
            aiSetFinished(this);
        }
    }
}

void SiteBossLswordFireBallRoot::leave_() {
    if (static_cast<u8>(mFlag50) != 0u && botw::abi::call<u32>(0x030ea31cu, this) == 0u)
        return;

    auto* boss =
        reinterpret_cast<BossFireBallView*>(dynamicCast<BossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss == nullptr)
        return;

    for (u32 i = 0; i < 20u; ++i)
        botw::abi::call<void>(0x02a1f424u, &boss->subF04, i);

    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    if (static_cast<u8>(mThrowActorName_d.cstr()[0]) == nul)
        return;

    void* check_link = botw::abi::call<void*>(0x031271f0u, &boss->subBf0, &mThrowActorName_d);
    if (botw::abi::call<u32>(0x0378da88u, check_link) == 0u)
        return;

    botw::GuestLocal<ActorLinkLocal> ref{};
    ref->acquired = 0u;
    ref->actor = 0u;
    ref->flag = 0u;

    auto* link = botw::abi::call<ActorLinkData*>(0x031271f0u, &boss->subBf0, &mThrowActorName_d);
    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    if (botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u)
        botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void SiteBossLswordFireBallRoot::loadParams_() {
    getStaticParam(&mPredictPosRate_s, "PredictPosRate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mYOffset_s, "YOffset");
    getStaticParam(&mIsThrowChildDevice_s, "IsThrowChildDevice");
    getStaticParam(&mIsNeedCreateChildDevice_s, "IsNeedCreateChildDevice");
    getStaticParam(&mBindPosOffset_s, "BindPosOffset");
    getDynamicParam(&mThrowActorName_d, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool SiteBossLswordFireBallRoot::isChangeable() const { return true; }

BOTW_EXPORT(0x028b8ddc, &SiteBossLswordFireBallRoot::enter_);
BOTW_EXPORT(0x028b9118, &SiteBossLswordFireBallRoot::calc_);
BOTW_EXPORT(0x028b9c5c, &SiteBossLswordFireBallRoot::leave_);
BOTW_EXPORT(0x028badcc, &SiteBossLswordFireBallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028b9e54, &SiteBossLswordFireBallRoot::loadParams_);

BOTW_EXPORT(0x028bae88, &SiteBossLswordFireBallRoot::isChangeable);

} // namespace uking::ai
