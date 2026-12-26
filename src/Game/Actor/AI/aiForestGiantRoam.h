// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x34]{};
    gptr<sead::Vector3f> mCentralPos_d{};
    u8 mStatePad58[0x30]{};
    gptr<const be<f32>> mReturnHomeDist_s{};
    u8 mHasReturnPath{};
    u8 mPad8D[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantRoam, mCentralPos_d, 0x54);
        BOTW_CHECK_OFFSET(ForestGiantRoam, mReturnHomeDist_s, 0x88);
        BOTW_CHECK_OFFSET(ForestGiantRoam, mHasReturnPath, 0x8c);
    }
};
BOTW_CHECK_SIZE(ForestGiantRoam, 0x90);

} // namespace uking::ai
