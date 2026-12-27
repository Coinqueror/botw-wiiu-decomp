// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceModelList.h"
#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"
#include "botw/globals.h"

namespace ksys::res {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kParamStrVtable = 0x10318380u;
#endif
static constexpr u32 kParamS32Vtable = 0x10318140u;
static constexpr u32 kParamBoolVtable = 0x103180b0u;
static constexpr u32 kParamObjVtable = 0x10318410u;
static constexpr u32 kParamListVtable = 0x10318458u;
#if BOTW_GUEST_LAYOUT
static constexpr u32 kSafeStrVtable = 0x10317f08u;
static constexpr u32 kFormatFixedStr32Vtable = 0x10317f38u;

static constexpr u32 kFormatFixedStr128Ctor = 0x0377e920u;
static constexpr u32 kFormatFixedStr128Dtor = 0x0377e718u;
static constexpr u32 kFormatFixedStr32Ctor = 0x0377eaacu;
static constexpr u32 kSafeStrCtor = 0x0377e834u;
static constexpr u32 kSafeStrDtor = 0x0377e884u;
static constexpr u32 kInitCursorOffsetParam = 0x0377e8acu;
static constexpr u32 kGetResParamCStr = 0x0371b920u;
static constexpr u32 kGetResParamVec3 = 0x0371b9d0u;
#endif

static constexpr u32 kGlobalModelDataName = 0x10559754u;
static constexpr u32 kGlobalUnitName = 0x1055975cu;
static constexpr u32 kGlobalAnmTargetName = 0x10559764u;
static constexpr u32 kGlobalTreeName = 0x1055976cu;
#if BOTW_GUEST_LAYOUT
static constexpr u32 kGlobalLocatorTypes = 0x1055974cu;
static constexpr u32 kGlobalDefaultBaseScale = 0x10549e00u;
static constexpr u32 kGlobalZeroVec3 = 0x10549dd0u;
#endif
static constexpr u32 kSafeStrAssignOp = 0x030b0cb8u;

inline void constructParamStr(agl::utl::Parameter<sead::SafeString>* param, const char* empty) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, param);
    param->mVtable = gptr<const void>::from_raw(kParamStrVtable);
    param->mValue.mStringTop = empty;
    param->mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    (void)param;
    (void)empty;
#endif
}

template <typename T> inline void constructParamScalar(agl::utl::Parameter<T>* param, u32 vtbl) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, param);
    param->mVtable = gptr<const void>::from_raw(vtbl);
#else
    (void)param;
    (void)vtbl;
#endif
}

inline void constructModelData(ModelList::ModelData* md, const char* empty) {
    constructParamStr(&md->mFolder, empty);
    detail::constructParamObjWithVtable(&md->mBaseObj, kParamObjVtable);
    md->mUnits.mSize = 0;
    md->mUnits.mBuffer = nullptr;
    detail::constructParamListWithVtable(&md->mUnitsList, kParamListVtable);
    detail::constructParamListWithVtable(&md->mList, kParamListVtable);
}

inline void constructUnit(ModelList::Unit* unit, const char* empty) {
    constructParamStr(&unit->mUnitName, empty);
    constructParamStr(&unit->mBindBone, empty);
    detail::constructParamObjWithVtable(&unit->mObj, kParamObjVtable);
}

inline void constructAnmTarget(ModelList::AnmTarget* target) {
    constructParamScalar(&target->mNumASSlot, kParamS32Vtable);
    constructParamScalar(&target->mIsParticalEnable, kParamBoolVtable);
    constructParamScalar(&target->mTargetType, kParamS32Vtable);
    detail::constructParamObjWithVtable(&target->mBaseObj, kParamObjVtable);
    target->mTrees.mSize = 0;
    target->mTrees.mBuffer = nullptr;
    detail::constructParamListWithVtable(&target->mTreesList, kParamListVtable);
    detail::constructParamListWithVtable(&target->mList, kParamListVtable);
}

inline void constructAnmTree(ModelList::AnmTree* tree, const char* empty) {
    constructParamStr(&tree->mBone, empty);
    constructParamScalar(&tree->mBindFlg, kParamS32Vtable);
    constructParamScalar(&tree->mRecursible, kParamBoolVtable);
    detail::constructParamObjWithVtable(&tree->mObj, kParamObjVtable);
}

