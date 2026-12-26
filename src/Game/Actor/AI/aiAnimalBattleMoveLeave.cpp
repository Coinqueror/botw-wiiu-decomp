// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalBattleMoveLeave.h"

namespace uking::ai {

bool AnimalBattleMoveLeave::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b298u, 0x1048b294u, 0x100c98d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c98c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c98b4u>>(type);
}

bool AnimalBattleMoveLeave::init_(sead::Heap* heap) { return true; }

void AnimalBattleMoveLeave::calc_() {
    const char* turn_name = rodataStr<0x100c9940u>("旋回");

    bool recompute_target = false;
    if (!aiIsCurrentChildRaw(this, turn_name)) {
        if (!(static_cast<f32>(mTurnTimer.cur) > animal::kTimerEpsilon) &&
            !(static_cast<f32>(mEscapeTimer.cur) > animal::kTimerEpsilon)) {
            recompute_target = true;
        }
    }

    if (recompute_target) {
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x024cfcd4u, pos.ptr(), this);
        mMoveTargetPos = *pos;
    } else {
        botw::abi::call<void>(0x037924b4u, &mTurnTimer);
        if (!(static_cast<f32>(mTurnTimer.cur) > animal::kTimerEpsilon)) {
            mTurnTimer.prev = -1.0f;
            mTurnTimer.cur = -1.0f;
            mTurnTimer.step = 0.0f;
        }
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    animal::propagateVec3Param<0x100c9948u, 0x024d0c70u, 0x024d0fc0u>(child, &mMoveTargetPos);

    botw::abi::call<void>(0x037924b4u, &mEscapeTimer);
    if (!(static_cast<f32>(mEscapeTimer.cur) > animal::kTimerEpsilon)) {
        mEscapeTimer.prev = -1.0f;
        mEscapeTimer.cur = -1.0f;
        mEscapeTimer.step = 0.0f;
    }

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
        if (botw::abi::call<u32>(0x024cf8c4u, this) == 0u) {
            auto* actor = rawPtr(mActor);
            botw::GuestLocal<sead::Vector3f> start_pos;
            start_pos->x = fieldAt<be<f32>>(actor, 0x204u);
            start_pos->y = fieldAt<be<f32>>(actor, 0x214u);
            start_pos->z = fieldAt<be<f32>>(actor, 0x224u);

            const f32 fx = fieldAt<be<f32>>(actor, 0x200u);
            const f32 fy = fieldAt<be<f32>>(actor, 0x210u);
            const f32 fz = fieldAt<be<f32>>(actor, 0x220u);
            botw::GuestLocal<sead::Vector3f> end_pos;
            end_pos->x = static_cast<f32>(start_pos->x) + fx * 3.0f;
            end_pos->y = static_cast<f32>(start_pos->y) + fy * 3.0f;
            end_pos->z = static_cast<f32>(start_pos->z) + fz * 3.0f;

            if (botw::abi::call<u32>(0x02b67c70u, start_pos.ptr(), end_pos.ptr(), nullptr, 1.0f,
                                     2.0f) != 0u) {
                mMoveTargetPos = *end_pos;
                mEscapeTimer.cur = 10.0f;
                mEscapeTimer.prev = 10.0f;
                mEscapeTimer.step = -1.0f;
                botw::abi::call<void>(0x024cfb8cu, this);
                return;
            }
            if (static_cast<s32>(mTurnCount) < 3) {
                botw::abi::call<void>(0x024cf93cu, this);
                return;
            }
            aiSetFailed(this);
            botw::abi::call<void>(0x024cfb8cu, this);
            return;
        }

        if (!aiIsCurrentChildRaw(this, turn_name) && aiIsChildFinished(cur))
            aiSetFinished(this);
        botw::abi::call<void>(0x024cfb8cu, this);
        return;
    }

    if (!aiIsChildChangeable(cur))
        return;

    bool need_turn = false;
    if (!aiIsCurrentChildRaw(this, turn_name) &&
        !(static_cast<f32>(mEscapeTimer.cur) > animal::kTimerEpsilon) &&
        botw::abi::call<u32>(0x024cf8c4u, this) == 0u) {
        need_turn = true;
    }
    if (need_turn)
        botw::abi::call<void>(0x024cf93cu, this);
}

void AnimalBattleMoveLeave::leave_() {}

void AnimalBattleMoveLeave::loadParams_() {
    getStaticParam(&mCheckForwardDist_s, "CheckForwardDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024d1154, &AnimalBattleMoveLeave::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024cf868, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024cf8bc, &AnimalBattleMoveLeave::init_);
BOTW_EXPORT(0x024d0548, &AnimalBattleMoveLeave::calc_);
BOTW_EXPORT(0x024d0a50, &AnimalBattleMoveLeave::leave_);
BOTW_EXPORT(0x024d0a54, &AnimalBattleMoveLeave::loadParams_);

} // namespace uking::ai
