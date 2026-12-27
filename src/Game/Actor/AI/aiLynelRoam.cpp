// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLynelRoam.h"

namespace uking::ai {

namespace {

f32 sampleU32Range(u32 lo, u32 hi) {
    const u32 chosen = (lo == hi) ? lo : (lo + randomU32(globalRandom(), hi - lo));
    return static_cast<f32>(static_cast<s32>(chosen));
}

void sampleMoveInterval(LynelRoam* self) {
    const u32 lo = static_cast<u32>(*rawPtr(fieldAt<gptr<const be<s32>>>(self, 0x20u)));
    const u32 hi = static_cast<u32>(*rawPtr(fieldAt<gptr<const be<s32>>>(self, 0x24u)));
    const f32 val = static_cast<f32>(static_cast<s32>(lo + randomU32(globalRandom(), hi - lo)));
    fieldAt<be<f32>>(self, 0x74u) = val;
    fieldAt<be<f32>>(self, 0x78u) = val;
    fieldAt<be<f32>>(self, 0x7cu) = -1.0f;
}

void chooseNextActionOrWait(LynelRoam* self, bool prefer_wait_call) {
    botw::GuestLocal<sead::Vector3f> target_pos;
    if (botw::abi::call<u32>(0x0274d820u, self, target_pos.ptr()) == 0u &&
        botw::abi::call<u32>(0x0274dd78u, self, target_pos.ptr()) == 0u &&
        botw::abi::call<u32>(0x0274ec30u, self, target_pos.ptr()) == 0u) {
        if (prefer_wait_call) {
            botw::abi::call<void>(0x0274e0c8u, self);
        } else {
            botw::GuestLocal<sead::Vector3f> out_pos;
            botw::abi::call<void>(0x0274e8bcu, self, out_pos.ptr());
            botw::abi::call<void>(0x0274eb7cu, self, out_pos.ptr());
        }
        return;
    }
    botw::abi::call<void>(0x0274df9cu, self, target_pos.ptr());
}

} // namespace

void LynelRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

bool LynelRoam::init_(sead::Heap* heap) { return true; }

void LynelRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 sp_time = static_cast<u32>(*rawPtr(mNoSpAttackMoveTime_s));
    fieldAt<be<u32>>(this, 0x60u) = sp_time;
    fieldAt<be<u32>>(this, 0x64u) = sp_time;
    fieldAt<be<f32>>(this, 0x5cu) = sampleU32Range(sp_time, sp_time);

    sampleMoveInterval(this);
    const f32 no_move = static_cast<f32>(*rawPtr(mNoMoveTime_s));
    fieldAt<be<f32>>(this, 0x68u) = no_move;
    fieldAt<be<f32>>(this, 0x6cu) = no_move;
    fieldAt<be<f32>>(this, 0x70u) = -1.0f;

    botw::GuestLocal<sead::Vector3f> target_pos;
    if (botw::abi::call<u32>(0x0274d820u, this, target_pos.ptr()) == 0u &&
        botw::abi::call<u32>(0x0274dd78u, this, target_pos.ptr()) == 0u) {
        botw::abi::call<void>(0x0274e0c8u, this);
        return;
    }
    botw::abi::call<void>(0x0274df9cu, this, target_pos.ptr());
}