inline void initStrParam(agl::utl::Parameter<sead::SafeString>* param, const char* val,
                         const char* name, const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, "", meta, obj);
    botw::GuestLocal<sead::SafeString> ss_val(val);
    botw::abi::call<void>(kSafeStrAssignOp, &param->mValue, ss_val.ptr());
}

#if BOTW_GUEST_LAYOUT
inline void initF32Param(agl::utl::Parameter<f32>* param, f32 val, const char* name,
                         const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, "", meta, obj);
    param->mValue = val;
}
#endif

inline void initBoolParam(agl::utl::Parameter<bool>* param, bool val, const char* name,
                          const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, "", meta, obj);
    param->mValue = val;
}

inline void initS32Param(agl::utl::Parameter<s32>* param, s32 val, const char* name,
                         const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, "", meta, obj);
    param->mValue = val;
}

#if BOTW_GUEST_LAYOUT
inline void initVec3Param(agl::utl::Parameter<sead::Vector3f>* param, const sead::Vector3f& val,
                          const char* name, const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, "", meta, obj);
    param->mValue.x = static_cast<f32>(val.x);
    param->mValue.y = static_cast<f32>(val.y);
    param->mValue.z = static_cast<f32>(val.z);
}

inline void initColor4fParam(agl::utl::Parameter<sead::Color4f>* param, f32 c, const char* name,
                             const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, "", meta, obj);
    param->mValue.r = c;
    param->mValue.g = c;
    param->mValue.b = c;
    param->mValue.a = c;
}
#endif

inline void buildIndexedPrefix(sead::FixedSafeString<32>* out, u32 global_name_addr,
                               const char* underscore) {
#if BOTW_GUEST_LAYOUT
    detail::initFixedString32(out, kSafeStrVtable);
    auto* global_name = botw::guest_to_host<sead::SafeString>(global_name_addr);
    detail::bufferedStrCopy(out, global_name);
    botw::GuestLocal<sead::SafeString> ss_under(sead::SafeString::NoInitTag{});
    detail::initSafeString(ss_under.ptr(), underscore, sead::SafeString::kWiiUVtable);
    out->mVtable = gptr<const void>::from_raw(kFormatFixedStr32Vtable);
    detail::bufferedStrAppend(out, ss_under.ptr());
#else
    (void)out;
    (void)global_name_addr;
    (void)underscore;
#endif
}

inline agl::utl::ResParameterListData* getSubList(const agl::utl::ResParameterListData* parent,
                                                  s32 index) {
#if BOTW_GUEST_LAYOUT
    const u32 parent_addr = botw::host_to_guest(parent);
    const u32 lists_off = static_cast<u32>(*botw::guest_to_host<be<u16>>(parent_addr + 0x06u)) << 2;
    const u32 addr = parent_addr + lists_off + static_cast<u32>(index) * 12u;
    return addr ? botw::guest_to_host<agl::utl::ResParameterListData>(addr) : nullptr;
#else
    return reinterpret_cast<agl::utl::ResParameterListData*>(
        const_cast<u8*>(reinterpret_cast<const u8*>(parent) + parent->getListsOffset() +
                        static_cast<u32>(index) * 12u));
#endif
}

} // namespace

