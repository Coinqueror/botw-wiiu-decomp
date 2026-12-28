// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DragonTurn : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mAvoidStartDistance_s{};
    gptr<sead::Vector3f> mTargetVec_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mTurnRate{};
    be<f32> mSpeedBlend{};
    be<f32> mCurrentSpeed{};
    sead::Vector3f mAvoidDir{};
    be<f32> mAvoidBlend{};
    be<f32> mAvoidDistance{};
    sead::Vector3f mOffsetPos{};
    be<f32> mOffsetTimer{};

  private:
    sead::Vector3f computeTargetPos_() const;
    sead::Vector3f computeMoveDir_(const sead::Vector3f& frontDir,
                                   const sead::Vector3f& dirToTarget, f32 nearRatio,
                                   f32 clampedScale, bool isBehind, bool isClose) const;
    f32 updateAvoidance_(void* dragon, const sead::Vector3f& actorPos, sead::Vector3f& moveDir,
                         f32 distToTarget);
    void propagateVec3Param_(ksys::act::ai::ActionBase* child, const sead::Vector3f& value,
                             const char* keyName) const;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonTurn, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(DragonTurn, mAvoidStartDistance_s, 0x24);
        BOTW_CHECK_OFFSET(DragonTurn, mTargetVec_d, 0x28);
        BOTW_CHECK_OFFSET(DragonTurn, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(DragonTurn, mTurnRate, 0x30);
        BOTW_CHECK_OFFSET(DragonTurn, mSpeedBlend, 0x34);
        BOTW_CHECK_OFFSET(DragonTurn, mCurrentSpeed, 0x38);
        BOTW_CHECK_OFFSET(DragonTurn, mAvoidDir, 0x3c);
        BOTW_CHECK_OFFSET(DragonTurn, mAvoidBlend, 0x48);
        BOTW_CHECK_OFFSET(DragonTurn, mAvoidDistance, 0x4c);
        BOTW_CHECK_OFFSET(DragonTurn, mOffsetPos, 0x50);
        BOTW_CHECK_OFFSET(DragonTurn, mOffsetTimer, 0x5c);
    }
};
BOTW_CHECK_SIZE(DragonTurn, 0x60);

} // namespace uking::ai
