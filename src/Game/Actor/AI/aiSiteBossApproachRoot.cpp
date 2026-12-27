// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossApproachRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct ApproachGhsPmf {
    be<s16> delta{};
    be<s16> vindex{-1};
    be<u32> fn{};
};
BOTW_CHECK_SIZE(ApproachGhsPmf, 0x08);

constexpr u32 kApproachSetVec3Fn = 0x028a926cu;
constexpr u32 kApproachSetVec3Impl = 0x028a974cu;
constexpr f32 kTimerEps = 1.1920928955078125e-7f;
constexpr f32 kMinDistRatio = 0.8f;
constexpr f32 kCenterWeightNear = 0.05f;
constexpr f32 kSideWeightFar = 0.15f;
constexpr f32 kSelectedDirBoost = 4.0f;
constexpr f32 kGroundOffsetY = 1.2f;
constexpr f32 kRayCooldownDuration = 30.0f;

const char* strMove() { return rodataStr<0x101544b4u>("\347\247\273\345\213\225"); }
const char* strRangeAttackMove() {
    return rodataStr<0x101544c8u>(
        "\351\201\240\350\267\235\351\233\242\346\224\273\346\222\203\347\247\273\345\213\225");
}

void propagateApproachVec3(void* root, const sead::Vector3f* value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ApproachGhsPmf> pmf;
    pmf->delta = 0;
    pmf->vindex = -1;
    pmf->fn = kApproachSetVec3Fn;

    void* node = root;
    do {
        const u8 flags = fieldAt<u8>(node, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                void* child = virtualCall<void*>(node, 0x0cu, 29u, i);
                botw::abi::call<void>(kApproachSetVec3Impl, child, value, key.ptr(), pmf.ptr());
            }
            return;
        }
        botw::abi::call<void>(kApproachSetVec3Fn, static_cast<u8*>(node) + 0x04u, value, key.ptr());
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<void*>(node, 0x0cu, 25u);
    } while (node != nullptr);
}

} // namespace

bool SiteBossApproachRoot::collectRayResults_() {
    bool any_ray = false;
    for (u32 i = 0; i < 5u; ++i) {
        if (rawPtr(mRays[i]) != nullptr)
            any_ray = true;
    }
    if (!any_ray)
        return false;

    mRayActive = 1u;
    for (u32 i = 0; i < 5u; ++i) {
        void* ray = rawPtr(mRays[i]);
        if (ray == nullptr)
            continue;
        if (static_cast<s32>(fieldAt<be<s32>>(ray, 0x50u)) != 1)
            continue;
        const u32 row = static_cast<u32>(static_cast<s32>(mRayRow));
        const u32 slot = row * 5u + i;
        const u32 clamped_slot = slot < 15u ? slot : 0u;
        const u32 clamped_row = row < 5u ? row : 0u;
        if (fieldAt<u8>(ray, 0x20u) != 0u)
            botw::abi::call<void>(0x034c9f68u, ray, &mRayHits[clamped_slot]);
        mRayDists[clamped_slot] =
            botw::abi::call<f32>(0x03c6fd44u, &mRayHits[clamped_slot], &mRayStarts[clamped_row]);
        botw::abi::call<void>(0x034cc350u, ray);
        mRays[i] = nullptr;
    }
    return true;
}