void LynelRoam::calc_() {
    bool sp_timer_active = false;
    if (botw::abi::call<u32>(0x0274e318u, this) != 0u) {
        botw::abi::call<void>(0x0379241cu, &fieldAt<be<f32>>(this, 0x5cu), -1.0f);
        sp_timer_active = static_cast<f32>(fieldAt<be<f32>>(this, 0x5cu)) > 0.0f;
    } else {
        const u32 lo = static_cast<u32>(fieldAt<be<u32>>(this, 0x60u));
        const u32 hi = static_cast<u32>(fieldAt<be<u32>>(this, 0x64u));
        fieldAt<be<f32>>(this, 0x5cu) = sampleU32Range(lo, hi);
    }

    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) > animal::kTimerEpsilon)
        botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x68u));
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x74u)) > animal::kTimerEpsilon)
        botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x74u));

    auto* child = vcallGetCurrentChild();
    const bool child_ended = aiIsChildFinished(child) || aiIsChildFailed(child);
    if (child_ended) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10123c2cu>("移動"))) {
            const f32 no_move = static_cast<f32>(*rawPtr(mNoMoveTime_s));
            fieldAt<be<f32>>(this, 0x68u) = no_move;
            fieldAt<be<f32>>(this, 0x6cu) = no_move;
            fieldAt<be<f32>>(this, 0x70u) = -1.0f;
            if (botw::abi::call<u32>(0x0274e5ecu, this) != 0u && !sp_timer_active) {
                botw::GuestLocal<sead::Vector3f> out_pos;
                botw::abi::call<void>(0x0274e8bcu, this, out_pos.ptr());
                botw::abi::call<void>(0x0274eb7cu, this, out_pos.ptr());
            } else {
                botw::abi::call<void>(0x0274e8a0u, this);
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123c34u>("回転"))) {
            botw::abi::call<void>(0x0274e8a0u, this);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123c44u>("暇つぶし"))) {
            sampleMoveInterval(this);
            if (static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) > animal::kTimerEpsilon)
                botw::abi::call<void>(0x0274e0c8u, this);
            else
                chooseNextActionOrWait(this, true);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123c3cu>("待機"))) {
            if (static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) > animal::kTimerEpsilon) {
                botw::GuestLocal<sead::Vector3f> out_pos;
                botw::abi::call<void>(0x0274e8bcu, this, out_pos.ptr());
                botw::abi::call<void>(0x0274eb7cu, this, out_pos.ptr());
            } else {
                chooseNextActionOrWait(this, false);
            }
        } else {
            sampleMoveInterval(this);
            if (static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) > animal::kTimerEpsilon)
                botw::abi::call<void>(0x0274e0c8u, this);
            else
                chooseNextActionOrWait(this, true);
        }
    } else if (aiIsChildChangeable(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10123c2cu>("移動"))) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x8cu)) > animal::kTimerEpsilon)) {
                const f32 no_move = static_cast<f32>(*rawPtr(mNoMoveTime_s));
                fieldAt<be<f32>>(this, 0x68u) = no_move;
                fieldAt<be<f32>>(this, 0x6cu) = no_move;
                fieldAt<be<f32>>(this, 0x70u) = -1.0f;
                if (botw::abi::call<u32>(0x0274e5ecu, this) != 0u && !sp_timer_active) {
                    botw::GuestLocal<sead::Vector3f> out_pos;
                    botw::abi::call<void>(0x0274e8bcu, this, out_pos.ptr());
                    botw::abi::call<void>(0x0274eb7cu, this, out_pos.ptr());
                } else {
                    botw::abi::call<void>(0x0274e8a0u, this);
                }
            }
        } else if (!aiIsCurrentChildRaw(this, rodataStr<0x10123c34u>("回転")) &&
                   !aiIsCurrentChildRaw(this, rodataStr<0x10123c44u>("暇つぶし")) &&
                   aiIsCurrentChildRaw(this, rodataStr<0x10123c3cu>("待機"))) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) > animal::kTimerEpsilon) &&
                !(static_cast<f32>(fieldAt<be<f32>>(this, 0x80u)) > animal::kTimerEpsilon)) {
                botw::GuestLocal<sead::Vector3f> target_pos;
                botw::abi::call<u32>(0x0274d820u, this, target_pos.ptr());
                botw::abi::call<void>(0x0274df9cu, this, target_pos.ptr());
                return;
            }
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x74u)) > animal::kTimerEpsilon)) {
                if (botw::abi::call<u32>(0x0274ee78u, this) == 0u)
                    botw::abi::call<void>(0x0274e834u, this);
                else
                    botw::abi::call<void>(0x0274f1b8u, this);
                return;
            }
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10123c2cu>("移動"))) {
        botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x8cu));
        botw::abi::call<void>(0x0274f854u, this);
    }
}

void LynelRoam::leave_() {}

bool LynelRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb48u, 0x1048cb44u, 0x10123b88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10123b68u>>(type);
}

BOTW_EXPORT(0x02750158, &LynelRoam::loadParams_);

BOTW_EXPORT(0x0274d7c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0274d818, &LynelRoam::init_);
BOTW_EXPORT(0x0274e0d8, &LynelRoam::enter_);
BOTW_EXPORT(0x0274fa4c, &LynelRoam::calc_);
BOTW_EXPORT(0x02750154, &LynelRoam::leave_);
BOTW_EXPORT(0x02750864, &LynelRoam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
