// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseFreeze : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<f32>> mPauseDelayFrames_s{};
    gptr<const be<bool>> mCanRiddenWhenLeave_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mThrowOffAttackRigidBodyName_s{};
    gptr<be<bool>> mIsEnableThrowOffAttack_d{};
    be<f32> mTimer{};
    gptr<void> mBody{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseFreeze, mPauseDelayFrames_s, 0x18);
        BOTW_CHECK_OFFSET(HorseFreeze, mCanRiddenWhenLeave_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseFreeze, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(HorseFreeze, mThrowOffAttackRigidBodyName_s, 0x28);
        BOTW_CHECK_OFFSET(HorseFreeze, mIsEnableThrowOffAttack_d, 0x30);
        BOTW_CHECK_OFFSET(HorseFreeze, mTimer, 0x34);
        BOTW_CHECK_OFFSET(HorseFreeze, mBody, 0x38);
    }
};
BOTW_CHECK_SIZE(HorseFreeze, 0x3c);

} // namespace uking::action
