// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GolemWeakPointRoot : public ksys::act::ai::Ai {
  public:
    static GolemWeakPointRoot* construct(GolemWeakPointRoot* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x14);
    u8 mParentLink[0xdc]{};
    u8 mHitTargetLink[0x0c]{};
    be<u32> mHitSender[4]{};
    u8 mHasHit{};
    u8 mPad12D[3]{};
    be<u32> mHitLinkVtbl{};
    be<f32> mStartPosX{};
    be<f32> mStartPosY{};
    be<f32> mStartPosZ{};
    be<u32> mHitCount{};
    u8 mField144[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mParentLink, 0x34);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mHitTargetLink, 0x110);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mHitSender, 0x11c);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mHasHit, 0x12c);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mHitLinkVtbl, 0x130);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mStartPosX, 0x134);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mStartPosY, 0x138);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mStartPosZ, 0x13c);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mHitCount, 0x140);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mField144, 0x144);
    }
};

} // namespace uking::ai
