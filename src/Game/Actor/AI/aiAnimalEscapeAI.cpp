// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiAnimalEscapeAI.h"

#include <cmath>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

[[maybe_unused]] f32 readOrInitNavNan() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x10485d38u);
    auto* slot = botw::guest_to_host<be<u32>>(0x10486b1cu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *slot = 0x7fc00000u;
    }
    return *botw::guest_to_host<be<f32>>(0x10486b1cu);
#else
    return std::numeric_limits<f32>::quiet_NaN();
#endif
}

} // namespace

void AnimalEscapeAI::loadParams_() {
    botw::abi::call<void>(0x024da454u, this); // uking::ai::AnimalRndMove::loadParams_
    getStaticParam(&mNumTimesAllowStuck_s, "NumTimesAllowStuck");
    getStaticParam(&mContinueDistance_s, "ContinueDistance");
    getStaticParam(&mShouldEscapeDistance_s, "ShouldEscapeDistance");
    getStaticParam(&mShouldEscapeDistanceRand_s, "ShouldEscapeDistanceRand");
    getStaticParam(&mPenaltyScale_s, "PenaltyScale");
    getStaticParam(&mNavMeshRadiusScale_s, "NavMeshRadiusScale");
    getStaticParam(&mFramesStuckOnTerrainAction_s, "FramesStuckOnTerrainAction");
    getStaticParam(&mIsSendGoalPos_s, "IsSendGoalPos");
    getStaticParam(&mIsUseBeforeAction_s, "IsUseBeforeAction");
    getStaticParam(&mIsDynamicallyOffsetNavChar_s, "IsDynamicallyOffsetNavChar");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool AnimalEscapeAI::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024da3ecu, this, heap);
}

void AnimalEscapeAI::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024da3f4u, this, params);
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (nav == nullptr) {
        aiSetFailed(this);
        return;
    }

    mTimerC8 = -1.0f;
    mTimerC4 = 120.0f;
    mTimerC0 = 120.0f;
    mSavedNavOffset.x = 0.0f;
    mSavedNavOffset.y = 0.0f;
    mSavedNavOffset.z = 0.0f;
    mTimerB8 = 150.0f;
    mTimerB4 = 150.0f;
    mStuckCount = 0;

    const f32 dist_rand = *rawPtr(mShouldEscapeDistanceRand_s);
    const f32 rnd = randomF32(globalRandom());
    const f32 base_dist = *rawPtr(mShouldEscapeDistance_s);
    mEscapeDistance = std::fmaf(rnd, dist_rand, base_dist);

    void* actor = rawPtr(mActor);
    mStartPos.x = fieldAt<be<f32>>(actor, 0x204u);
    mStartPos.y = fieldAt<be<f32>>(actor, 0x214u);
    mStartPos.z = fieldAt<be<f32>>(actor, 0x224u);
    mFlagD4 = 1u;

    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(0x030bb668u, lock);
    mSavedNavOffset.x = fieldAt<be<f32>>(nav, 0x238u);
    mSavedNavOffset.y = fieldAt<be<f32>>(nav, 0x23cu);
    mSavedNavOffset.z = fieldAt<be<f32>>(nav, 0x240u);
    botw::abi::call<void>(0x030bb69cu, lock);

    const f32 penalty = *rawPtr(mPenaltyScale_s);
    if (std::isfinite(penalty)) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x264u) = penalty;
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x20u;
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::abi::call<void>(0x024d1ad0u, this);
    mSavedNavRadius = fieldAt<be<f32>>(nav, 0x260u);

    const f32 radius_scale = *rawPtr(mNavMeshRadiusScale_s);
    if (std::isfinite(radius_scale) &&
        static_cast<f32>(fieldAt<be<f32>>(nav, 0x260u)) != radius_scale) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x260u) = radius_scale;
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x10u;
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::abi::call<void>(0x030bb668u, lock);
    {
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = (static_cast<u32>(flags) | 0x00010000u) & 0xffdfefffu;
    }
    fieldAt<u8>(nav, 0x248u) = 0u;
    const f32 nan1 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x15cu) = nan1;
    fieldAt<be<f32>>(nav, 0x160u) = nan1;
    fieldAt<be<f32>>(nav, 0x164u) = nan1;
    const f32 nan2 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x1f0u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x168u) = nan2;
    fieldAt<be<f32>>(nav, 0x1f4u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x16cu) = nan2;
    fieldAt<be<f32>>(nav, 0x1f8u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x170u) = nan2;
    fieldAt<u8>(nav, 0x197u) = 0u;
    fieldAt<be<f32>>(nav, 0x280u) = 0.0f;
    botw::abi::call<void>(0x030bb69cu, lock);

    botw::abi::call<void>(0x03467784u, nav, 0.0f);

    if (static_cast<bool>(*rawPtr(mIsUseBeforeAction_s)))
        virtualCall<void>(this, 0x0cu, 35u);
    else
        botw::abi::call<void>(0x024d1cacu, this);

    if (botw::abi::call<u32>(0x024db228u, this, &mStartPos) != 0u)
        botw::abi::call<void>(0x024d1fd8u, this);
    else
        virtualCall<void>(this, 0x0cu, 33u, 0u);
}

