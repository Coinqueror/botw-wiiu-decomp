// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "container/seadBuffer.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameterIO.h"

namespace ksys::res {

class BoneControl {
  public:
    struct EyeSet {
        agl::utl::ParameterObj mObj;
        agl::utl::Parameter<sead::SafeString> mBoneName;
        agl::utl::Parameter<bool> mIsControlTexture;
        agl::utl::Parameter<sead::SafeString> mMaterialName;
        agl::utl::Parameter<sead::SafeString> mForwardBoneName;
        agl::utl::Parameter<s32> mForwardAxis;
        agl::utl::Parameter<s32> mAxisLR;
        agl::utl::Parameter<s32> mAxisUD;
        agl::utl::Parameter<f32> mLTransLimit;
        agl::utl::Parameter<f32> mRTransLimit;
        agl::utl::Parameter<f32> mDTransLimit;
        agl::utl::Parameter<f32> mUTransLimit;
        agl::utl::Parameter<bool> mIsCorrectForward;
        agl::utl::Parameter<s32> mAxisCorrect;
        agl::utl::Parameter<f32> mCorrectRot;
        agl::utl::Parameter<f32> mLRotLimit;
        agl::utl::Parameter<f32> mRRotLimit;
        agl::utl::Parameter<f32> mDRotLimit;
        agl::utl::Parameter<f32> mURotLimit;
        agl::utl::Parameter<sead::Vector3f> mOffset;
    };
    BOTW_CHECK_SIZE(EyeSet, 0x160);
    BOTW_CHECK_OFFSET(EyeSet, mBoneName, 0x01c);
    BOTW_CHECK_OFFSET(EyeSet, mIsControlTexture, 0x030);
    BOTW_CHECK_OFFSET(EyeSet, mMaterialName, 0x040);
    BOTW_CHECK_OFFSET(EyeSet, mForwardBoneName, 0x054);
    BOTW_CHECK_OFFSET(EyeSet, mForwardAxis, 0x068);
    BOTW_CHECK_OFFSET(EyeSet, mOffset, 0x148);

    struct SpineNode {
        agl::utl::ParameterObj mObj;
        agl::utl::Parameter<sead::SafeString> mBoneName;
        agl::utl::Parameter<bool> mIsRotWorldAxis;
        agl::utl::Parameter<s32> mAxisLR;
        agl::utl::Parameter<s32> mAxisUD;
        agl::utl::Parameter<f32> mLLimit;
        agl::utl::Parameter<f32> mRLimit;
        agl::utl::Parameter<f32> mDLimit;
        agl::utl::Parameter<f32> mULimit;
        agl::utl::Parameter<f32> mLBattleLimit;
        agl::utl::Parameter<f32> mRBattleLimit;
        agl::utl::Parameter<f32> mDBattleLimit;
        agl::utl::Parameter<f32> mUBattleLimit;
        agl::utl::Parameter<bool> mIsEnableCorrect;
        agl::utl::Parameter<s32> mAxisCorrect;
        agl::utl::Parameter<f32> mLCorrect;
        agl::utl::Parameter<f32> mRCorrect;
        agl::utl::Parameter<f32> mLBattleCorrect;
        agl::utl::Parameter<f32> mRBattleCorrect;
        agl::utl::Parameter<f32> mMinRotPerFrame;
        agl::utl::Parameter<f32> mMaxRotPerFrame;
    };
    BOTW_CHECK_SIZE(SpineNode, 0x160);
    BOTW_CHECK_OFFSET(SpineNode, mBoneName, 0x01c);
    BOTW_CHECK_OFFSET(SpineNode, mIsEnableCorrect, 0x0e0);
    BOTW_CHECK_OFFSET(SpineNode, mRBattleCorrect, 0x130);
    BOTW_CHECK_OFFSET(SpineNode, mMinRotPerFrame, 0x140);
    BOTW_CHECK_OFFSET(SpineNode, mMaxRotPerFrame, 0x150);

    struct BoneGroup {
        agl::utl::ParameterList mList;
        agl::utl::ParameterObj mParamObj;
        agl::utl::ParameterObj mBonesObj;
        agl::utl::Parameter<sead::SafeString> mGroupName;
        sead::Buffer<agl::utl::Parameter<sead::SafeString>> mBones;
    };
    BOTW_CHECK_SIZE(BoneGroup, 0x78);
    BOTW_CHECK_OFFSET(BoneGroup, mParamObj, 0x024);
    BOTW_CHECK_OFFSET(BoneGroup, mBonesObj, 0x040);
    BOTW_CHECK_OFFSET(BoneGroup, mGroupName, 0x05c);
    BOTW_CHECK_OFFSET(BoneGroup, mBones, 0x070);

    bool parse_(u8* data, u32 size, void* parent_heap);

    BOTW_PAD(0x000, 0x020);
    gptr<const void> mVtable;
    BOTW_PAD(0x024, 0x21c);

