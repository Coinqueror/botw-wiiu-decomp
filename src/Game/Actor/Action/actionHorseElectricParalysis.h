// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseElectricParalysis : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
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
        BOTW_CHECK_OFFSET(HorseElectricParalysis, mPauseDelayFrames_s, 0x18);
        BOTW_CHECK_OFFSET(HorseElectricParalysis, mCanRiddenWhenLeave_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseElectricParalysis, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(HorseElectricParalysis, mThrowOffAttackRigidBodyName_s, 0x28);
        BOTW_CHECK_OFFSET(HorseElectricParalysis, mIsEnableThrowOffAttack_d, 0x30);
        BOTW_CHECK_OFFSET(HorseElectricParalysis, mTimer, 0x34);
        BOTW_CHECK_OFFSET(HorseElectricParalysis, mBody, 0x38);
    }
};
BOTW_CHECK_SIZE(HorseElectricParalysis, 0x3c);

} // namespace uking::action