void AnimalEscapeAI::calc_() {
    if (!static_cast<bool>(*rawPtr(mIsUseTerritory_a)))
        fieldAt<u8>(this, 0x58u) = 0u;

    botw::abi::call<void>(0x024da44cu, this);
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (nav == nullptr)
        return;

    bool hold_stuck_timer = false;
    botw::GuestLocal<sead::SafeString> last_resort_key(rodataStr<0x100c9d40u>("最後の手段"));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, last_resort_key.ptr()) != 1u) {
        botw::GuestLocal<sead::Vector3f> pos(actorPosition(rawPtr(mActor)));
        if (botw::abi::call<u32>(0x024db228u, this, pos.ptr()) == 0u) {
            mTimerC0 = 120.0f;
            mTimerC4 = 120.0f;
            mTimerC8 = -1.0f;
        } else {
            botw::abi::call<void>(0x037924b4u, &mTimerC0);
            if (!(static_cast<f32>(mTimerC0) > animal::kTimerEpsilon)) {
                mTimerC0 = 1.0f;
                mTimerC4 = 1.0f;
                mTimerC8 = 0.0f;
                botw::abi::call<void>(0x024d2474u, this);
            }
        }
    }
    if (!aiIsCurrentChildRaw(this, rodataStr<0x100c9d5cu>("地形嵌り"))) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x100c9d40u>("最後の手段")))
            hold_stuck_timer = true;
    }

    if (hold_stuck_timer) {
        botw::abi::call<void>(0x037924b4u, &mTimerB4);
        if (!(static_cast<f32>(mTimerB4) > animal::kTimerEpsilon)) {
            mTimerB4 = 150.0f;
            mTimerB8 = 150.0f;
            s32 next_stuck = static_cast<s32>(mStuckCount) - 1;
            if (next_stuck < 0)
                next_stuck = 0;
            mStuckCount = next_stuck;
        }
    }

    const u32 has_path = vcallSelf<u32, 0x11cu>(this);
    const u32 in_territory =
        has_path != 0u
            ? botw::abi::call<u32>(0x024db228u, this, reinterpret_cast<u8*>(nav) + 0x15cu)
            : 0u;
    bool keep_flag = true;
    if (has_path != 0u && in_territory == 0u) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x100c9d38u>("逃走")) ||
            botw::abi::call<u32>(0x024daf98u, this) == 0u) {
            keep_flag = false;
        }
    }

    if (!keep_flag) {
        fieldAt<be<s32>>(this, 0x54u) = 0;
        botw::abi::call<void>(0x024d1ad0u, this);
    } else if ((static_cast<u32>(fieldAt<be<u32>>(nav, 0x1d4u)) & 0x00041000u) == 0u) {
        if (in_territory != 0u && (static_cast<s32>(fieldAt<be<s32>>(this, 0x54u)) % 2) == 1)
            botw::abi::call<void>(0x024d1fd8u, this);
        else
            vcallSelf<void, 0x114u>(this, 0u);
        botw::abi::call<void>(0x024d1ad0u, this);
    } else {
        botw::abi::call<void>(0x024d1ad0u, this);
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100c9d38u>("逃走"))) {
        const void* actor = rawPtr(mActor);
        const f32 ax = static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u));
        const f32 az = static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u));
        const sead::Vector3f* target = rawPtr(mTargetPos_d);
        const f32 target_dist = animal::horizontalDistance(target->x, target->z, ax, az);
        const f32 start_dist = animal::horizontalDistance(mStartPos.x, mStartPos.z, ax, az);

        if (!(target_dist < static_cast<f32>(*rawPtr(mContinueDistance_s))) &&
            start_dist >= static_cast<f32>(mEscapeDistance)) {
            aiSetFinished(this);
            return;
        }

        bool trigger_stuck = false;
        if (!aiIsCurrentChildRaw(this, rodataStr<0x100c9d5cu>("地形嵌り"))) {
            const auto* active_ptr = rawPtr(fieldAt<gptr<const u8>>(this, 0x50u));
            if (active_ptr != nullptr && *active_ptr != 0u) {
                const auto* timer_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(this, 0x4cu));
                const f32 stuck_time = timer_ptr != nullptr ? static_cast<f32>(*timer_ptr) : -1.0f;
                if (stuck_time > static_cast<f32>(*rawPtr(mFramesStuckOnTerrainAction_s)))
                    trigger_stuck = true;
            }
        }
        if (trigger_stuck) {
            mTimerB4 = 150.0f;
            mTimerB8 = 150.0f;
            botw::abi::call<void>(0x024d2484u, this);
            return;
        }
    }

    ksys::act::ai::ActionBase* child = nullptr;
    if (static_cast<bool>(*rawPtr(mIsSendGoalPos_s)) && has_path != 0u) {
        void* lock = reinterpret_cast<u8*>(nav) + 0x198u;
        botw::GuestLocal<sead::Vector3f> goal_pos;
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<u32>>(goal_pos.ptr(), 0x0u) = fieldAt<be<u32>>(nav, 0x15cu);
        fieldAt<be<u32>>(goal_pos.ptr(), 0x4u) = fieldAt<be<u32>>(nav, 0x160u);
        fieldAt<be<u32>>(goal_pos.ptr(), 0x8u) = fieldAt<be<u32>>(nav, 0x164u);
        botw::abi::call<void>(0x030bb69cu, lock);

        child = vcallGetCurrentChild();
        animal::propagateVec3Param<0x100c9d50u, 0x024d4358u, 0x024d46a8u>(child, goal_pos.ptr());
    }

    child = vcallGetCurrentChild();
    if (child == nullptr) {
        aiSetFailed(this);
        return;
    }

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        (void)aiIsChildChangeable(child);
        return;
    }

    if (vcallSelf<u32, 0x12cu>(this) != 0u) {
        if (botw::abi::call<u32>(0x024d2bacu, this) == 0u)
            botw::abi::call<void>(0x024d1cacu, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100c9d38u>("逃走"))) {
        if (static_cast<s32>(fieldAt<be<s32>>(this, 0x54u)) >= 5) {
            botw::abi::call<void>(0x024d2484u, this);
            return;
        }
        if (has_path == 0u && (static_cast<u32>(fieldAt<be<u32>>(nav, 0x1d4u)) & 0x00041000u) == 0u)
            vcallSelf<void, 0x114u>(this, 0u);
        botw::abi::call<void>(0x024d1cacu, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100c9d5cu>("地形嵌り"))) {
        *rawPtr(fieldAt<gptr<u8>>(this, 0x50u)) = 0u;
        *rawPtr(fieldAt<gptr<be<f32>>>(this, 0x4cu)) = 0.0f;
        if (aiIsChildFinished(child))
            fieldAt<be<s32>>(this, 0x54u) = 0;
        const s32 allow_stuck = static_cast<s32>(*rawPtr(mNumTimesAllowStuck_s));
        if (allow_stuck < 0) {
            botw::abi::call<void>(0x024d1cacu, this);
            return;
        }
        const s32 next_stuck = static_cast<s32>(mStuckCount) + 1;
        mStuckCount = next_stuck;
        if (next_stuck < allow_stuck) {
            botw::abi::call<void>(0x024d1cacu, this);
            return;
        }
        botw::abi::call<void>(0x024d2474u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100c9d40u>("最後の手段"))) {
        if (aiIsChildFinished(child))
            aiSetFinished(this);
        else
            aiSetFailed(this);
    }
}