    agl::utl::ParameterObj mWholeObj;
    agl::utl::Parameter<bool> mIsFaceCtrlInvalid;
    agl::utl::Parameter<f32> mNeckAndEyeRatio;

    agl::utl::ParameterObj mSpineObj;
    BOTW_PAD(0x298, 0x024);
    agl::utl::Parameter<bool> mIsInvalid;
    agl::utl::Parameter<bool> mIsBasisSelfPosNeckLR;
    agl::utl::Parameter<bool> mIsBasisSelfPosNeckUD;
    agl::utl::Parameter<bool> mIsBattleNeckRecalcUD;
    agl::utl::Parameter<bool> mSpineDisableBaseDirAlongXZ;
    agl::utl::Parameter<f32> mSpineRotRate;
    agl::utl::Parameter<f32> mSpineRetRotRate;
    agl::utl::Parameter<sead::SafeString> mSpineNeckBaseBone;
    agl::utl::Parameter<sead::Vector3f> mNeckPosOffset;
    agl::utl::Parameter<s32> mSpineNeckNodeNum;
    agl::utl::Parameter<s32> mSpineNodeNum;
    sead::Buffer<SpineNode> mSpineNodes;

    agl::utl::ParameterObj mEyeBallObj;
    agl::utl::Parameter<bool> mIsEyeBallCtrlInvalid;
    agl::utl::Parameter<bool> mIsEyeBallRotWorldAxis;
    agl::utl::Parameter<sead::SafeString> mEyeBallSRTName;
    agl::utl::Parameter<f32> mEyeRotRateLR;
    agl::utl::Parameter<f32> mEyeRotRateUD;
    agl::utl::Parameter<f32> mEyeMinRotPerFrame;
    agl::utl::Parameter<f32> mEyeMaxRotPerFrame;
    agl::utl::Parameter<s32> mEyeSetNum;
    BOTW_PAD(0x420, 0x024);
    sead::Buffer<EyeSet> mEyeSets;

    agl::utl::ParameterObj mFootIkObj;
    agl::utl::Parameter<bool> mIsInvalidFt;
    agl::utl::Parameter<s32> mCalculateTypeFt;
    agl::utl::Parameter<f32> mAnkleOffsetYFt;
    agl::utl::Parameter<f32> mAnkleOffsetAngleDegFt;
    agl::utl::Parameter<f32> mAnkleAngleLimitUpDegFt;
    agl::utl::Parameter<f32> mAnkleAngleLimitDownDegFt;
    agl::utl::Parameter<f32> mAnkleHeightLimitRateFt;
    agl::utl::Parameter<f32> mWaistDownRateFt;
    agl::utl::Parameter<f32> mKneeRotateAngleMinDegFt;
    agl::utl::Parameter<f32> mKneeRotateAngleMaxDegFt;
    agl::utl::Parameter<bool> mEnableLimitThighAngleFt;
    agl::utl::Parameter<f32> mThighRotateAngleMinDegFt;
    agl::utl::Parameter<f32> mThighRotateAngleMaxDegFt;

    agl::utl::ParameterList mBoneGroupsList;
    sead::Buffer<BoneGroup> mBoneGroups;
};

BOTW_CHECK_OFFSET(BoneControl, mVtable, 0x020);
BOTW_CHECK_OFFSET(BoneControl, mWholeObj, 0x240);
BOTW_CHECK_OFFSET(BoneControl, mIsFaceCtrlInvalid, 0x25c);
BOTW_CHECK_OFFSET(BoneControl, mNeckAndEyeRatio, 0x26c);
BOTW_CHECK_OFFSET(BoneControl, mSpineObj, 0x27c);
BOTW_CHECK_OFFSET(BoneControl, mIsInvalid, 0x2bc);
BOTW_CHECK_OFFSET(BoneControl, mSpineNeckNodeNum, 0x358);
BOTW_CHECK_OFFSET(BoneControl, mSpineNodeNum, 0x368);
BOTW_CHECK_OFFSET(BoneControl, mSpineNodes, 0x378);
BOTW_CHECK_OFFSET(BoneControl, mEyeBallObj, 0x380);
BOTW_CHECK_OFFSET(BoneControl, mEyeSetNum, 0x410);
BOTW_CHECK_OFFSET(BoneControl, mEyeSets, 0x444);
BOTW_CHECK_OFFSET(BoneControl, mFootIkObj, 0x44c);
BOTW_CHECK_OFFSET(BoneControl, mIsInvalidFt, 0x468);
BOTW_CHECK_OFFSET(BoneControl, mThighRotateAngleMaxDegFt, 0x528);
BOTW_CHECK_OFFSET(BoneControl, mBoneGroupsList, 0x538);
BOTW_CHECK_OFFSET(BoneControl, mBoneGroups, 0x55c);

} // namespace ksys::res
