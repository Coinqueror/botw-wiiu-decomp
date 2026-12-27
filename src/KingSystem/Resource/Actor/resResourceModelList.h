// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "container/seadBuffer.h"
#include "gfx/seadColor.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameterIO.h"

namespace ksys::res {

class ModelList {
  public:
    struct Unit {
        agl::utl::Parameter<sead::SafeString> mUnitName;
        agl::utl::Parameter<sead::SafeString> mBindBone;
        agl::utl::ParameterObj mObj;
    };
    BOTW_CHECK_SIZE(Unit, 0x44);
    BOTW_CHECK_OFFSET(Unit, mUnitName, 0x00);
    BOTW_CHECK_OFFSET(Unit, mBindBone, 0x14);
    BOTW_CHECK_OFFSET(Unit, mObj, 0x28);

    struct ModelData {
        agl::utl::Parameter<sead::SafeString> mFolder;
        agl::utl::ParameterObj mBaseObj;
        sead::Buffer<Unit> mUnits;
        agl::utl::ParameterList mUnitsList;
        agl::utl::ParameterList mList;
    };
    BOTW_CHECK_SIZE(ModelData, 0x80);
    BOTW_CHECK_OFFSET(ModelData, mFolder, 0x00);
    BOTW_CHECK_OFFSET(ModelData, mBaseObj, 0x14);
    BOTW_CHECK_OFFSET(ModelData, mUnits, 0x30);
    BOTW_CHECK_OFFSET(ModelData, mUnitsList, 0x38);
    BOTW_CHECK_OFFSET(ModelData, mList, 0x5c);

    struct AnmTree {
        agl::utl::Parameter<sead::SafeString> mBone;
        agl::utl::Parameter<s32> mBindFlg;
        agl::utl::Parameter<bool> mRecursible;
        agl::utl::ParameterObj mObj;
    };
    BOTW_CHECK_SIZE(AnmTree, 0x50);
    BOTW_CHECK_OFFSET(AnmTree, mBone, 0x00);
    BOTW_CHECK_OFFSET(AnmTree, mBindFlg, 0x14);
    BOTW_CHECK_OFFSET(AnmTree, mRecursible, 0x24);
    BOTW_CHECK_OFFSET(AnmTree, mObj, 0x34);

    struct AnmTarget {
        agl::utl::Parameter<s32> mNumASSlot;
        agl::utl::Parameter<bool> mIsParticalEnable;
        agl::utl::Parameter<s32> mTargetType;
        agl::utl::ParameterObj mBaseObj;
        sead::Buffer<AnmTree> mTrees;
        agl::utl::ParameterList mTreesList;
        agl::utl::ParameterList mList;
    };
    BOTW_CHECK_SIZE(AnmTarget, 0x9c);
    BOTW_CHECK_OFFSET(AnmTarget, mNumASSlot, 0x00);
    BOTW_CHECK_OFFSET(AnmTarget, mIsParticalEnable, 0x10);
    BOTW_CHECK_OFFSET(AnmTarget, mTargetType, 0x20);
    BOTW_CHECK_OFFSET(AnmTarget, mBaseObj, 0x30);
    BOTW_CHECK_OFFSET(AnmTarget, mTrees, 0x4c);
    BOTW_CHECK_OFFSET(AnmTarget, mTreesList, 0x54);
    BOTW_CHECK_OFFSET(AnmTarget, mList, 0x78);

    struct LocatorInfo {
        be<u32> type;
        sead::Vector3f pos;
        sead::Vector3f rot;
    };
    BOTW_CHECK_SIZE(LocatorInfo, 0x1c);
    BOTW_CHECK_OFFSET(LocatorInfo, type, 0x00);
    BOTW_CHECK_OFFSET(LocatorInfo, pos, 0x04);
    BOTW_CHECK_OFFSET(LocatorInfo, rot, 0x10);

    bool parseModelData(const agl::utl::ResParameterList* res_list, void* heap);
    bool parseAnmTarget(const agl::utl::ResParameterList* res_list, void* heap);
    bool parse_(u8* data, u32 size, void* parent_heap);
    bool getLocatorInfo(LocatorInfo* out, u32 type) const;

    BOTW_PAD(0x000, 0x020);
    gptr<const void> mVtable;
    BOTW_PAD(0x024, 0x21c);

    agl::utl::Parameter<sead::Color4f> mAddColor;
    agl::utl::Parameter<sead::Color4f> mMulColor;
    agl::utl::ParameterObj mControllerInfoObj;
    agl::utl::Parameter<sead::Vector3f> mBaseScale;
    agl::utl::Parameter<sead::SafeString> mVariationMatAnim;
    agl::utl::Parameter<f32> mVariationMatAnimFrame;
    agl::utl::Parameter<sead::SafeString> mVariationShaderAnim;
    agl::utl::Parameter<f32> mVariationShaderAnimFrame;
    agl::utl::Parameter<sead::SafeString> mCalcAABBASKey;

