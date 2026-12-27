// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRushAttack.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

constexpr f32 kMaxFiniteFloat = 3.4028234663852886e+38f;
constexpr f32 kClampFallback = 1000000.0f;
constexpr f32 kEpsilon = 1.1920928955078125e-07f;

struct RushAttackActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mPhysics{};
};
BOTW_CHECK_OFFSET(RushAttackActorView, mPhysics, 0x3a0);

struct RushBodyListView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mBodies{};
};
BOTW_CHECK_OFFSET(RushBodyListView, mCount, 0x0c);
BOTW_CHECK_OFFSET(RushBodyListView, mBodies, 0x14);

struct RushNavLeafView {
    BOTW_PAD(0x00, 0x08);
    be<f32> mRadius{};
    BOTW_PAD(0x0c, 0x14);
    be<f32> mParam{};
};
BOTW_CHECK_OFFSET(RushNavLeafView, mRadius, 0x08);
BOTW_CHECK_OFFSET(RushNavLeafView, mParam, 0x20);

struct RushNavInnerView {
    BOTW_PAD(0x00, 0x5c);
    be<f32> mBaseRadius{};
    BOTW_PAD(0x60, 0x18);
    gptr<RushNavLeafView> mLeaf{};
};
BOTW_CHECK_OFFSET(RushNavInnerView, mBaseRadius, 0x5c);
BOTW_CHECK_OFFSET(RushNavInnerView, mLeaf, 0x78);

struct RushNavCtrlView {
    BOTW_PAD(0x00, 0x04);
    gptr<RushNavInnerView> mInner{};
    BOTW_PAD(0x08, 0x04);
    be<u32> mActive{};
    BOTW_PAD(0x10, 0x14c);
    sead::Vector3f mTargetPos{};
    BOTW_PAD(0x168, 0x30);
    u8 mMutex[0x3c]{};
    be<u32> mFlags{};
    BOTW_PAD(0x1d8, 0x98);
    be<f32> mMaxSpeed{};
    be<f32> mRadiusOverride{};
};
BOTW_CHECK_OFFSET(RushNavCtrlView, mInner, 0x04);
BOTW_CHECK_OFFSET(RushNavCtrlView, mActive, 0x0c);
BOTW_CHECK_OFFSET(RushNavCtrlView, mTargetPos, 0x15c);
BOTW_CHECK_OFFSET(RushNavCtrlView, mMutex, 0x198);
BOTW_CHECK_OFFSET(RushNavCtrlView, mFlags, 0x1d4);
BOTW_CHECK_OFFSET(RushNavCtrlView, mMaxSpeed, 0x270);
BOTW_CHECK_OFFSET(RushNavCtrlView, mRadiusOverride, 0x274);

} // namespace

void EnemyRushAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0311638cu, this);

    void* actor = detail::ptrOf(mActor);
    void* char_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    auto* nav = detail::vcallAt<RushNavCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (char_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    actor = detail::ptrOf(mActor);
    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 ay = detail::readField<f32>(actor, 0x214);
    const f32 az = detail::readField<f32>(actor, 0x224);
    detail::writeField<f32>(mSubState44, 0x18, ax);
    detail::writeField<f32>(mSubState44, 0x1c, ay);
    detail::writeField<f32>(mSubState44, 0x20, az);
    detail::writeField<f32>(mSubState44, 0x24, ax);
    detail::writeField<f32>(mSubState44, 0x28, ay);
    detail::writeField<f32>(mSubState44, 0x2c, az);

    sead::Vector3f* target = detail::ptrOf(mTargetPos_d);
    detail::writeField<f32>(mSubState44, 0x30, static_cast<f32>(target->x));
    detail::writeField<f32>(mSubState44, 0x34, static_cast<f32>(target->y));
    detail::writeField<f32>(mSubState44, 0x38, static_cast<f32>(target->z));
    detail::writeField<u8>(mSubState44, 0x3c, 1u);

    mRushTimer = 30.0f;
    mRushTimerReset = 30.0f;
    mAsBlendFrame = -1.0f;

    if (botw::abi::call<u32>(0x0218aa94u, this, 1u) == 0u) {
        detail::setFailed(this);
        return;
    }

    if (nav != nullptr) {
        auto* inner = detail::ptrOf(nav->mInner);
        auto* leaf = detail::ptrOf(inner->mLeaf);
        mSavedNavParam = static_cast<f32>(leaf->mParam);

        const f32 max_speed = static_cast<f32>(*detail::ptrOf(mSpeed_s)) * 30.0f;
        if (!(kMaxFiniteFloat < std::fabs(max_speed)) && !std::isnan(max_speed) &&
            !(max_speed < 0.0f)) {
            botw::abi::call<void>(0x030bb668u, nav->mMutex);
            nav->mMaxSpeed = max_speed;
            nav->mFlags = static_cast<u32>(nav->mFlags) | 0x400u;
            botw::abi::call<void>(0x030bb69cu, nav->mMutex);
        }

        inner = detail::ptrOf(nav->mInner);
        f32 radius = static_cast<f32>(inner->mBaseRadius) * 1.5f;
        leaf = detail::ptrOf(inner->mLeaf);
        if (!(radius < static_cast<f32>(leaf->mRadius))) {
            if (kMaxFiniteFloat < std::fabs(radius)) {
                radius = kClampFallback;
            }
            botw::abi::call<void>(0x030bb668u, nav->mMutex);
            nav->mRadiusOverride = radius;
            nav->mFlags = static_cast<u32>(nav->mFlags) | 0x800u;
            botw::abi::call<void>(0x030bb69cu, nav->mMutex);
            inner = detail::ptrOf(nav->mInner);
        }

        f32 doubled = static_cast<f32>(mSavedNavParam) + static_cast<f32>(mSavedNavParam);
        if (kMaxFiniteFloat < std::fabs(doubled)) {
            doubled = kClampFallback;
        }
        detail::ptrOf(inner->mLeaf)->mParam = doubled;
        botw::abi::call<void>(0x03467784u, nav,
                              static_cast<f32>(*detail::ptrOf(mGoalDistanceTolerance_s)));
    }

    mASKeyName_s.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, this, mASKeyName_s.cstr(), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, mSubState44);
}

