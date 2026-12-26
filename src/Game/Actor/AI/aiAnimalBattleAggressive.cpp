// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalBattleAggressive.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AnimalBattleAggressive::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mForceAttackTimer_s, "ForceAttackTimer");
    getStaticParam(&mCounterAttackTimer_s, "CounterAttackTimer");
    getStaticParam(&mForceAttackRange_s, "ForceAttackRange");
    getStaticParam(&mCounterAttackRange_s, "CounterAttackRange");
    getAITreeVariable(&mAnimalEnableCounterFlag_a, "AnimalEnableCounterFlag");
}

bool AnimalBattleAggressive::init_(sead::Heap* heap) { return true; }

void AnimalBattleAggressive::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596b9cu, this, params);
    botw::abi::call<void>(0x024ce5bcu, this);
    const f32 force_timer = static_cast<f32>(static_cast<s32>(*rawPtr(mForceAttackTimer_s)));
    mForceAttackTimer.cur = force_timer;
    mForceAttackTimer.prev = force_timer;
    mForceAttackTimer.step = -1.0f;
    const f32 counter_timer = static_cast<f32>(static_cast<s32>(*rawPtr(mCounterAttackTimer_s)));
    mCounterAttackTimer.cur = counter_timer;
    mCounterAttackTimer.prev = counter_timer;
    mCounterAttackTimer.step = -1.0f;
    if (botw::abi::call<bool>(0x030e9a80u, this, 0u)) {
        virtualCall<void>(this, 0x0Cu, 43);
        return;
    }
    if (virtualCall<bool>(this, 0x0Cu, 39) && virtualCall<bool>(this, 0x0Cu, 40)) {
        virtualCall<void>(this, 0x0Cu, 37);
        return;
    }
    virtualCall<void>(this, 0x0Cu, 36);
}

void AnimalBattleAggressive::calc_() {
    auto* actor = rawPtr(mActor);
    const f32 ax = fieldAt<be<f32>>(actor, 0x204u);
    const f32 ay = fieldAt<be<f32>>(actor, 0x214u);
    const f32 az = fieldAt<be<f32>>(actor, 0x224u);
    const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, actor);
    const f32 tx = static_cast<f32>(target_pos->x);
    const f32 ty = static_cast<f32>(target_pos->y);
    const f32 tz = static_cast<f32>(target_pos->z);
    const f32 dist = animal::horizontalDistance(tx, tz, ax, az);

    const char* counter_name = rodataStr<0x100c965cu>("カウンター攻撃");
    const char* attack_name = rodataStr<0x100c9674u>("戦闘準備");
    const char* wait_name = rodataStr<0x100c964cu>("ダメージ後");
    const char* battle_name = rodataStr<0x100c9684u>("戦闘攻撃");

    if (!static_cast<bool>(*rawPtr(mAnimalEnableCounterFlag_a))) {
        const f32 counter_time = static_cast<f32>(static_cast<s32>(*rawPtr(mCounterAttackTimer_s)));
        mCounterAttackTimer.cur = counter_time;
        mCounterAttackTimer.prev = counter_time;
        mCounterAttackTimer.step = -1.0f;
    } else if (!(dist > static_cast<f32>(*rawPtr(mCounterAttackRange_s))) &&
               !aiIsCurrentChildRaw(this, counter_name)) {
        botw::abi::call<void>(0x037924b4u, &mCounterAttackTimer);
        if (!(static_cast<f32>(mCounterAttackTimer.cur) > animal::kTimerEpsilon)) {
            virtualCall<void>(this, 0x0cu, 44u);
            return;
        }
    }

    if (aiIsCurrentChildRaw(this, attack_name)) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildChangeable(child) &&
            !(dist > static_cast<f32>(*rawPtr(mForceAttackRange_s)))) {
            auto* cur_actor = rawPtr(mActor);
            const f32 fx = fieldAt<be<f32>>(cur_actor, 0x200u);
            const f32 fy = fieldAt<be<f32>>(cur_actor, 0x210u);
            const f32 fz = fieldAt<be<f32>>(cur_actor, 0x220u);
            f32 dx = tx - ax;
            f32 dy = ty - ay;
            f32 dz = tz - az;
            const f32 len_sq = std::fma(dz, dz, std::fma(dx, dx, dy * dy));
            if (len_sq > 0.0f) {
                const f32 inv = action::detail::invSqrt(len_sq);
                dx *= inv;
                dy *= inv;
                dz *= inv;
            }
            const f32 dot = std::fma(fz, dz, std::fma(fx, dx, fy * dy));
            if (dot > -0.5f)
                botw::abi::call<void>(0x037924b4u, &mForceAttackTimer);

            if (!(static_cast<f32>(mForceAttackTimer.cur) > animal::kTimerEpsilon)) {
                if (cur_actor != nullptr) {
                    const s32 val = animal::truncateToS32(fieldAt<be<f32>>(cur_actor, 0x9f4u));
                    if (static_cast<f32>(val) > 1.0f)
                        botw::abi::call<void>(0x025966b8u, this, 1u);
                }
                const f32 force_time =
                    static_cast<f32>(static_cast<s32>(*rawPtr(mForceAttackTimer_s)));
                mForceAttackTimer.cur = force_time;
                mForceAttackTimer.prev = force_time;
                mForceAttackTimer.step = -1.0f;
            }
        }
    }

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
        if (aiIsCurrentChildRaw(this, wait_name) || aiIsCurrentChildRaw(this, counter_name)) {
            botw::abi::call<void>(0x02596b9cu, this);
            botw::abi::call<void>(0x024ce5bcu, this);
            botw::abi::call<void>(0x030e9a40u, this, 0u);
            virtualCall<void>(this, 0x0cu, 36u);
            return;
        }
        if (aiIsCurrentChildRaw(this, battle_name)) {
            botw::abi::call<void>(0x02596b9cu, this);
            botw::abi::call<void>(0x024ce5bcu, this);
            virtualCall<void>(this, 0x0cu, 36u);
            return;
        }
    } else {
        aiIsChildChangeable(cur);
    }

    botw::abi::call<void>(0x02596facu, this);
}

void AnimalBattleAggressive::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool AnimalBattleAggressive::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b290u, 0x1048b28cu, 0x100c95e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100c95c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c95b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c95a8u>>(type);
}

BOTW_EXPORT(0x024cee10, &AnimalBattleAggressive::loadParams_);

BOTW_EXPORT(0x024ce560, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024ce5b4, &AnimalBattleAggressive::init_);
BOTW_EXPORT(0x024ce648, &AnimalBattleAggressive::enter_);
BOTW_EXPORT(0x024ce78c, &AnimalBattleAggressive::calc_);
BOTW_EXPORT(0x024cee0c, &AnimalBattleAggressive::leave_);
BOTW_EXPORT(0x024cf5bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024cf680, &AnimalBattleAggressive::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
