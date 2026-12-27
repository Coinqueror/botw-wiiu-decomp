// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAIProgram.h"
#include "KingSystem/ActorSystem/actAiClassDef.h"
#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"
#include "botw/globals.h"

namespace ksys::res {

namespace {

using agl::utl::ParameterBase;
using agl::utl::ParameterType;

static constexpr u32 kParamListVtable = 0x103170acu;
static constexpr u32 kParamObjVtable = 0x10317064u;
static constexpr u32 kSafeStrVtable = 0x10316c3cu;
static constexpr u32 kFormatFixedStr32Vtable = 0x10316c6cu;
#if BOTW_GUEST_LAYOUT
static constexpr u32 kStaticParamVtable = 0x10316cf4u;
static constexpr u32 kStaticParamGuard = 0x104867d8u;
static constexpr u32 kStaticParamVtableSlot = 0x104928e0u;
#endif

static constexpr u32 kAddSInstParamStr = 0x03775720u;
static constexpr u32 kAddSInstParamS32 = 0x03775874u;
static constexpr u32 kAddSInstParamU32 = 0x03775998u;
static constexpr u32 kAddSInstParamF32 = 0x03775abcu;
static constexpr u32 kAddSInstParamVec3 = 0x03775be0u;
static constexpr u32 kAddSInstParamBool = 0x03775d14u;
static constexpr u32 kParseBehaviorIndices = 0x03772594u;
static constexpr u32 kGetAIClassDef = 0x037bb7a8u;
#if BOTW_GUEST_LAYOUT
static constexpr u32 kCreateDualHeap = 0x03624108u;
static constexpr u32 kGetHeapAlignSize = 0x03625228u;
static constexpr u32 kGetSystemHeap = 0x037d36acu;
#endif

template <typename R> R callParameterVirtual(const ParameterBase* param, u32 vtable_offset) {
#if BOTW_GUEST_LAYOUT
    const u32 fn = *botw::guest_to_host<be<u32>>(param->mVtable.raw() + vtable_offset);
    return botw::abi::call<R>(fn, param);
#else
    (void)param;
    (void)vtable_offset;
    return R{};
#endif
}

ParameterType getParameterType(const ParameterBase* param) {
    return static_cast<ParameterType>(callParameterVirtual<u32>(param, 0x3cu));
}

template <typename T> const T* getParameterPtr(const ParameterBase* param) {
    return callParameterVirtual<const T*>(param, 0x44u);
}

} // namespace

const sead::Buffer<AIProgram::AIActionDef>&
AIProgram::getActionsOrAIs(act::ai::ActionType type) const {
    return type == act::ai::ActionType::AI ? mAIs : mActions;
}

const AIProgram::AIActionDef& AIProgram::getAction(act::ai::ActionType type, s32 index) const {
    const sead::Buffer<AIActionDef>& defs = getActionsOrAIs(type);
    const auto idx = static_cast<u32>(index);
#if BOTW_GUEST_LAYOUT
    // Address arithmetic is 32-bit, even for a null buffer.
    u32 addr = defs.mBuffer.raw();
    if (defs.isRangeValid(idx))
        addr += idx * static_cast<u32>(sizeof(AIActionDef));
    return *botw::guest_to_host<AIActionDef>(addr);
#else
    return defs[idx];
#endif
}

template <typename T>
bool AIProgram::getSInstParamImpl(gptr<const T>* value, const Definition& def,
                                  const sead::SafeString& param_name, ParameterType type,
                                  const T* default_value) const {
    const ParameterBase* param = findSInstParam(def.mSInstParams, param_name);
    if (!param || getParameterType(param) != type) {
        *value = default_value;
        return false;
    }
    *value = getParameterPtr<T>(param);
    return true;
}

bool AIProgram::getSInstParam(gptr<const char>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::StringRef,
                             botw::global_ptr_at<const char, 0x10263a00u>());
}

bool AIProgram::getSInstParam(sead::SafeString* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    const ParameterBase* param = findSInstParam(def.mSInstParams, param_name);
    if (!param || getParameterType(param) != ParameterType::StringRef) {
        value->assignVirtual(botw::global_at<sead::SafeString, 0x10549fecu>());
        return false;
    }
    botw::GuestLocal<sead::SafeString> str(getParameterPtr<char>(param));
    value->assignVirtual(*str);
    return true;
}