void SiteBossApproachRoot::chooseMoveDestination_(const sead::Vector3f& actor_pos) {
    mRayActive = 0u;
    botw::GuestLocal<sead::Vector3f> dst(botw::global_at<sead::Vector3f, 0x10549dd0u>());
    const f32 min_dist = static_cast<f32>(*mCheckWallDist_s) * kMinDistRatio;
    const u32 row = static_cast<u32>(static_cast<s32>(mRayRow));

    f32 weights[5]{};
    s32 first_open = -1;
    for (u32 i = 0; i < 5u; ++i) {
        const u32 slot = row * 5u + i;
        const f32 dist = static_cast<f32>(mRayDists[slot < 15u ? slot : 0u]);
        if (dist < min_dist) {
            weights[i] = 0.0f;
            continue;
        }
        if (first_open == -1)
            first_open = static_cast<s32>(i);
        weights[i] = dist;

        if (i == 0u) {
            if (!botw::abi::call<bool>(0x02488020u) || static_cast<u8>(*mIsMoveSide_d) != 0u)
                weights[i] *= 0.5f;
        } else if (i > 2u) {
            weights[i] *= botw::abi::call<bool>(0x02488020u) ? kCenterWeightNear : 0.5f;
        } else {
            if (botw::abi::call<bool>(0x02488020u) && static_cast<u8>(*mIsMoveSide_d) == 0u) {
                weights[i] *= kSideWeightFar;
                if (static_cast<s32>(mSelectedDir) == static_cast<s32>(i))
                    weights[i] *= kSelectedDirBoost;
            } else if (static_cast<s32>(mSelectedDir) != static_cast<s32>(i)) {
                weights[i] *= 0.5f;
            }
        }
    }

    if (first_open != -1) {
        const f32 pick = randomF32(globalRandom()) * min_dist;
        f32 sum = 0.0f;
        bool picked = false;
        for (s32 i = 4; i >= 0; --i) {
            sum += weights[i];
            if (sum > pick) {
                const u32 slot = row * 5u + static_cast<u32>(i);
                const auto& hit = mRayHits[slot < 15u ? slot : 0u];
                dst->x = hit.x;
                dst->y = hit.y;
                dst->z = hit.z;
                mSelectedDir = i;
                picked = true;
                break;
            }
        }
        if (!picked) {
            const u32 slot = row * 5u + static_cast<u32>(first_open);
            const auto& hit = mRayHits[slot < 15u ? slot : 0u];
            dst->x = hit.x;
            dst->y = hit.y;
            dst->z = hit.z;
            mSelectedDir = first_open;
        }
    } else {
        const u32 prev_row = (row == 0u ? 5u : row) - 1u;
        const auto& prev_start = mRayStarts[prev_row < 5u ? prev_row : 0u];
        dst->x = prev_start.x;
        dst->y = prev_start.y;
        dst->z = prev_start.z;
    }

    if (!botw::abi::call<bool>(0x02488020u)) {
        const f32 dx = static_cast<f32>(dst->x) - static_cast<f32>(actor_pos.x);
        const f32 dz = static_cast<f32>(dst->z) - static_cast<f32>(actor_pos.z);
        const f32 end_dist = static_cast<f32>(*mEndDist_s);
        if (std::fma(dx, dx, dz * dz) <= end_dist * end_dist) {
            dst->x = actor_pos.x;
            dst->y = actor_pos.y;
            dst->z = actor_pos.z;
        }
    }

    dst->y = static_cast<f32>(dst->y) - kGroundOffsetY;
    const f32 target_y = static_cast<f32>(mTargetPos_d->y);
    if (std::fabs(target_y - static_cast<f32>(dst->y)) > 1.0f)
        botw::abi::call<void>(0x02034490u, &dst->y, target_y, kCenterWeightNear);

    void* child = virtualCall<void*>(this, 0x0cu, 25u);
    propagateApproachVec3(child, dst.ptr(), rodataStr<0x101544e0u>("MoveDstPos"));
    mLastMoveDst.x = dst->x;
    mLastMoveDst.y = dst->y;
    mLastMoveDst.z = dst->z;
}

void SiteBossApproachRoot::spawnNextRays_(const sead::Vector3f& actor_pos) {
    botw::abi::call<void>(0x037924b4u, &mRayCooldown);
    if (static_cast<f32>(mRayCooldown) > kTimerEps)
        return;

    bool all_ok = true;
    for (u32 i = 0; i < 5u; ++i) {
        botw::GuestLocal<be<u32>> mask(15u);
        void* ctx = botw::abi::call<void*>(0x02b6768cu, rawPtr(mActor), 0u);
        void* ray = botw::abi::call<void*>(0x034cc2f8u, ctx, mask.ptr());
        mRays[i] = ray;
        if (ray == nullptr)
            all_ok = false;
    }
    if (!all_ok)
        return;

    const u32 next_row = static_cast<u32>(static_cast<s32>(mRayRow) + 1);
    mRayRow = next_row < 3u ? static_cast<s32>(next_row) : 0;

    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = static_cast<f32>(mTargetPos_d->x) - static_cast<f32>(actor_pos.x);
    dir->y = static_cast<f32>(mTargetPos_d->y) - static_cast<f32>(actor_pos.y);
    dir->z = static_cast<f32>(mTargetPos_d->z) - static_cast<f32>(actor_pos.z);
    const f32 sq_len = std::fma(static_cast<f32>(dir->z), static_cast<f32>(dir->z),
                                std::fma(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                         static_cast<f32>(dir->y) * static_cast<f32>(dir->y)));
    if (sq_len > 0.0f) {
        const f32 inv_len = invSqrt(sq_len);
        dir->x = static_cast<f32>(dir->x) * inv_len;
        dir->y = static_cast<f32>(dir->y) * inv_len;
        dir->z = static_cast<f32>(dir->z) * inv_len;
    }
    botw::abi::call<void>(0x028a7a84u, this, dir.ptr());
    mRayCooldown = kRayCooldownDuration;
    mRayCooldownMax = kRayCooldownDuration;
    mRayCooldownRate = -1.0f;
}