    agl::utl::Parameter<bool> mIsEnableAttention;
    agl::utl::Parameter<sead::SafeString> mLookAtBone;
    agl::utl::Parameter<sead::Vector3f> mLookAtOffset;
    agl::utl::Parameter<f32> mCursorOffsetY;
    agl::utl::Parameter<f32> mAIInfoOffsetY;
    agl::utl::Parameter<sead::SafeString> mCutTargetBone;
    agl::utl::Parameter<sead::Vector3f> mCutTargetOffset;
    agl::utl::Parameter<sead::SafeString> mGameCameraBone;
    agl::utl::Parameter<sead::Vector3f> mGameCameraOffset;
    agl::utl::Parameter<sead::SafeString> mBowCameraBone;
    agl::utl::Parameter<sead::Vector3f> mBowCameraOffset;
    agl::utl::Parameter<sead::SafeString> mAttackTargetBone;
    agl::utl::Parameter<sead::Vector3f> mAttackTargetOffset;
    agl::utl::Parameter<f32> mAttackTargetOffsetBack;
    agl::utl::Parameter<sead::SafeString> mAtObstacleChkOffsetBone;
    agl::utl::Parameter<sead::Vector3f> mAtObstacleChkOffset;
    agl::utl::Parameter<bool> mAtObstacleChkUseLookAtPos;
    agl::utl::Parameter<sead::SafeString> mCursorAIInfoBaseBone;
    agl::utl::Parameter<sead::Vector3f> mCursorAIInfoBaseOffset;
    agl::utl::ParameterObj mAttentionObj;

    gptr<void> mResArchiveData;
    sead::Buffer<ModelData> mModelData;
    agl::utl::ParameterList mModelDataList;
    sead::Buffer<AnmTarget> mAnmTargets;
    agl::utl::ParameterList mAnmTargetList;
};

BOTW_CHECK_OFFSET(ModelList, mVtable, 0x020);
BOTW_CHECK_OFFSET(ModelList, mAddColor, 0x240);
BOTW_CHECK_OFFSET(ModelList, mMulColor, 0x25c);
BOTW_CHECK_OFFSET(ModelList, mControllerInfoObj, 0x278);
BOTW_CHECK_OFFSET(ModelList, mBaseScale, 0x294);
BOTW_CHECK_OFFSET(ModelList, mVariationMatAnim, 0x2ac);
BOTW_CHECK_OFFSET(ModelList, mVariationMatAnimFrame, 0x2c0);
BOTW_CHECK_OFFSET(ModelList, mVariationShaderAnim, 0x2d0);
BOTW_CHECK_OFFSET(ModelList, mVariationShaderAnimFrame, 0x2e4);
BOTW_CHECK_OFFSET(ModelList, mCalcAABBASKey, 0x2f4);
BOTW_CHECK_OFFSET(ModelList, mIsEnableAttention, 0x308);
BOTW_CHECK_OFFSET(ModelList, mLookAtBone, 0x318);
BOTW_CHECK_OFFSET(ModelList, mLookAtOffset, 0x32c);
BOTW_CHECK_OFFSET(ModelList, mCursorOffsetY, 0x344);
BOTW_CHECK_OFFSET(ModelList, mAIInfoOffsetY, 0x354);
BOTW_CHECK_OFFSET(ModelList, mCutTargetBone, 0x364);
BOTW_CHECK_OFFSET(ModelList, mCutTargetOffset, 0x378);
BOTW_CHECK_OFFSET(ModelList, mGameCameraBone, 0x390);
BOTW_CHECK_OFFSET(ModelList, mGameCameraOffset, 0x3a4);
BOTW_CHECK_OFFSET(ModelList, mBowCameraBone, 0x3bc);
BOTW_CHECK_OFFSET(ModelList, mBowCameraOffset, 0x3d0);
BOTW_CHECK_OFFSET(ModelList, mAttackTargetBone, 0x3e8);
BOTW_CHECK_OFFSET(ModelList, mAttackTargetOffset, 0x3fc);
BOTW_CHECK_OFFSET(ModelList, mAttackTargetOffsetBack, 0x414);
BOTW_CHECK_OFFSET(ModelList, mAtObstacleChkOffsetBone, 0x424);
BOTW_CHECK_OFFSET(ModelList, mAtObstacleChkOffset, 0x438);
BOTW_CHECK_OFFSET(ModelList, mAtObstacleChkUseLookAtPos, 0x450);
BOTW_CHECK_OFFSET(ModelList, mCursorAIInfoBaseBone, 0x460);
BOTW_CHECK_OFFSET(ModelList, mCursorAIInfoBaseOffset, 0x474);
BOTW_CHECK_OFFSET(ModelList, mAttentionObj, 0x48c);
BOTW_CHECK_OFFSET(ModelList, mResArchiveData, 0x4a8);
BOTW_CHECK_OFFSET(ModelList, mModelData, 0x4ac);
BOTW_CHECK_OFFSET(ModelList, mModelDataList, 0x4b4);
BOTW_CHECK_OFFSET(ModelList, mAnmTargets, 0x4d8);
BOTW_CHECK_OFFSET(ModelList, mAnmTargetList, 0x4e0);

} // namespace ksys::res
