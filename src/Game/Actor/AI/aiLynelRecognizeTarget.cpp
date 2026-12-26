// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelRecognizeTarget.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool LynelRecognizeTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb38u, 0x1048cb34u, 0x10123528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10123508u>>(type);
}

bool LynelRecognizeTarget::init_(sead::Heap* heap) { return true; }

void LynelRecognizeTarget::leave_() {
    auto* state = actorState(rawPtr(mActor));
    state->mActorFlags2 = static_cast<u32>(state->mActorFlags2) & ~0x01000000u;
    virtualCall<void>(rawPtr(mActor), 0x0e8u, 92u, 0u, 0.0f);
}

void LynelRecognizeTarget::loadParams_() {
    getStaticParam(&mAttensionStartPoint_s, "AttensionStartPoint");
    getStaticParam(&mObserveEndPoint_s, "ObserveEndPoint");
    getStaticParam(&mDrawnWeaponPoint_s, "DrawnWeaponPoint");
    getStaticParam(&mWeaponAimPoint_s, "WeaponAimPoint");
    getStaticParam(&mAttackPoint_s, "AttackPoint");
    getStaticParam(&mDashPoint_s, "DashPoint");
    getStaticParam(&mAppPoint_s, "AppPoint");
    getStaticParam(&mHorseRidePoint_s, "HorseRidePoint");
    getStaticParam(&mDamagePoint_s, "DamagePoint");
    getStaticParam(&mTrickedMaskPoint_s, "TrickedMaskPoint");
    getStaticParam(&mBombPoint_s, "BombPoint");
    getStaticParam(&mAimPoint_s, "AimPoint");
    getStaticParam(&mNearDistPoint_s, "NearDistPoint");
    getStaticParam(&mMiddleDistPoint_s, "MiddleDistPoint");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mTiredPoint_s, "TiredPoint");
    getStaticParam(&mForceBattleStartTime_s, "ForceBattleStartTime");
    getStaticParam(&mNearDistance_s, "NearDistance");
    getStaticParam(&mFarDistance_s, "FarDistance");
    getStaticParam(&mAimAngle_s, "AimAngle");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
    getAITreeVariable(&mLynelAreaAlarmPoint_a, "LynelAreaAlarmPoint");
}

BOTW_EXPORT(0x0274cf74, &LynelRecognizeTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0274a498, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
void LynelRecognizeTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    using LynelActorType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10123600u>;

    mForceBattleTimer = static_cast<f32>(static_cast<s32>(*rawPtr(mForceBattleStartTime_s)));
    auto* actor = rawPtr(mActor);
    if (mHasAlarmTarget == 0u) {
        void* sub = rawPtr(fieldAt<gptr<void>>(actor, 0x390u));
        const bool clear = botw::abi::call<u32>(0x030e9a80u, sub, 0u) == 0u &&
                           (static_cast<u32>(*rawPtr(mLynelAIFlags_a)) & 1u) == 0u;
        mHasAlarmTarget = clear ? 0u : 1u;
        if (mHasAlarmTarget == 0u && dynamicCast<LynelActorType>(actor, 0xe8u) != nullptr) {
            mHasAlarmTarget = static_cast<u8>(
                botw::abi::call<u32>(0x0378daccu, reinterpret_cast<u8*>(actor) + 0x998u,
                                     reinterpret_cast<u8*>(actor) + 0x844u));
        }
    }

    const u32 flags = static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u));
    if ((flags & 0x02000000u) != 0u) {
        botw::abi::call<void>(0x0274b118u, this, 1u);
        const f32 pt = static_cast<f32>(static_cast<s32>(mAlarmPoint));
        if (pt >= static_cast<f32>(static_cast<s32>(*rawPtr(mObserveEndPoint_s))))
            botw::abi::call<void>(0x0274b2a4u, this);
        else if (pt < static_cast<f32>(static_cast<s32>(*rawPtr(mAttensionStartPoint_s))))
            botw::abi::call<void>(0x0274b460u, this);
        else
            botw::abi::call<void>(0x0274b374u, this);
    } else if ((flags & 0x01000000u) != 0u) {
        botw::abi::call<void>(0x0274b118u, this, 1u);
        const f32 pt = static_cast<f32>(static_cast<s32>(mAlarmPoint));
        if (pt < static_cast<f32>(static_cast<s32>(*rawPtr(mAttensionStartPoint_s))))
            botw::abi::call<void>(0x0274b460u, this);
        else
            botw::abi::call<void>(0x0274b374u, this);
    } else {
        mAlarmPoint = 0;
        botw::abi::call<void>(0x0274b54cu, this);
        botw::abi::call<void>(0x0274b5a0u, this);
    }
    fieldAt<be<u32>>(actor, 0x364u) =
        static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) | 0x01000000u;
}

BOTW_EXPORT(0x0274a4ec, &LynelRecognizeTarget::init_);
BOTW_EXPORT(0x0274b65c, &LynelRecognizeTarget::enter_);
BOTW_EXPORT(0x0274c46c, &LynelRecognizeTarget::leave_);
BOTW_EXPORT(0x0274c49c, &LynelRecognizeTarget::loadParams_);

} // namespace uking::ai