bool AIProgram::getSInstParam(gptr<const be<s32>>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::Int,
                             botw::global_ptr_at<const be<s32>, 0x10316c20u>());
}

bool AIProgram::getSInstParam(gptr<const be<f32>>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::F32,
                             botw::global_ptr_at<const be<f32>, 0x10316c24u>());
}

bool AIProgram::getSInstParam(gptr<const sead::Vector3f>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::Vec3,
                             botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>());
}

bool AIProgram::getSInstParam(gptr<const be<bool>>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::Bool,
                             botw::global_ptr_at<const be<bool>, 0x10316c28u>());
}

namespace {

inline void constructDefinition(AIProgram::Definition* def) {
    detail::constructParamListWithVtable(&def->mList, kParamListVtable);
    detail::constructParamObjWithVtable(&def->mSInstObj, kParamObjVtable);
}

inline void constructAIActionDef(AIProgram::AIActionDef* def) {
    constructDefinition(def);
    def->mChildIndices.mSize = 0;
    def->mChildIndices.mBuffer = nullptr;
    def->mBehaviorIndices.mSize = 0;
    def->mBehaviorIndices.mBuffer = nullptr;
}

inline void zeroPointerBuffer(AIProgram::ParamBuffer* buf, s32 count) {
    for (s32 i = 0; i < count; ++i) {
        const u32 idx =
            (static_cast<u32>(i) < static_cast<u32>(buf->mSize)) ? static_cast<u32>(i) : 0u;
        buf->mBuffer[idx] = nullptr;
    }
}

inline void zeroU16Buffer(sead::Buffer<be<u16>>* buf, s32 count) {
    for (s32 i = 0; i < count; ++i) {
        buf->mBuffer[i] = 0u;
    }
}

inline agl::utl::ResParameterListData* getSubList(const agl::utl::ResParameterListData* parent,
                                                  s32 index) {
#if BOTW_GUEST_LAYOUT
    const u32 parent_addr = botw::host_to_guest(parent);
    const u32 lists_off =
        (static_cast<u32>(*botw::guest_to_host<be<u32>>(parent_addr + 4u)) << 2) & 0x0003fffcu;
    const u32 addr = parent_addr + lists_off + static_cast<u32>(index) * 12u;
    return addr ? botw::guest_to_host<agl::utl::ResParameterListData>(addr) : nullptr;
#else
    return reinterpret_cast<agl::utl::ResParameterListData*>(
        const_cast<u8*>(reinterpret_cast<const u8*>(parent) + parent->getListsOffset() +
                        static_cast<u32>(index) * 12u));
#endif
}

inline void copyParamU16Array(be<u16>* dst, const agl::utl::ResParameterObjData* obj, s32 count) {
#if BOTW_GUEST_LAYOUT
    const u32 obj_addr = botw::host_to_guest(obj);
    const u32 params_off =
        (static_cast<u32>(*botw::guest_to_host<be<u32>>(obj_addr + 4u)) << 2) & 0x0003fffcu;
    const u32 src_addr = obj_addr + params_off;
    for (s32 i = 0; i < count; ++i) {
        const u32 p_addr = src_addr + static_cast<u32>(i) * 8u;
        const u32 data_off =
            (static_cast<u32>(*botw::guest_to_host<be<u32>>(p_addr + 4u)) << 2) & 0x03fffffcu;
        const u32 val = static_cast<u32>(*botw::guest_to_host<be<u32>>(p_addr + data_off));
        dst[i] = static_cast<u16>(val);
    }
#else
    const u8* base = reinterpret_cast<const u8*>(obj) + obj->getParametersOffset();
    for (s32 i = 0; i < count; ++i) {
        const auto* p = reinterpret_cast<const agl::utl::ResParameterData*>(base + i * 8);
        const auto* v =
            reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(p) + p->getOffset());
        dst[i] = static_cast<u16>(static_cast<u32>(*v));
    }
#endif
}

} // namespace

