// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAddCalcScaleMapUnit.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

f32 stepScaleAddCalcFromZero(f32 target, f32 add_rate, f32 max_step_rate, f32 min_step_rate) {
    const f32 remain = 1.0f - add_rate;
    const f32 ratio =
        1.0f - botw::abi::call<f32>(0x0202356cu, remain,
                                    detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u)));
    const f32 max_step = max_step_rate * detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    const f32 min_step = min_step_rate * detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    const f32 abs_diff = std::fabs(target);
    if (!(abs_diff > min_step))
        return target;

    const f32 step = abs_diff * ratio;
    if (step > max_step)
        return target < 0.0f ? -max_step : max_step;
    if (step < min_step)
        return target < 0.0f ? -min_step : min_step;
    return target * ratio;
}

f32 stepScaleAddCalc(f32 current, f32 target, f32 add_rate, f32 max_step_rate, f32 min_step_rate) {
    const f32 remain = 1.0f - add_rate;
    const f32 ratio =
        1.0f - botw::abi::call<f32>(0x0202356cu, remain,
                                    detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u)));
    const f32 max_step = max_step_rate * detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    const f32 min_step = min_step_rate * detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    const f32 diff = target - current;
    const f32 abs_diff = std::fabs(diff);
    if (!(abs_diff > min_step))
        return target;

    const f32 step = abs_diff * ratio;
    if (step > max_step)
        return diff < 0.0f ? (current - max_step) : (current + max_step);
    if (step < min_step)
        return diff < 0.0f ? (current - min_step) : (current + min_step);
    return std::fmaf(diff, ratio, current);
}

void writeUniformScale(void* actor, f32 scale) {
    detail::writeField<f32>(actor, 0x278, scale);
    detail::writeField<f32>(actor, 0x27c, scale);
    detail::writeField<f32>(actor, 0x274, scale);
}

} // namespace

bool ForkAddCalcScaleMapUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887acu, 0x104887b0u, 0x1004a9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1004a9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a9b8u>>(type);
}

bool ForkAddCalcScaleMapUnit::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkAddCalcScaleMapUnit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0221d9f4u, this);

    void* actor = detail::ptrOf(mActor);
    const f32 base_scale = detail::readField<f32>(actor, 0x274);
    mTargetScale = base_scale;
    mMaxStepRate = base_scale / static_cast<f32>(*detail::ptrOf(mScaleTime_m));

    f32 min_rate = base_scale * static_cast<f32>(*detail::ptrOf(mMinAddScaleRate_s));
    if (min_rate < 0.0f) {
        min_rate = 0.0f;
    } else if (min_rate > 1.0f) {
        min_rate = 1.0f;
    }
    mMinStepRate = min_rate;

    const f32 start_scale = static_cast<f32>(*detail::ptrOf(mStartRate_s)) * base_scale;
    if (start_scale > 0.0f) {
        writeUniformScale(detail::ptrOf(mActor), start_scale);
        return;
    }

    const f32 next = stepScaleAddCalcFromZero(
        static_cast<f32>(mTargetScale), static_cast<f32>(*detail::ptrOf(mAddRate_s)),
        static_cast<f32>(mMaxStepRate), static_cast<f32>(mMinStepRate));
    writeUniformScale(detail::ptrOf(mActor), next);
}

void ForkAddCalcScaleMapUnit::calc_() {
    botw::abi::call<void>(0x0221da14u, this);

    void* actor = detail::ptrOf(mActor);
    const f32 current = detail::readField<f32>(actor, 0x274);
    const f32 target = static_cast<f32>(mTargetScale);
    if (current == target) {
        botw::abi::call<void>(0x0221da90u, this);
        return;
    }

    const f32 next =
        stepScaleAddCalc(current, target, static_cast<f32>(*detail::ptrOf(mAddRate_s)),
                         static_cast<f32>(mMaxStepRate), static_cast<f32>(mMinStepRate));
    writeUniformScale(detail::ptrOf(mActor), next);
}

void ForkAddCalcScaleMapUnit::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkAddCalcScaleMapUnit::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mStartRate_s, "StartRate");
    getStaticParam(&mAddRate_s, "AddRate");
    getStaticParam(&mMinAddScaleRate_s, "MinAddScaleRate");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
}

BOTW_EXPORT(0x021e272c, &ForkAddCalcScaleMapUnit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021e2058, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x021e20ac, &ForkAddCalcScaleMapUnit::init_);
BOTW_EXPORT(0x021e20b0, &ForkAddCalcScaleMapUnit::enter_);
BOTW_EXPORT(0x021e2320, &ForkAddCalcScaleMapUnit::calc_);
BOTW_EXPORT(0x021e258c, &ForkAddCalcScaleMapUnit::leave_);
BOTW_EXPORT(0x021e2590, &ForkAddCalcScaleMapUnit::loadParams_);

} // namespace uking::action
