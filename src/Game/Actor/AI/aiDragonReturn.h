// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DragonReturn : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotateRate_s{};
    gptr<const be<f32>> mChangeMoveHeight_s{};
    gptr<const be<f32>> mFinishHeight_s{};
    gptr<const be<f32>> mAngle_s{};
    gptr<const be<f32>> mAvoidStartDistance_s{};
    gptr<const be<f32>> mReturnStartFrame_s{};
    u8 mHasInitDir{};
    BOTW_PAD(0x3d, 0x03);
    sead::Vector3f mTargetDir{};
    be<f32> mSpeedBlend{};
    be<f32> mCurrentSpeed{};
    sead::Vector3f mAvoidDir{};
    be<f32> mAvoidBlend{};
    be<f32> mAvoidDistance{};
    u8 mCloudStarted{};
    BOTW_PAD(0x69, 0x03);
    std::array<be<u32>, 4> mCloudEffectHandle{};

  private:
    void initTargetDir_();
    sead::Vector3f computeMoveDir_(const sead::Vector3f& frontDir, const sead::Vector3f& desiredDir,
                                   f32 clampedScale, bool isBehind) const;
    f32 updateAvoidance_(void* dragon, const sead::Vector3f& actorPos, sead::Vector3f& moveDir);
    void propagateVec3Param_(ksys::act::ai::ActionBase* child, const sead::Vector3f& value,
                             const char* keyName) const;
    void tryChangeToHighAltitude_(void* dragon, const sead::Vector3f& frontDir,
                                  const sead::Vector3f& actorPos);
    void updateCloudEffect_(void* dragon, const sead::Vector3f& actorPos);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonReturn, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(DragonReturn, mRotateRate_s, 0x24);
        BOTW_CHECK_OFFSET(DragonReturn, mChangeMoveHeight_s, 0x28);
        BOTW_CHECK_OFFSET(DragonReturn, mFinishHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(DragonReturn, mAngle_s, 0x30);
        BOTW_CHECK_OFFSET(DragonReturn, mAvoidStartDistance_s, 0x34);
        BOTW_CHECK_OFFSET(DragonReturn, mReturnStartFrame_s, 0x38);
        BOTW_CHECK_OFFSET(DragonReturn, mHasInitDir, 0x3c);
        BOTW_CHECK_OFFSET(DragonReturn, mTargetDir, 0x40);
        BOTW_CHECK_OFFSET(DragonReturn, mSpeedBlend, 0x4c);
        BOTW_CHECK_OFFSET(DragonReturn, mCurrentSpeed, 0x50);
        BOTW_CHECK_OFFSET(DragonReturn, mAvoidDir, 0x54);
        BOTW_CHECK_OFFSET(DragonReturn, mAvoidBlend, 0x60);
        BOTW_CHECK_OFFSET(DragonReturn, mAvoidDistance, 0x64);
        BOTW_CHECK_OFFSET(DragonReturn, mCloudStarted, 0x68);
        BOTW_CHECK_OFFSET(DragonReturn, mCloudEffectHandle, 0x6c);
    }
};
BOTW_CHECK_SIZE(DragonReturn, 0x7c);

} // namespace uking::ai