bool AIProgram::parseDefParams(Definition* def, const void* defs_buf, void* heap,
                               const agl::utl::ResParameterList* res_list, be<u16>* out_a,
                               be<u16>* out_b) {
    const char* sinst_name = detail::rodataStr<0x103170f8u>("SInst");
    const agl::utl::ResParameterObjData* sinst_obj = detail::searchResObj(*res_list, sinst_name);
    const s32 sinst_count = sinst_obj ? static_cast<s32>(sinst_obj->getNumParameters()) : 0;

    auto* class_def = AIClassDef::instance();
    botw::GuestLocal<sead::SafeString> class_name(def->mClassName);
    botw::GuestLocal<AIDef> ai_def;

    if (defs_buf == &mAIs) {
        botw::abi::call<void>(kGetAIClassDef, class_def, ai_def.ptr(), class_name.ptr(), 0u, 0u);
        *out_a = static_cast<u16>(static_cast<u8>(ai_def->trigger_action));
        *out_b = static_cast<u16>(static_cast<u8>(ai_def->dynamic_param_child));
    } else if (defs_buf == &mActions) {
        botw::abi::call<void>(kGetAIClassDef, class_def, ai_def.ptr(), class_name.ptr(), 0u, 1u);
        *out_a = static_cast<u16>(static_cast<u8>(ai_def->trigger_action));
        *out_b = 0u;
    } else if (defs_buf == &mBehaviors) {
        botw::abi::call<void>(kGetAIClassDef, class_def, ai_def.ptr(), class_name.ptr(), 0u, 2u);
        *out_a = static_cast<u16>(static_cast<u32>(ai_def->calc_timing));
        *out_b = static_cast<u16>(static_cast<u8>(ai_def->no_stop));
    } else {
        botw::abi::call<void>(kGetAIClassDef, class_def, ai_def.ptr(), class_name.ptr(), 0u, 3u);
    }

    if (sinst_count > 0) {
        s32 num_params = static_cast<s32>(ai_def->num_params);
        if (sinst_count < num_params)
            num_params = sinst_count;

        void* resolved_heap = detail::resolveHeap(heap);
        auto* raw_buf = static_cast<gptr<ParameterBase>*>(
            detail::heapAlloc(resolved_heap, static_cast<u32>(sinst_count) * 4u, 4));
        if (!raw_buf)
            return false;

        def->mSInstParams.mSize = sinst_count;
        def->mSInstParams.mBuffer = raw_buf;
        zeroPointerBuffer(&def->mSInstParams, sinst_count);

        for (s32 i = 0; i < num_params; ++i) {
            const char* pname = ai_def->param_names[i];
            switch (ai_def->param_types[i]) {
            case 0:
            case 5: {
                botw::GuestLocal<sead::SafeString> default_str(detail::rodataStr<0x10317100u>(""));
                if (!botw::abi::call<bool>(kAddSInstParamStr, def, i, pname, heap,
                                           default_str.ptr())) {
                    return false;
                }
                break;
            }
            case 1: {
                botw::GuestLocal<be<s32>> default_i(0);
                if (!botw::abi::call<bool>(kAddSInstParamS32, def, i, pname, heap,
                                           default_i.ptr())) {
                    return false;
                }
                break;
            }
            case 2: {
                botw::GuestLocal<be<f32>> default_f(0.0f);
                if (!botw::abi::call<bool>(kAddSInstParamF32, def, i, pname, heap,
                                           default_f.ptr())) {
                    return false;
                }
                break;
            }
            case 3: {
                const auto* default_vec = botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>();
                if (!botw::abi::call<bool>(kAddSInstParamVec3, def, i, pname, heap, default_vec))
                    return false;
                break;
            }
            case 4: {
                botw::GuestLocal<u8> default_b(0);
                if (!botw::abi::call<bool>(kAddSInstParamBool, def, i, pname, heap,
                                           default_b.ptr())) {
                    return false;
                }
                break;
            }
            case 7: {
                botw::GuestLocal<be<u32>> default_u(0u);
                if (!botw::abi::call<bool>(kAddSInstParamU32, def, i, pname, heap,
                                           default_u.ptr())) {
                    return false;
                }
                break;
            }
            default:
                if (static_cast<u32>(i) < static_cast<u32>(def->mSInstParams.mSize))
                    def->mSInstParams[i] = nullptr;
                break;
            }
        }
    }

    botw::GuestLocal<sead::SafeString> ss_sinst(sinst_name);
    detail::addObjVirtual(&def->mList, &def->mSInstObj, *ss_sinst);
    return true;
}