bool ModelList::parseModelData(const agl::utl::ResParameterList* res_list, void* heap) {
    const agl::utl::ResParameterListData* data = res_list->ptr();
    s32 count = static_cast<s32>(data->getNumLists());
    if (count > 1)
        count = 1;
    if (count <= 0)
        return false;

    void* resolved_heap = detail::resolveHeap(heap);
    auto* buf = static_cast<ModelData*>(
        detail::heapAlloc(resolved_heap, static_cast<u32>(count) * sizeof(ModelData), 4));
    if (!buf)
        return false;

    const char* empty = detail::rodataStr<0x10263a00u>("");
    for (s32 i = 0; i < count; ++i) {
        constructModelData(&buf[i], empty);
    }
    mModelData.mSize = count;
    mModelData.mBuffer = buf;

    botw::GuestLocal<sead::FixedSafeString<32>> elem_name(sead::SafeString::NoInitTag{});
    buildIndexedPrefix(elem_name.ptr(), kGlobalModelDataName, detail::rodataStr<0x10318510u>("_"));
    const s32 base_len = detail::safeStrLen(elem_name.ptr());

    const char* fmt = detail::rodataStr<0x10318513u>("%d");
    const char* meta_str = detail::rodataStr<0x10318512u>("");
    const char* folder_key = detail::rodataStr<0x10318518u>("Folder");
    const char* base_key = detail::rodataStr<0x10318520u>("Base");
    const char* unit_name_key = detail::rodataStr<0x10318528u>("UnitName");
    const char* bind_bone_key = detail::rodataStr<0x10318534u>("BindBone");
#if BOTW_GUEST_LAYOUT
    auto* unit_list_name = botw::guest_to_host<sead::SafeString>(kGlobalUnitName);
#else
    botw::GuestLocal<sead::SafeString> unit_list_local("Unit");
    auto* unit_list_name = unit_list_local.ptr();
#endif

    for (s32 i = 0; i < count; ++i) {
        ModelData& md = mModelData.mBuffer[i];
        detail::bufferedStrTrim(elem_name.ptr(), base_len);
        detail::bufferedStrAppendIndex(elem_name.ptr(), fmt, i);

        initStrParam(&md.mFolder, meta_str, folder_key, meta_str, &md.mBaseObj);
        detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(&md.mList), &md.mBaseObj,
                              *botw::GuestLocal<sead::SafeString>(base_key));

        struct ResListSlot {
            agl::utl::ResParameterList list;
            be<u32> zero{0};
            explicit ResListSlot(agl::utl::ResParameterListData* p) : list(p) {}
        };
        botw::GuestLocal<ResListSlot> elem_list(getSubList(data, i));
        const agl::utl::ResParameterListData* unit_res =
            detail::searchResList(elem_list->list, *unit_list_name);
        if (unit_res) {
            s32 unit_count = unit_res->getNumObjects();
            if (unit_count > 8)
                unit_count = 8;
            if (unit_count > 0) {
                void* unit_heap = detail::resolveHeap(heap);
                auto* unit_buf = static_cast<Unit*>(
                    detail::heapAlloc(unit_heap, static_cast<u32>(unit_count) * sizeof(Unit), 4));
                if (!unit_buf)
                    return false;

                for (s32 j = 0; j < unit_count; ++j) {
                    constructUnit(&unit_buf[j], empty);
                }
                md.mUnits.mSize = unit_count;
                md.mUnits.mBuffer = unit_buf;

                botw::GuestLocal<sead::FixedSafeString<32>> unit_name(
                    sead::SafeString::NoInitTag{});
                buildIndexedPrefix(unit_name.ptr(), kGlobalUnitName,
                                   detail::rodataStr<0x10318510u>("_"));
                const s32 unit_base_len = detail::safeStrLen(unit_name.ptr());

                for (s32 j = 0; j < unit_count; ++j) {
                    Unit& unit = md.mUnits.mBuffer[j];
                    detail::bufferedStrTrim(unit_name.ptr(), unit_base_len);
                    detail::bufferedStrAppendIndex(unit_name.ptr(), fmt, j);
                    initStrParam(&unit.mUnitName, meta_str, unit_name_key, meta_str, &unit.mObj);
                    initStrParam(&unit.mBindBone, meta_str, bind_bone_key, meta_str, &unit.mObj);
                    detail::addObjVirtual(&md.mUnitsList, &unit.mObj, *unit_name);
                }
            }
        }

        detail::addListVirtual(&md.mList, &md.mUnitsList, *unit_list_name);
        detail::addListVirtual(&mModelDataList, &md.mList, *elem_name);
    }

    return true;
}

