// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAdvanceTime.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AdvanceTime::loadParams_() {
    getDynamicParam(&mDestTime_d, "DestTime");
    getDynamicParam(&mDirectTime_d, "DirectTime");
    getDynamicParam(&mPassTime_d, "PassTime");
    getDynamicParam(&mActReset_d, "ActReset");
}

bool AdvanceTime::init_(sead::Heap* heap) { return true; }

void AdvanceTime::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kWorldMgrPtrAddr = 0x1047be88u;
    constexpr u32 kSetTimeAddr = 0x03661bfcu;
    constexpr u32 kOnTimeChangedAddr = 0x0351a7d4u;
    constexpr f32 kFullDay = 360.0f;
    constexpr f32 kDegPerHour = 15.0f;
    static constexpr f32 kDestTimeAngles[15] = {
        75.0f,  180.0f, 315.0f, 90.0f,  240.0f, 300.0f, 45.0f,  60.0f,
        105.0f, 150.0f, 195.0f, 255.0f, 285.0f, 315.0f, 360.0f,
    };

    mIsTimeAdvanced = 0u;
    void* world_mgr = detail::readGlobalPtr(kWorldMgrPtrAddr);
    void* time_mgr = (world_mgr && detail::readPtr(world_mgr, 0x45c) != nullptr)
                         ? detail::readPtr(detail::readPtr(world_mgr, 0x464), 0)
                         : nullptr;
    if (!time_mgr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(kOnTimeChangedAddr, time_mgr);

    const s32 dest_time = static_cast<s32>(*mDestTime_d);
    if (dest_time != -1) {
        if (static_cast<u32>(dest_time) <= 14u) {
            botw::abi::call<void>(kSetTimeAddr, time_mgr, kDestTimeAngles[dest_time]);
            if (static_cast<s32>(*mDirectTime_d) == -1 && static_cast<s32>(*mPassTime_d) == -1)
                return;
        }
        detail::setFailed(this);
        return;
    }

    const s32 direct_time = static_cast<s32>(*mDirectTime_d);
    if (direct_time != -1) {
        botw::abi::call<void>(kSetTimeAddr, time_mgr, static_cast<f32>(direct_time) * kDegPerHour);
        if (static_cast<s32>(*mDestTime_d) == -1 && static_cast<s32>(*mPassTime_d) == -1)
            return;
        detail::setFailed(this);
        return;
    }

    const s32 pass_time = static_cast<s32>(*mPassTime_d);
    if (pass_time == -1)
        return;

    const f32 cur_angle = detail::readField<f32>(time_mgr, 0x98);
    f32 next_angle = std::fma(static_cast<f32>(pass_time), kDegPerHour, cur_angle);
    if (!(next_angle < kFullDay))
        next_angle -= kFullDay;
    botw::abi::call<void>(kSetTimeAddr, time_mgr, next_angle);
    if (static_cast<s32>(*mDestTime_d) == -1 && static_cast<s32>(*mDirectTime_d) == -1)
        return;
    detail::setFailed(this);
}

void AdvanceTime::leave_() {}

bool AdvanceTime::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872acu, 0x104872b0u, 0x10015400u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100153f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100153e0u>>(type);
}

BOTW_EXPORT(0x020b55b0, &AdvanceTime::loadParams_);

BOTW_EXPORT(0x020b50b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b510c, &AdvanceTime::init_);
BOTW_EXPORT(0x020b5114, &AdvanceTime::enter_);
BOTW_EXPORT(0x020b55ac, &AdvanceTime::leave_);
BOTW_EXPORT(0x020b5e8c, &AdvanceTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