bool AIProgram::parseAIActions(sead::Buffer<AIActionDef>* defs, void* heap,
                               agl::utl::IParameterList* param_list,
                               const agl::utl::ResParameterList* res_list, const char* name) {
    const agl::utl::ResParameterListData* list_data = detail::searchResList(*res_list, name);
    if (!list_data)
        return false;

    const s32 count = static_cast<s32>(list_data->getNumLists());
    if (count <= 0)
        return true;

    void* resolved_heap = detail::resolveHeap(heap);
    auto* buf = static_cast<AIActionDef*>(
        detail::heapAlloc(resolved_heap, static_cast<u32>(count) * sizeof(AIActionDef), 4));
    if (!buf)
        return false;

    for (s32 i = 0; i < count; ++i) {
        constructAIActionDef(&buf[i]);
    }
    defs->mSize = count;
    defs->mBuffer = buf;

    const char* empty = detail::rodataStr<0x1031710au>("");
    for (s32 i = 0; i < count; ++i) {
        buf[i].mClassName = empty;
        buf[i].mName = empty;
        buf[i].mGroupName = empty;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> elem_name(sead::SafeString::NoInitTag{});
    detail::initFixedString32(elem_name.ptr(), kFormatFixedStr32Vtable);
    botw::GuestLocal<sead::SafeString> ss_prefix(sead::SafeString::NoInitTag{});
    detail::initSafeString(ss_prefix.ptr(), name, kSafeStrVtable);
    detail::bufferedStrCopy(elem_name.ptr(), ss_prefix.ptr());

    botw::GuestLocal<sead::SafeString> ss_underscore(sead::SafeString::NoInitTag{});
    detail::initSafeString(ss_underscore.ptr(), detail::rodataStr<0x10317108u>("_"),
                           kSafeStrVtable);
    detail::bufferedStrAppend(elem_name.ptr(), ss_underscore.ptr());
    const s32 base_len = detail::safeStrLen(elem_name.ptr());

    const char* fmt = detail::rodataStr<0x1031710bu>("%d");
    const char* def_key = detail::rodataStr<0x10317104u>("Def");
    const char* name_key = detail::rodataStr<0x10317110u>("Name");
    const char* class_key = detail::rodataStr<0x10317124u>("ClassName");
    const char* group_key = detail::rodataStr<0x10317130u>("GroupName");
    const char* child_key = detail::rodataStr<0x1031713cu>("ChildIdx");
    const char* beh_key = detail::rodataStr<0x10317118u>("BehaviorIdx");

    for (s32 i = 0; i < count; ++i) {
        AIActionDef& def = defs->mBuffer[i];
        detail::bufferedStrTrim(elem_name.ptr(), base_len);
        detail::bufferedStrAppendIndex(elem_name.ptr(), fmt, i);
        detail::addListVirtual(param_list, &def.mList, *elem_name);

        botw::GuestLocal<agl::utl::ResParameterList> elem_list(getSubList(list_data, i));
        const agl::utl::ResParameterObjData* def_obj_data =
            detail::searchResObj(*elem_list, def_key);
        if (def_obj_data) {
            botw::GuestLocal<agl::utl::ResParameterObj> def_obj(
                const_cast<agl::utl::ResParameterObjData*>(def_obj_data));
            def.mName =
                detail::readResParamCStrUnchecked(detail::searchResParam(*def_obj, name_key));
            def.mClassName =
                detail::readResParamCStrUnchecked(detail::searchResParam(*def_obj, class_key));
            def.mGroupName = detail::readResParamCStrOrDefault(
                detail::searchResParam(*def_obj, group_key), empty);
        }

        const agl::utl::ResParameterObjData* child_obj =
            detail::searchResObj(*elem_list, child_key);
        if (child_obj) {
            const s32 num_children = static_cast<s32>(child_obj->getNumParameters());
            if (num_children > 0) {
                void* child_heap = detail::resolveHeap(heap);
                auto* child_buf = static_cast<be<u16>*>(
                    detail::heapAlloc(child_heap, static_cast<u32>(num_children) * 2u, 4));
                if (!child_buf)
                    return false;
                def.mChildIndices.mSize = num_children;
                def.mChildIndices.mBuffer = child_buf;
                zeroU16Buffer(&def.mChildIndices, num_children);
                copyParamU16Array(child_buf, child_obj, num_children);
            }
        }

        const agl::utl::ResParameterObjData* beh_obj_data =
            detail::searchResObj(*elem_list, beh_key);
        botw::GuestLocal<agl::utl::ResParameterObj> beh_obj(
            const_cast<agl::utl::ResParameterObjData*>(beh_obj_data));
        if (!botw::abi::call<bool>(kParseBehaviorIndices, this, &def.mBehaviorIndices, heap,
                                   beh_obj.ptr())) {
            return false;
        }

        if (!parseDefParams(&def, defs, heap, elem_list.ptr(), &def.mTriggerAction,
                            &def.mDynamicParamChild)) {
            return false;
        }
    }

    botw::GuestLocal<sead::SafeString> ss_name(name);
    detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), param_list, *ss_name);
    return true;
}