void EnemyRushAttack::calc_() {
    void* char_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    auto* nav = detail::vcallAt<RushNavCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (char_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }
    if (nav == nullptr) {
        botw::abi::call<void>(0x03448b44u, char_ctrl, 0.0f);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 ay = detail::readField<f32>(actor, 0x214);
    const f32 az = detail::readField<f32>(actor, 0x224);
    sead::Vector3f* target = detail::ptrOf(mTargetPos_d);

    botw::GuestLocal<sead::Vector3f> diff;
    diff->x = static_cast<f32>(target->x) - ax;
    diff->y = static_cast<f32>(target->y) - ay;
    diff->z = static_cast<f32>(target->z) - az;

    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
    if (dist < 25.0f) {
        const f32 factor = (25.0f - dist) / 12.5f + 2.0f;
        const f32 base = static_cast<f32>(mSavedNavParam);
        const f32 max_param = base * 4.0f;
        f32 param = base * factor;
        if (param > max_param) {
            param = max_param;
        }
        if (kMaxFiniteFloat < std::fabs(param)) {
            param = kClampFallback;
        }
        detail::ptrOf(detail::ptrOf(nav->mInner)->mLeaf)->mParam = param;
    }

    if (static_cast<u32>(nav->mActive) != 0u) {
        botw::abi::call<void>(0x031164c8u, this);
        botw::abi::call<void>(0x0344b2bcu, char_ctrl, detail::fieldPtr(char_ctrl, 0x34));
    }

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        detail::setFinished(this);
        return;
    }

    const f32 nx = static_cast<f32>(nav->mTargetPos.x);
    const f32 ny = static_cast<f32>(nav->mTargetPos.y);
    const f32 nz = static_cast<f32>(nav->mTargetPos.z);
    if (std::isnan(nx) || std::isnan(ny) || std::isnan(nz))
        return;

    botw::GuestLocal<sead::Vector3f> nav_diff;
    nav_diff->x = nx - ax;
    nav_diff->y = ny - ay;
    nav_diff->z = nz - az;
    const f32 nav_dist = botw::abi::call<f32>(0x03c6fcf0u, nav_diff.ptr());
    const f32 stop_dist = static_cast<f32>(*detail::ptrOf(mGoalDistanceTolerance_s)) * 3.0f;
    if (!(nav_dist < stop_dist))
        return;

    botw::abi::call<void>(0x037924b4u, &mRushTimer);
    if (static_cast<f32>(mRushTimer) > kEpsilon)
        return;
    detail::setFailed(this);
}

void EnemyRushAttack::leave_() {
    auto* actor = reinterpret_cast<RushAttackActorView*>(detail::ptrOf(mActor));
    void* key = botw::abi::call<void*>(0x02c1960cu);
    if (auto* list =
            botw::abi::call<RushBodyListView*>(0x034bcbbcu, detail::ptrOf(actor->mPhysics), key)) {
        void* body = nullptr;
        if (static_cast<u32>(list->mCount) != 0) {
            body = detail::ptrOf(detail::ptrOf(list->mBodies)[0]);
        }
        if (body) {
            botw::GuestLocal<be<s32>> layer(53);
            botw::abi::call<void>(0x03487360u, body, layer.ptr());
        }
    }
    botw::abi::call<void>(0x0294f828u, actor, mSubState44);
    if (auto* nav = detail::vcallAt<RushNavCtrlView*>(actor, 0xe8, 0x16c)) {
        f32 val = static_cast<f32>(static_cast<f64>(static_cast<f32>(mSavedNavParam)));
        if (3.4028234663852886e+38f < std::fabs(val)) {
            val = 1000000.0f;
        }
        detail::ptrOf(detail::ptrOf(nav->mInner)->mLeaf)->mParam = val;
    }
    botw::abi::call<void>(0x03116c10u, this);
}

void EnemyRushAttack::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDisableUpdateTargetRadius_s, "DisableUpdateTargetRadius");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mMovePredictionRate_s, "MovePredictionRate");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyRushAttack::init_(sead::Heap* heap) { return true; }

bool EnemyRushAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881dcu, 0x104881d8u, 0x10039f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x10039ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10039ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10039ec4u>>(type);
}

BOTW_EXPORT(0x0218af3c, &EnemyRushAttack::enter_);
BOTW_EXPORT(0x0218b204, &EnemyRushAttack::calc_);
BOTW_EXPORT(0x0218b4a4, &EnemyRushAttack::leave_);
BOTW_EXPORT(0x0218b580, &EnemyRushAttack::loadParams_);

BOTW_EXPORT(0x0218a854, &EnemyRushAttack::init_);
BOTW_EXPORT(0x0218bb3c, &EnemyRushAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
