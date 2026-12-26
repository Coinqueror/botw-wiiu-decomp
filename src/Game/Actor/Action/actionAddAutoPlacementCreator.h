// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AddAutoPlacementCreator : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mCount_m{};
    sead::SafeString mActorName_m{};
    sead::SafeString mShape_m{};
    u8 mIsAdded{};
    BOTW_PAD(0x25, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddAutoPlacementCreator, mCount_m, 0x10);
        BOTW_CHECK_OFFSET(AddAutoPlacementCreator, mActorName_m, 0x14);
        BOTW_CHECK_OFFSET(AddAutoPlacementCreator, mShape_m, 0x1c);
        BOTW_CHECK_OFFSET(AddAutoPlacementCreator, mIsAdded, 0x24);
    }
};
BOTW_CHECK_SIZE(AddAutoPlacementCreator, 0x28);

} // namespace uking::action