bool SiteBossApproachRoot::checkFinishOrFail_(const sead::Vector3f& actor_pos) {
    botw::GuestLocal<sead::Vector3f> pos(actor_pos);
    const s32 status = botw::abi::call<s32>(0x028a7814u, this, rawPtr(mTargetPos_d), pos.ptr());
    if (status < 0) {
        aiSetFinished(this);
        return true;
    }
    if (status > 0) {
        if (status == 1) {
            aiSetFailed(this);
            return true;
        }
        if (aiIsCurrentChildRaw(this, strMove()) && static_cast<u8>(*mDoAttack_s) != 0u)
            botw::abi::call<void>(0x028a79b0u, this);
    }
    botw::abi::call<void>(0x037924b4u, &mApproachTimer);
    if (!(static_cast<f32>(mApproachTimer) > kTimerEps)) {
        aiSetFailed(this);
        return true;
    }
    return false;
}

void SiteBossApproachRoot::calc_() {
    const sead::Vector3f actor_pos = actorPosition(rawPtr(mActor));
    void* child = virtualCall<void*>(this, 0x0cu, 25u);
    propagateApproachVec3(child, rawPtr(mTargetPos_d), rodataStr<0x101544bcu>("TargetPos"));

    if (aiIsCurrentChildRaw(this, strMove()) && static_cast<u8>(*mDoAttack_s) != 0u) {
        if (virtualCall<bool>(this, 0x0cu, 33u))
            botw::abi::call<void>(0x028a79b0u, this);
    } else if (aiIsCurrentChildRaw(this, strRangeAttackMove())) {
        auto* cur =
            static_cast<const ksys::act::ai::ActionBase*>(virtualCall<void*>(this, 0x0cu, 25u));
        if (aiIsChildFailed(cur)) {
            aiSetFailed(this);
            return;
        }
    }

    if (collectRayResults_()) {
        checkFinishOrFail_(actor_pos);
        return;
    }

    if (static_cast<u8>(mRayActive) != 0u)
        chooseMoveDestination_(actor_pos);

    spawnNextRays_(actor_pos);
    checkFinishOrFail_(actor_pos);
}

void SiteBossApproachRoot::loadParams_() {
    getStaticParam(&mCheckWallDist_s, "CheckWallDist");
    getStaticParam(&mApproachTime_s, "ApproachTime");
    getStaticParam(&mEndDist_s, "EndDist");
    getStaticParam(&mEndFarDist_s, "EndFarDist");
    getStaticParam(&mAttackStartDist_s, "AttackStartDist");
    getStaticParam(&mDoAttack_s, "DoAttack");
    getDynamicParam(&mIsMoveSide_d, "IsMoveSide");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossApproachRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da9cu, 0x1048da98u, 0x101543a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10154394u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10154384u>>(type);
}

bool SiteBossApproachRoot::isChangeable() const { return true; }

BOTW_EXPORT(0x028a7d2c, &SiteBossApproachRoot::calc_);
BOTW_EXPORT(0x028a8b64, &SiteBossApproachRoot::loadParams_);

BOTW_EXPORT(0x028a9898, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a98e0, &SiteBossApproachRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028a999c, &SiteBossApproachRoot::isChangeable);

} // namespace uking::ai
