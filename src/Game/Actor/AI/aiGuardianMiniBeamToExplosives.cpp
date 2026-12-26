#include "Game/Actor/AI/aiGuardianMiniBeamToExplosives.h"

#include "Game/Actor/AI/aiBossCommon.h"

namespace uking::ai {

void GuardianMiniBeamToExplosives::calc_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildChangeable(child) &&
        botw::abi::call<u32>(0x0295545cu, rawPtr(mExplosiveMgr), rawPtr(mActor), 999.0f, 999.0f,
                             3.14159274f) != 0u) {
        aiSetFailed(this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x101093b0u>("後ずさり"))) {
        auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
            botw::abi::call<void>(0x0252e220u, this);
            botw::abi::call<void>(0x0252e16cu, this);
            return;
        }
        botw::GuestLocal<sead::Vector3f> pos{};
        virtualCall<void>(this, 0x0cu, 45u, pos.ptr());
        botw::abi::call<void>(0x02950718u, rawPtr(mActor), pos.ptr());
        auto* tree = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        boss::propagateVec3Param<0x101093a4u, 0x02687ad8u, 0x02687e28u>(tree, "TargetPos",
                                                                        pos.ptr());
        return;
    }

    GuardianMiniBeamAttack::calc_();
    if (aiIsCurrentChildRaw(this, rodataStr<0x101093c0u>("戦闘攻撃"))) {
        botw::GuestLocal<sead::Vector3f> pos{};
        if (virtualCall<u32>(this, 0x0cu, 45u, pos.ptr()) != 0u) {
            botw::abi::call<void>(0x02950718u, rawPtr(mActor), pos.ptr());
            auto* tree = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
            boss::propagateVec3Param<0x101093a4u, 0x02687ad8u, 0x02687e28u>(tree, "TargetPos",
                                                                            pos.ptr());
        }
    }
}

BOTW_EXPORT(0x02686f40, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02682ef0u>);
BOTW_EXPORT(0x02687350, &GuardianMiniBeamToExplosives::calc_);
BOTW_EXPORT(0x02687f74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02687fb0, &aiPostLeave);

} // namespace uking::ai
