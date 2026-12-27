// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossIronBallRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossIronBallRoot* construct(PriestBossIronBallRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  private:
    bool hasStateFlag_(u16 flag) const { return (static_cast<u16>(mStateFlags) & flag) != 0u; }
    void clearPendingLink_();
    void updateSpawnedLinkAndGrab_();
    void handleSubState_();
    void updateTargetMotion_();
    void updateGrabbedLinks_();

  protected:
    struct ActorLinkSlot {
        u8 mData[0x1c]{};
        u8 mFlag{};
        u8 mPad[3]{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(ActorLinkSlot, 0x24);

    u8 mPad20[0x4]{};
    gptr<const be<u32>> mParam24{};
    gptr<const be<u32>> mParam28{};
    gptr<const be<u32>> mParam2c{};
    gptr<const be<s32>> mParam30{};
    sead::SafeString mActorName34{};
    be<u32> mSub3c{};
    u8 mPad40[0x8]{};
    be<u16> mStateFlags{};
    u8 mPad4a[0x2]{};
    sead::Vector3f mTimer4c{};
    ActorLinkSlot mPendingLink{};
    u8 mPad7c[0xc]{};
    u8 mSourceLink88[0xc]{};
    sead::Vector3f mTargetOffset94{};
    u8 mPadA0[0xc]{};
    sead::Vector3f mTargetPosAc{};
    be<u32> mFieldB8{};
    be<u32> mMoveModeBc{};
    u8 mPadC0[0x8]{};
    ActorLinkSlot mLinkC8{};
    u8 mPadEc[0xa8]{};
    u8 mActiveLink194[0xc]{};
    be<u32> mSub1a0{};
    u8 mPad1a4[0xc]{};
    be<f32> mField1b0{};
    u8 mFlag1b4{};
    u8 mPad1b5[3]{};
    BOTW_PAD(0x1b8, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mParam24, 0x24);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mParam30, 0x30);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mActorName34, 0x34);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub3c, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mStateFlags, 0x48);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mTimer4c, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mPendingLink, 0x58);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSourceLink88, 0x88);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mTargetOffset94, 0x94);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mTargetPosAc, 0xac);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mFieldB8, 0xb8);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mMoveModeBc, 0xbc);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLinkC8, 0xc8);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mActiveLink194, 0x194);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub1a0, 0x1a0);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField1b0, 0x1b0);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mFlag1b4, 0x1b4);
    }
};
BOTW_CHECK_SIZE(PriestBossIronBallRoot, 0x1c8);

} // namespace uking::ai