bool ModelList::parseAnmTarget(const agl::utl::ResParameterList* res_list, void* heap) {
    const agl::utl::ResParameterListData* data = res_list->ptr();
    s32 count = static_cast<s32>(data->getNumLists());
    if (count > 8)
        count = 8;
    if (count <= 0)
        return false;

    void* resolved_heap = detail::resolveHeap(heap);
    auto* buf = static_cast<AnmTarget*>(
        detail::heapAlloc(resolved_heap, static_cast<u32>(count) * sizeof(AnmTarget), 4));
    if (!buf)
        return false;

    for (s32 i = 0; i < count; ++i) {
        constructAnmTarget(&buf[i]);
    }
    mAnmTargets.mSize = count;
    mAnmTargets.mBuffer = buf;

    const char* empty = detail::rodataStr<0x10263a00u>("");
    botw::GuestLocal<sead::FixedSafeString<32>> elem_name(sead::SafeString::NoInitTag{});
    buildIndexedPrefix(elem_name.ptr(), kGlobalAnmTargetName, detail::rodataStr<0x10318548u>("_"));
    const s32 base_len = detail::safeStrLen(elem_name.ptr());

    const char* fmt = detail::rodataStr<0x1031854bu>("%d");
    const char* meta_str = detail::rodataStr<0x1031854au>("");
    const char* num_slot_key = detail::rodataStr<0x10318560u>("NumASSlot");
    const char* particle_key = detail::rodataStr<0x1031856cu>("IsParticalEnable");
    const char* target_type_key = detail::rodataStr<0x10318580u>("TargetType");
    const char* base_key = detail::rodataStr<0x10318550u>("Base");
    const char* bone_key = detail::rodataStr<0x10318558u>("Bone");
    const char* bind_flg_key = detail::rodataStr<0x10318540u>("BindFlg");
    const char* recursible_key = detail::rodataStr<0x1031858cu>("Recursible");
#if BOTW_GUEST_LAYOUT
    auto* tree_list_name = botw::guest_to_host<sead::SafeString>(kGlobalTreeName);
#else
    botw::GuestLocal<sead::SafeString> tree_list_local("Tree");
    auto* tree_list_name = tree_list_local.ptr();
#endif

    for (s32 i = 0; i < count; ++i) {
        AnmTarget& target = mAnmTargets.mBuffer[i];
        detail::bufferedStrTrim(elem_name.ptr(), base_len);
        detail::bufferedStrAppendIndex(elem_name.ptr(), fmt, i);

        initS32Param(&target.mNumASSlot, 0, num_slot_key, meta_str, &target.mBaseObj);
        initBoolParam(&target.mIsParticalEnable, false, particle_key, meta_str, &target.mBaseObj);
        initS32Param(&target.mTargetType, 0, target_type_key, meta_str, &target.mBaseObj);
        detail::addObjVirtual(&target.mList, &target.mBaseObj,
                              *botw::GuestLocal<sead::SafeString>(base_key));

        struct ResListSlot {
            agl::utl::ResParameterList list;
            be<u32> zero{0};
            explicit ResListSlot(agl::utl::ResParameterListData* p) : list(p) {}
        };
        botw::GuestLocal<ResListSlot> elem_list(getSubList(res_list->ptr(), i));
        const agl::utl::ResParameterListData* tree_res =
            detail::searchResList(elem_list->list, *tree_list_name);
        if (tree_res) {
            const s32 tree_count = tree_res->getNumObjects();
            if (tree_count > 0) {
                void* tree_heap = detail::resolveHeap(heap);
                auto* tree_buf = static_cast<AnmTree*>(detail::heapAlloc(
                    tree_heap, static_cast<u32>(tree_count) * sizeof(AnmTree), 4));
                if (!tree_buf)
                    return false;

                for (s32 j = 0; j < tree_count; ++j) {
                    constructAnmTree(&tree_buf[j], empty);
                }
                target.mTrees.mSize = tree_count;
                target.mTrees.mBuffer = tree_buf;

                botw::GuestLocal<sead::FixedSafeString<32>> tree_name(
                    sead::SafeString::NoInitTag{});
                buildIndexedPrefix(tree_name.ptr(), kGlobalTreeName,
                                   detail::rodataStr<0x10318548u>("_"));
                const s32 tree_base_len = detail::safeStrLen(tree_name.ptr());

                for (s32 j = 0; j < tree_count; ++j) {
                    AnmTree& tree = target.mTrees.mBuffer[j];
                    detail::bufferedStrTrim(tree_name.ptr(), tree_base_len);
                    detail::bufferedStrAppendIndex(tree_name.ptr(), fmt, j);
                    initStrParam(&tree.mBone, meta_str, bone_key, meta_str, &tree.mObj);
                    initS32Param(&tree.mBindFlg, 0, bind_flg_key, meta_str, &tree.mObj);
                    initBoolParam(&tree.mRecursible, true, recursible_key, meta_str, &tree.mObj);
                    detail::addObjVirtual(&target.mTreesList, &tree.mObj, *tree_name);
                }
            }
        }

        detail::addListVirtual(&target.mList, &target.mTreesList, *tree_list_name);
        detail::addListVirtual(&mAnmTargetList, &target.mList, *elem_name);
    }

    return true;
}

