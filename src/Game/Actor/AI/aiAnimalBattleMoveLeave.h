// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiAnimalCommon.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalBattleMoveLeave : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mCheckForwardDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    animal::Timer3f mTurnTimer{};
    sead::Vector3f mMoveTargetPos{};
    animal::Timer3f mEscapeTimer{};
    be<s32> mTurnCount{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mCheckForwardDist_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mTurnTimer, 0x28);
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mMoveTargetPos, 0x34);
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mEscapeTimer, 0x40);
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mTurnCount, 0x4c);
    }
};
BOTW_CHECK_SIZE(AnimalBattleMoveLeave, 0x50);

} // namespace uking::ai