bool AIProgram::parseBehaviors(void* heap, const agl::utl::ResParameterList* res_list) {
    const char* section_name = detail::rodataStr<0x10317168u>("Behavior");
    const agl::utl::ResParameterListData* list_data =
        detail::searchResList(*res_list, section_name);
    if (!list_data)
        return true;

    const s32 count = static_cast<s32>(list_data->getNumLists());
    if (count <= 0)
        return true;

    void* resolved_heap = detail::resolveHeap(heap);
    auto* buf = static_cast<BehaviorDef*>(
        detail::heapAlloc(resolved_heap, static_cast<u32>(count) * sizeof(BehaviorDef), 4));
    if (!buf)
        return false;

    for (s32 i = 0; i < count; ++i) {
        constructDefinition(&buf[i]);
    }
    mBehaviors.mSize = count;
    mBehaviors.mBuffer = buf;

    const char* empty = detail::rodataStr<0x1031714cu>("");
    for (s32 i = 0; i < count; ++i) {
        buf[i].mClassName = empty;
        buf[i].mName = empty;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> elem_name(sead::SafeString::NoInitTag{});
    detail::initFixedString32(elem_name.ptr(), kFormatFixedStr32Vtable);
    botw::GuestLocal<sead::SafeString> ss_prefix(sead::SafeString::NoInitTag{});
    detail::initSafeString(ss_prefix.ptr(), detail::rodataStr<0x10317150u>("Behavior_"),
                           kSafeStrVtable);
    detail::bufferedStrCopy(elem_name.ptr(), ss_prefix.ptr());
    const s32 base_len = detail::safeStrLen(elem_name.ptr());

    const char* fmt = detail::rodataStr<0x1031714du>("%d");
    const char* def_key = detail::rodataStr<0x10317148u>("Def");
    const char* class_key = detail::rodataStr<0x1031715cu>("ClassName");

    for (s32 i = 0; i < count; ++i) {
        BehaviorDef& def = mBehaviors.mBuffer[i];
        detail::bufferedStrTrim(elem_name.ptr(), base_len);
        detail::bufferedStrAppendIndex(elem_name.ptr(), fmt, i);
        detail::addListVirtual(&mBehaviorsList, &def.mList, *elem_name);

        botw::GuestLocal<agl::utl::ResParameterList> elem_list(getSubList(list_data, i));
        const agl::utl::ResParameterObjData* def_obj_data =
            detail::searchResObj(*elem_list, def_key);
        if (def_obj_data) {
            botw::GuestLocal<agl::utl::ResParameterObj> def_obj(
                const_cast<agl::utl::ResParameterObjData*>(def_obj_data));
            def.mClassName =
                detail::readResParamCStrUnchecked(detail::searchResParam(*def_obj, class_key));
        }

        if (!parseDefParams(&def, &mBehaviors, heap, elem_list.ptr(),
                            reinterpret_cast<be<u16>*>(&def.mCalcTiming),
                            reinterpret_cast<be<u16>*>(&def.mNoStop))) {
            return false;
        }
    }

    botw::GuestLocal<sead::SafeString> ss_name(section_name);
    detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mBehaviorsList,
                           *ss_name);
    return true;
}