bool ModelList::parse_(u8* data, u32 size, void* parent_heap) {
    (void)size;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(), data);
    const u32 arc_data = archive->mData.raw();
    const u32 root_off = *botw::guest_to_host<be<u32>>(arc_data + 0x14u);
    botw::GuestLocal<agl::utl::ResParameterList> root(
        botw::guest_to_host<agl::utl::ResParameterListData>(arc_data + root_off + 0x30u));

    auto* md_name = botw::guest_to_host<sead::SafeString>(kGlobalModelDataName);
    botw::GuestLocal<agl::utl::ResParameterList> md_res(detail::searchResList(*root, *md_name));
    if (md_res->ptr() && md_res->ptr()->getNumLists() > 0 &&
        !parseModelData(md_res.ptr(), parent_heap)) {
        return false;
    }
    detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mModelDataList,
                           *md_name);

    auto* at_name = botw::guest_to_host<sead::SafeString>(kGlobalAnmTargetName);
    botw::GuestLocal<agl::utl::ResParameterList> at_res(detail::searchResList(*root, *at_name));
    if (at_res->ptr() && at_res->ptr()->getNumLists() > 0 &&
        !parseAnmTarget(at_res.ptr(), parent_heap)) {
        return false;
    }
    detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mAnmTargetList,
                           *at_name);

    const char* meta_empty = detail::rodataStr<0x103185a0u>("");
    const char* meta_col_a = detail::rodataStr<0x10317ec3u>("");
    const char* meta_vec = detail::rodataStr<0x10317ec4u>("");
    const char* meta_str = detail::rodataStr<0x10317ec0u>("");
    const char* meta_f32 = detail::rodataStr<0x10317ec1u>("");
    const char* meta_bool = detail::rodataStr<0x10317ec2u>("");
    const char* meta_dist = detail::rodataStr<0x10317ec5u>("");

    const auto& def_scale = *botw::global_ptr_at<const sead::Vector3f, kGlobalDefaultBaseScale>();
    const auto& zero_vec = *botw::global_ptr_at<const sead::Vector3f, kGlobalZeroVec3>();

    initColor4fParam(&mAddColor, 0.0f, detail::rodataStr<0x103186ccu>("AddColor"), meta_col_a,
                     &mControllerInfoObj);
    initColor4fParam(&mMulColor, 1.0f, detail::rodataStr<0x103186d8u>("MulColor"), meta_col_a,
                     &mControllerInfoObj);
    initVec3Param(&mBaseScale, def_scale, detail::rodataStr<0x1031861cu>("BaseScale"), meta_vec,
                  &mControllerInfoObj);
    initStrParam(&mVariationMatAnim, meta_empty, detail::rodataStr<0x103186e4u>("VariationMatAnim"),
                 meta_str, &mControllerInfoObj);
    initF32Param(&mVariationMatAnimFrame, 0.0f,
                 detail::rodataStr<0x10318628u>("VariationMatAnimFrame"), meta_f32,
                 &mControllerInfoObj);
    initStrParam(&mVariationShaderAnim, meta_empty,
                 detail::rodataStr<0x103185e4u>("VariationShaderAnim"), meta_str,
                 &mControllerInfoObj);
    initF32Param(&mVariationShaderAnimFrame, 0.0f,
                 detail::rodataStr<0x103186f8u>("VariationShaderAnimFrame"), meta_f32,
                 &mControllerInfoObj);
    initStrParam(&mCalcAABBASKey, detail::rodataStr<0x103185a4u>("Wait"),
                 detail::rodataStr<0x10318640u>("CalcAABBASKey"), meta_str, &mControllerInfoObj);

    botw::GuestLocal<sead::FixedSafeString<128>> ctrl_name(sead::SafeString::NoInitTag{});
    botw::abi::call<void>(kFormatFixedStr128Ctor, ctrl_name.ptr(),
                          detail::rodataStr<0x10318714u>("ControllerInfo"));
    detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mControllerInfoObj,
                          *ctrl_name);

    initBoolParam(&mIsEnableAttention, false, detail::rodataStr<0x10318650u>("IsEnableAttention"),
                  meta_bool, &mAttentionObj);
    initStrParam(&mLookAtBone, meta_empty, detail::rodataStr<0x10318724u>("LookAtBone"), meta_str,
                 &mAttentionObj);
    initVec3Param(&mLookAtOffset, zero_vec, detail::rodataStr<0x10318730u>("LookAtOffset"),
                  meta_vec, &mAttentionObj);
    initF32Param(&mCursorOffsetY, 0.0f, detail::rodataStr<0x10318664u>("CursorOffsetY"), meta_dist,
                 &mAttentionObj);
    initF32Param(&mAIInfoOffsetY, 0.0f, detail::rodataStr<0x10318674u>("AIInfoOffsetY"), meta_dist,
                 &mAttentionObj);
    initStrParam(&mCutTargetBone, meta_empty, detail::rodataStr<0x10318684u>("CutTargetBone"),
                 meta_str, &mAttentionObj);
    initVec3Param(&mCutTargetOffset, zero_vec, detail::rodataStr<0x103185acu>("CutTargetOffset"),
                  meta_vec, &mAttentionObj);
    initStrParam(&mGameCameraBone, meta_empty, detail::rodataStr<0x10318740u>("GameCameraBone"),
                 meta_str, &mAttentionObj);
    initVec3Param(&mGameCameraOffset, zero_vec, detail::rodataStr<0x10318750u>("GameCameraOffset"),
                  meta_vec, &mAttentionObj);
    initStrParam(&mBowCameraBone, meta_empty, detail::rodataStr<0x10318694u>("BowCameraBone"),
                 meta_str, &mAttentionObj);
    initVec3Param(&mBowCameraOffset, zero_vec, detail::rodataStr<0x103185bcu>("BowCameraOffset"),
                  meta_vec, &mAttentionObj);
    initStrParam(&mAttackTargetBone, meta_empty, detail::rodataStr<0x10318764u>("AttackTargetBone"),
                 meta_str, &mAttentionObj);
    initVec3Param(&mAttackTargetOffset, zero_vec,
                  detail::rodataStr<0x10318778u>("AttackTargetOffset"), meta_vec, &mAttentionObj);
    initF32Param(&mAttackTargetOffsetBack, 0.0f,
                 detail::rodataStr<0x1031878cu>("AttackTargetOffsetBack"), meta_dist,
                 &mAttentionObj);
    initBoolParam(&mAtObstacleChkUseLookAtPos, true,
                  detail::rodataStr<0x103186a4u>("AtObstacleChkUseLookAtPos"), meta_bool,
                  &mAttentionObj);
    initStrParam(&mAtObstacleChkOffsetBone, meta_empty,
                 detail::rodataStr<0x103185ccu>("AtObstacleChkOffsetBone"), meta_str,
                 &mAttentionObj);
    initVec3Param(&mAtObstacleChkOffset, zero_vec,
                  detail::rodataStr<0x103185f8u>("AtObstacleChkOffset"), meta_vec, &mAttentionObj);
    initStrParam(&mCursorAIInfoBaseBone, meta_empty,
                 detail::rodataStr<0x103187a4u>("CursorAIInfoBaseBone"), meta_str, &mAttentionObj);

    botw::GuestLocal<sead::SafeString> ss_empty(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::NoInitTag{});
    botw::abi::call<void>(kSafeStrDtor, ss_empty.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_meta.ptr(), 2u);
    auto* n_ptr = botw::abi::call<sead::SafeString*>(
        kSafeStrCtor, ss_name.ptr(), detail::rodataStr<0x103187bcu>("CursorAIInfoBaseOffset"), 0u);
    auto* e_ptr = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_empty.ptr(), meta_empty, 0u);
    botw::abi::call<void>(kInitCursorOffsetParam, &mCursorAIInfoBaseOffset, &zero_vec, n_ptr, e_ptr,
                          &mAttentionObj);
    botw::abi::call<void>(kSafeStrDtor, ss_empty.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);

    botw::abi::call<void>(kFormatFixedStr128Ctor, ctrl_name.ptr(),
                          detail::rodataStr<0x103186c0u>("Attention"));
    detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mAttentionObj,
                          *ctrl_name);
    botw::abi::call<void>(kFormatFixedStr128Dtor, ctrl_name.ptr(), 0u);

    if (data) {
        botw::GuestLocal<agl::utl::ResParameterArchive> apply_buf;
        const auto* apply_arc = botw::abi::call<agl::utl::ResParameterArchive*>(
            agl::utl::kResParameterArchiveCtor, apply_buf.ptr(), data);
        botw::GuestLocal<agl::utl::ResParameterArchive> apply_arg(apply_arc->mData);
        const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x54u);
        botw::abi::call<void>(fn, this, apply_arg.ptr());
        mResArchiveData = data;
    }