void AnimalEscapeAI::leave_() {
    botw::abi::call<void>(0x024da450u, this);
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (nav == nullptr)
        return;

    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(0x030bb668u, lock);
    fieldAt<be<f32>>(nav, 0x264u) = 1.0f;
    {
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x20u;
    }
    botw::abi::call<void>(0x030bb69cu, lock);

    const f32 ox = mSavedNavOffset.x;
    const f32 oy = mSavedNavOffset.y;
    const f32 oz = mSavedNavOffset.z;
    if (ox == ox && oy == oy && oz == oz) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x238u) = mSavedNavOffset.x;
        fieldAt<be<f32>>(nav, 0x23cu) = mSavedNavOffset.y;
        fieldAt<be<f32>>(nav, 0x240u) = mSavedNavOffset.z;
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    const f32 saved_radius = mSavedNavRadius;
    if (std::isfinite(saved_radius) &&
        static_cast<f32>(fieldAt<be<f32>>(nav, 0x260u)) != saved_radius) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x260u) = saved_radius;
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x10u;
        botw::abi::call<void>(0x030bb69cu, lock);
    }
}

bool AnimalEscapeAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2a8u, 0x1048b2a4u, 0x100c9c98u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2a0u, 0x1048b29cu, 0x100c9c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c9c78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c9c68u>>(type);
}

BOTW_EXPORT(0x024d3aac, &AnimalEscapeAI::loadParams_);

BOTW_EXPORT(0x024d1a78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024da398u>);
BOTW_EXPORT(0x024d1acc, &AnimalEscapeAI::init_);
BOTW_EXPORT(0x024d2088, &AnimalEscapeAI::enter_);
BOTW_EXPORT(0x024d3050, &AnimalEscapeAI::calc_);
BOTW_EXPORT(0x024d395c, &AnimalEscapeAI::leave_);
BOTW_EXPORT(0x024d47f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024d483c, &AnimalEscapeAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