bool AIProgram::parseQueries(void* heap, const agl::utl::ResParameterList* res_list) {
    const char* section_name = detail::rodataStr<0x10317178u>("Query");
    const agl::utl::ResParameterListData* list_data =
        detail::searchResList(*res_list, section_name);
    if (!list_data)
        return true;

    const s32 count = static_cast<s32>(list_data->getNumLists());
    if (count <= 0)
        return true;

    void* resolved_heap = detail::resolveHeap(heap);
    auto* buf = static_cast<Definition*>(
        detail::heapAlloc(resolved_heap, static_cast<u32>(count) * sizeof(Definition), 4));
    if (!buf)
        return false;

    for (s32 i = 0; i < count; ++i) {
        constructDefinition(&buf[i]);
    }
    mQueries.mSize = count;
    mQueries.mBuffer = buf;

    const char* empty = detail::rodataStr<0x10317180u>("");
    for (s32 i = 0; i < count; ++i) {
        buf[i].mClassName = empty;
        buf[i].mName = empty;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> elem_name(sead::SafeString::NoInitTag{});
    detail::initFixedString32(elem_name.ptr(), kFormatFixedStr32Vtable);
    botw::GuestLocal<sead::SafeString> ss_prefix(sead::SafeString::NoInitTag{});
    detail::initSafeString(ss_prefix.ptr(), detail::rodataStr<0x10317184u>("Query_"),
                           kSafeStrVtable);
    detail::bufferedStrCopy(elem_name.ptr(), ss_prefix.ptr());
    const s32 base_len = detail::safeStrLen(elem_name.ptr());

    const char* fmt = detail::rodataStr<0x1031718cu>("%d");
    const char* def_key = detail::rodataStr<0x10317174u>("Def");
    const char* class_key = detail::rodataStr<0x10317190u>("ClassName");

    for (s32 i = 0; i < count; ++i) {
        Definition& def = mQueries.mBuffer[i];
        detail::bufferedStrTrim(elem_name.ptr(), base_len);
        detail::bufferedStrAppendIndex(elem_name.ptr(), fmt, i);
        detail::addListVirtual(&mQueriesList, &def.mList, *elem_name);

        botw::GuestLocal<agl::utl::ResParameterList> elem_list(getSubList(list_data, i));
        const agl::utl::ResParameterObjData* def_obj_data =
            detail::searchResObj(*elem_list, def_key);
        if (def_obj_data) {
            botw::GuestLocal<agl::utl::ResParameterObj> def_obj(
                const_cast<agl::utl::ResParameterObjData*>(def_obj_data));
            def.mClassName =
                detail::readResParamCStrUnchecked(detail::searchResParam(*def_obj, class_key));
        }

        if (!parseDefParams(&def, &mQueries, heap, elem_list.ptr(), nullptr, nullptr))
            return false;
    }

    botw::GuestLocal<sead::SafeString> ss_name(section_name);
    detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this), &mQueriesList,
                           *ss_name);
    return true;
}

bool AIProgram::parse_(u8* data, u32 size, void* parent_heap) {
    (void)size;
    if (!data) {
        detail::heapAdjust(mHeap);
        return true;
    }

#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(kStaticParamGuard);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *botw::guest_to_host<be<u32>>(kStaticParamVtableSlot) = kStaticParamVtable;
    }

    const bool is_dual = [&]() -> bool {
        if (!parent_heap)
            return false;
        const u32 heap_addr = botw::host_to_guest(parent_heap);
        const u32 vtbl = *botw::guest_to_host<be<u32>>(heap_addr + 0x0cu);
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x14u);
        return botw::abi::call<bool>(fn, parent_heap);
    }();

    void* created_heap = nullptr;
    if (is_dual && parent_heap) {
        u32 max_size = botw::abi::call<u32>(kGetHeapAlignSize, parent_heap, 4);
        if (max_size < 168u)
            max_size = 168u;
        else
            max_size = botw::abi::call<u32>(kGetHeapAlignSize, parent_heap, 4);
        const u32 heap_addr = botw::host_to_guest(parent_heap);
        void* heap_name = botw::guest_to_host<void>(heap_addr + 0x10u);
        const u32 parent_sub = static_cast<u32>(*botw::guest_to_host<be<u32>>(heap_addr + 0xb8u));
        created_heap = botw::abi::call<void*>(kCreateDualHeap, max_size, heap_name, parent_heap,
                                              parent_sub, 1u, 0u);
    } else {
        const u32 heap_addr = botw::host_to_guest(parent_heap);
        const u32 vtbl = *botw::guest_to_host<be<u32>>(heap_addr + 0x0cu);
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x84u);
        u32 max_size = botw::abi::call<u32>(fn, parent_heap, 4);
        if (max_size < 168u)
            max_size = 168u;
        else
            max_size = botw::abi::call<u32>(fn, parent_heap, 4);
        void* heap_name = botw::guest_to_host<void>(heap_addr + 0x10u);
        void* sys_heap = botw::abi::call<void*>(kGetSystemHeap);
        created_heap = botw::abi::call<void*>(kCreateDualHeap, max_size, heap_name, parent_heap,
                                              sys_heap, 1u, 0u);
    }
    mHeap = created_heap;
    if (!created_heap)
        return false;

    auto* heap_flags = botw::guest_to_host<be<u16>>(botw::host_to_guest(created_heap) + 0x90u);
    *heap_flags = static_cast<u16>(static_cast<u16>(*heap_flags) & ~4u);

    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(), data);
    const u32 arc_data = archive->mData.raw();
    const u32 root_off = *botw::guest_to_host<be<u32>>(arc_data + 0x14u);
    botw::GuestLocal<agl::utl::ResParameterList> root(
        botw::guest_to_host<agl::utl::ResParameterListData>(arc_data + root_off + 0x30u));