#else
    (void)data;
    (void)parent_heap;
#endif
    return true;
}

bool ModelList::getLocatorInfo(LocatorInfo* out, u32 type) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(),
                          static_cast<void*>(mResArchiveData));
    const u32 arc_data = archive->mData.raw();
    const u32 root_off = *botw::guest_to_host<be<u32>>(arc_data + 0x14u);
    botw::GuestLocal<agl::utl::ResParameterList> root(
        botw::guest_to_host<agl::utl::ResParameterListData>(arc_data + root_off + 0x30u));

    const char* fmt = detail::rodataStr<0x103187f8u>("Locator_%d");
    const char* type_key = detail::rodataStr<0x103187f0u>("Type");
    const char* empty = detail::rodataStr<0x103187ecu>("");
    auto* types_buf = botw::guest_to_host<sead::Buffer<gptr<const char>>>(kGlobalLocatorTypes);

    botw::GuestLocal<sead::FixedSafeString<32>> loc_name(sead::SafeString::NoInitTag{});
    s32 idx = 0;
    while (true) {
        botw::abi::call<void>(kFormatFixedStr32Ctor, loc_name.ptr(), fmt, idx);
        const agl::utl::ResParameterObjData* obj_data =
            detail::searchResObj(*root, loc_name->cstr());
        if (!obj_data)
            return false;

        botw::GuestLocal<agl::utl::ResParameterObj> obj(
            const_cast<agl::utl::ResParameterObjData*>(obj_data));
        const char* found_type =
            botw::abi::call<const char*>(kGetResParamCStr, this, obj.ptr(), type_key, empty, 0u);
        botw::GuestLocal<sead::SafeString> ss_found(found_type);

        const u32 type_idx = (type < static_cast<u32>(types_buf->mSize)) ? type : 0u;
        botw::GuestLocal<sead::SafeString> ss_expected(types_buf->mBuffer[type_idx]);
        if (ss_found->isEqual(*ss_expected)) {
            const auto& zero_vec = *botw::global_ptr_at<const sead::Vector3f, kGlobalZeroVec3>();
            botw::GuestLocal<sead::Vector3f> value;
            botw::GuestLocal<sead::Vector3f> def_pos(zero_vec);
            botw::abi::call<void>(kGetResParamVec3, value.ptr(), this, obj.ptr(),
                                  detail::rodataStr<0x103187e4u>("Pos"), def_pos.ptr(), 0u);
            out->pos = *value;

            botw::GuestLocal<sead::Vector3f> def_rot(zero_vec);
            botw::abi::call<void>(kGetResParamVec3, value.ptr(), this, obj.ptr(),
                                  detail::rodataStr<0x103187e8u>("Rot"), def_rot.ptr(), 0u);
            out->rot = *value;
            out->type = type;
            return true;
        }
        ++idx;
    }
#else
    (void)out;
    (void)type;
    return false;
#endif
}

BOTW_EXPORT(0x0377afd0, &ModelList::parseModelData);
BOTW_EXPORT(0x0377bc50, &ModelList::parseAnmTarget);
BOTW_EXPORT(0x0377c9b8, &ModelList::parse_);
BOTW_EXPORT(0x0377e370, &ModelList::getLocatorInfo);

} // namespace ksys::res
