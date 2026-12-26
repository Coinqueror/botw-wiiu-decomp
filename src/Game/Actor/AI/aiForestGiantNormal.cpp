// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantNormal.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ForestGiantNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mSleepingHearAwnRatio_s, "SleepingHearAwnRatio");
}

bool ForestGiantNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void ForestGiantNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimerMax2B4 = 120;
    mTimerMin2B0 = 120;
    mTimer2AC = 0.0f;
    botw::abi::call<void>(0x025c2408u, this, params);
    mWakeReactionPending = 0u;
}

void ForestGiantNormal::calc_() {
    using GiantType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100f9050u>;
    if (void* giant = dynamicCast<GiantType>(rawPtr(mActor), 0xe8u)) {
        if ((fieldAt<u8>(giant, 0xa08u) & 1u) == 0u) {
            botw::abi::call<void>(0x0379241cu, &mTimer2AC, -1.0f);
        } else {
            const u32 lo = static_cast<u32>(static_cast<s32>(mTimerMin2B0));
            const u32 hi = static_cast<u32>(static_cast<s32>(mTimerMax2B4));
            const s32 chosen = (lo == hi)
                                   ? static_cast<s32>(lo)
                                   : static_cast<s32>(lo + randomU32(globalRandom(), hi - lo));
            mTimer2AC = static_cast<f32>(chosen);
        }
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);

    const char* idle_name = rodataStr<0x100f9080u>("待機");
    const char* giveup_name = rodataStr<0x100f9088u>("諦め");
    const char* angry_name = rodataStr<0x100f9090u>("怒り");
    const char* dark_wake_name = rodataStr<0x100f9098u>("暗闇目覚め");
    const char* lost_name = rodataStr<0x100f90a8u>("見失い");
    const char* find_player_name = rodataStr<0x100f90b4u>("プレイヤー発見");
    const char* init_idle_name = rodataStr<0x100f90ccu>("初期待機");
    const char* dmg_react_name = rodataStr<0x100f90dcu>("攻撃反応");

    auto is_idle_like = [&]() {
        return aiIsCurrentChildRaw(this, idle_name) || aiIsCurrentChildRaw(this, init_idle_name) ||
               aiIsCurrentChildRaw(this, giveup_name) || aiIsCurrentChildRaw(this, lost_name);
    };

    bool call_base = true;
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (is_idle_like() && mWakeReactionPending != 0u) {
            botw::abi::call<void>(0x025c6a20u, this);
            if (child == virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u))
                botw::abi::call<void>(0x026207c0u, this);
            call_base = false;
        }
        mWakeReactionPending = 0u;
        if (call_base)
            botw::abi::call<void>(0x025c6a20u, this);
    } else if (!aiIsChildChangeable(child)) {
        botw::abi::call<void>(0x025c6a20u, this);
    } else {
        if (!aiIsCurrentChildRaw(this, dark_wake_name)) {
            if (is_idle_like() && mWakeReactionPending != 0u) {
                botw::abi::call<void>(0x025c6a20u, this);
                if (child == virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u))
                    botw::abi::call<void>(0x026207c0u, this);
                call_base = false;
            }
        }
        mWakeReactionPending = 0u;
        if (call_base)
            botw::abi::call<void>(0x025c6a20u, this);
    }

    const bool is_alert =
        aiIsCurrentChildRaw(this, find_player_name) || aiIsCurrentChildRaw(this, dmg_react_name) ||
        aiIsCurrentChildRaw(this, angry_name) || aiIsCurrentChildRaw(this, lost_name);
    if (is_alert && botw::abi::call<u32>(0x029573f4u, rawPtr(mActor)) == 0u)
        botw::abi::call<void>(0x02620864u, this);
    else
        botw::abi::call<void>(0x026207dcu, this);
}

void ForestGiantNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool ForestGiantNormal::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x03000015u) {
        mWakeReactionPending = 0u;
        return false;
    }
    if (msgType(msg) == 0x03000016u) {
        mWakeReactionPending = 1u;
        return false;
    }
    return botw::abi::call<bool>(0x025c6f80u, this, &msg);
}

bool ForestGiantNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c01cu, 0x1048c020u, 0x100f9020u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100f9000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f8ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f8fe0u>>(type);
}

BOTW_EXPORT(0x02620d90, &ForestGiantNormal::loadParams_);

BOTW_EXPORT(0x0262071c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x02620770, &ForestGiantNormal::init_);
BOTW_EXPORT(0x02620774, &ForestGiantNormal::enter_);
BOTW_EXPORT(0x026208ec, &ForestGiantNormal::calc_);
BOTW_EXPORT(0x02620d8c, &ForestGiantNormal::leave_);
BOTW_EXPORT(0x02620f48, &ForestGiantNormal::handleMessage_);
BOTW_EXPORT(0x0262161c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02621680, &ForestGiantNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