#else
    (void)parent_heap;
    botw::GuestLocal<agl::utl::ResParameterList> root;
#endif

    if (!parseAIActions(&mAIs, mHeap, &mAIsList, root.ptr(),
                        detail::rodataStr<0x1031719cu>("AI"))) {
        return false;
    }
    if (!parseAIActions(&mActions, mHeap, &mActionsList, root.ptr(),
                        detail::rodataStr<0x103171a0u>("Action"))) {
        return false;
    }
    if (!parseBehaviors(mHeap, root.ptr()))
        return false;
    if (!parseQueries(mHeap, root.ptr()))
        return false;

    const agl::utl::ResParameterObjData* demo_ai_obj =
        detail::searchResObj(*root, detail::rodataStr<0x103171a8u>("DemoAIActionIdx"));
    if (demo_ai_obj) {
        const s32 count = static_cast<s32>(demo_ai_obj->getNumParameters());
        if (count > 0) {
            void* resolved_heap = detail::resolveHeap(mHeap);
            auto* buf = static_cast<be<u16>*>(
                detail::heapAlloc(resolved_heap, static_cast<u32>(count) * 2u, 4));
            if (!buf) {
                detail::heapAdjust(mHeap);
                return false;
            }
            mDemoAIActionIndices.mSize = count;
            mDemoAIActionIndices.mBuffer = buf;
            copyParamU16Array(buf, demo_ai_obj, count);
        }
    }

    const agl::utl::ResParameterObjData* demo_beh_obj_data =
        detail::searchResObj(*root, detail::rodataStr<0x103171b8u>("DemoBehaviorIdx"));
    struct ResObjSlot {
        agl::utl::ResParameterObj obj;
        be<u32> zero{0};
        explicit ResObjSlot(agl::utl::ResParameterObjData* p) : obj(p) {}
    };
    botw::GuestLocal<ResObjSlot> demo_beh_obj(
        const_cast<agl::utl::ResParameterObjData*>(demo_beh_obj_data));
    void* heap_ptr = static_cast<void*>(mHeap);
    if (!botw::abi::call<bool>(kParseBehaviorIndices, this, &mDemoBehaviorIndices, heap_ptr,
                               &demo_beh_obj->obj)) {
        detail::heapAdjust(mHeap);
        return false;
    }

#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> apply_buf;
    const auto* apply_arc = botw::abi::call<agl::utl::ResParameterArchive*>(
        agl::utl::kResParameterArchiveCtor, apply_buf.ptr(), data);
    botw::GuestLocal<agl::utl::ResParameterArchive> apply_arg(apply_arc->mData);
    const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x54u);
    botw::abi::call<void>(fn, this, apply_arg.ptr());
#endif

    detail::heapAdjust(mHeap);
    return true;
}

BOTW_EXPORT(0x03772704, &AIProgram::parseDefParams);
BOTW_EXPORT(0x03772b74, &AIProgram::parseAIActions);
BOTW_EXPORT(0x037736d4, &AIProgram::parseBehaviors);
BOTW_EXPORT(0x03773d54, &AIProgram::parseQueries);
BOTW_EXPORT(0x037743bc, &AIProgram::parse_);
BOTW_EXPORT(0x037751c0, &AIProgram::getActionsOrAIs);
BOTW_EXPORT_OVERLOAD(0x03774db0,
                     bool (AIProgram::*)(gptr<const char>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03774e54,
                     bool (AIProgram::*)(sead::SafeString*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03774f30,
                     bool (AIProgram::*)(gptr<const be<s32>>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03774fd4,
                     bool (AIProgram::*)(gptr<const be<f32>>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03775078,
                     bool (AIProgram::*)(gptr<const sead::Vector3f>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x0377511c,
                     bool (AIProgram::*)(gptr<const be<bool>>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);

} // namespace ksys::res
