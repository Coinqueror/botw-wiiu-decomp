// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "container/seadBuffer.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameterIO.h"

namespace ksys::res {

class AIProgram {
  public:
    static constexpr u32 kFindSInstParam = 0x03774d3cu;

    using ParamBuffer = sead::Buffer<gptr<agl::utl::ParameterBase>>;

    struct Definition {
        agl::utl::ParameterList mList;
        gptr<const char> mClassName;
        gptr<const char> mName;
        ParamBuffer mSInstParams;
        agl::utl::ParameterObj mSInstObj;
    };
    BOTW_CHECK_SIZE(Definition, 0x50);
    BOTW_CHECK_OFFSET(Definition, mClassName, 0x24);
    BOTW_CHECK_OFFSET(Definition, mName, 0x28);
    BOTW_CHECK_OFFSET(Definition, mSInstParams, 0x2c);
    BOTW_CHECK_OFFSET(Definition, mSInstObj, 0x34);

    struct AIActionDef : Definition {
        gptr<const char> mGroupName;
        sead::Buffer<be<u16>> mChildIndices;
        sead::Buffer<u8> mBehaviorIndices;
        be<u16> mTriggerAction;
        be<u16> mDynamicParamChild;
    };
    BOTW_CHECK_SIZE(AIActionDef, 0x68);
    BOTW_CHECK_OFFSET(AIActionDef, mGroupName, 0x50);
    BOTW_CHECK_OFFSET(AIActionDef, mChildIndices, 0x54);
    BOTW_CHECK_OFFSET(AIActionDef, mBehaviorIndices, 0x5c);
    BOTW_CHECK_OFFSET(AIActionDef, mTriggerAction, 0x64);
    BOTW_CHECK_OFFSET(AIActionDef, mDynamicParamChild, 0x66);

    struct BehaviorDef : Definition {
        be<s16> mCalcTiming;
        be<s16> mNoStop;
    };
    BOTW_CHECK_SIZE(BehaviorDef, 0x54);
    BOTW_CHECK_OFFSET(BehaviorDef, mCalcTiming, 0x50);
    BOTW_CHECK_OFFSET(BehaviorDef, mNoStop, 0x52);

    const sead::Buffer<AIActionDef>& getActionsOrAIs(act::ai::ActionType type) const;
    const sead::Buffer<BehaviorDef>& getBehaviors() const { return mBehaviors; }
    const sead::Buffer<u8>& getDemoBehaviorIndices() const { return mDemoBehaviorIndices; }

    const AIActionDef& getAction(act::ai::ActionType type, s32 index) const;

    agl::utl::ParameterBase* findSInstParam(const ParamBuffer& params,
                                            const sead::SafeString& param_name) const {
        return botw::abi::call<agl::utl::ParameterBase*>(kFindSInstParam, this, &params,
                                                         &param_name);
    }

    bool getSInstParam(gptr<const char>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(sead::SafeString* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const be<s32>>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const be<f32>>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const sead::Vector3f>* value, const Definition& def,
                       const sead::SafeString& param_name) const;
    bool getSInstParam(gptr<const be<bool>>* value, const Definition& def,
                       const sead::SafeString& param_name) const;

    bool parseDefParams(Definition* def, const void* defs_buf, void* heap,
                        const agl::utl::ResParameterList* res_list, be<u16>* out_a, be<u16>* out_b);
    bool parseAIActions(sead::Buffer<AIActionDef>* defs, void* heap,
                        agl::utl::IParameterList* param_list,
                        const agl::utl::ResParameterList* res_list, const char* name);
    bool parseBehaviors(void* heap, const agl::utl::ResParameterList* res_list);
    bool parseQueries(void* heap, const agl::utl::ResParameterList* res_list);
    bool parse_(u8* data, u32 size, void* parent_heap);

  private:
    template <typename T>
    bool getSInstParamImpl(gptr<const T>* value, const Definition& def,
                           const sead::SafeString& param_name, agl::utl::ParameterType type,
                           const T* default_value) const;

  public:
    BOTW_PAD(0x000, 0x020);
    gptr<const void> mVtable;
    BOTW_PAD(0x024, 0x21c);
    gptr<void> mHeap;
    BOTW_PAD(0x244, 0x008);
    sead::Buffer<AIActionDef> mAIs;
    sead::Buffer<AIActionDef> mActions;
    sead::Buffer<BehaviorDef> mBehaviors;
    sead::Buffer<Definition> mQueries;
    agl::utl::ParameterList mAIsList;
    agl::utl::ParameterList mActionsList;
    agl::utl::ParameterList mBehaviorsList;
    agl::utl::ParameterList mQueriesList;
    sead::Buffer<be<u16>> mDemoAIActionIndices;
    sead::Buffer<u8> mDemoBehaviorIndices;
};
BOTW_CHECK_OFFSET(AIProgram, mVtable, 0x020);
BOTW_CHECK_OFFSET(AIProgram, mHeap, 0x240);
BOTW_CHECK_OFFSET(AIProgram, mAIs, 0x24c);
BOTW_CHECK_OFFSET(AIProgram, mActions, 0x254);
BOTW_CHECK_OFFSET(AIProgram, mBehaviors, 0x25c);
BOTW_CHECK_OFFSET(AIProgram, mQueries, 0x264);
BOTW_CHECK_OFFSET(AIProgram, mAIsList, 0x26c);
BOTW_CHECK_OFFSET(AIProgram, mActionsList, 0x290);
BOTW_CHECK_OFFSET(AIProgram, mBehaviorsList, 0x2b4);
BOTW_CHECK_OFFSET(AIProgram, mQueriesList, 0x2d8);
BOTW_CHECK_OFFSET(AIProgram, mDemoAIActionIndices, 0x2fc);
BOTW_CHECK_OFFSET(AIProgram, mDemoBehaviorIndices, 0x304);

} // namespace ksys::res
