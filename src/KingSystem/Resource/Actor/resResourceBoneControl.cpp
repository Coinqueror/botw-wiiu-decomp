// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceBoneControl.h"
#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"
#include "botw/globals.h"

namespace ksys::res {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kParamStrVtable = 0x1033c898u;
#endif
static constexpr u32 kParamBoolVtable = 0x1033c658u;
static constexpr u32 kParamS32Vtable = 0x1033c6e8u;
static constexpr u32 kParamF32Vtable = 0x1033c778u;
static constexpr u32 kParamVec3Vtable = 0x1033c808u;
static constexpr u32 kParamObjVtable = 0x1033c928u;
static constexpr u32 kSafeStrAssignOp = 0x030b0cb8u;
static constexpr u32 kGlobalZeroVec3 = 0x10549dd0u;

static constexpr u32 kSafeStrCtor = 0x03939d6cu;
static constexpr u32 kSafeStrDtor = 0x03939dbcu;
static constexpr u32 kInitF32Param = 0x03939dd0u;
static constexpr u32 kInitBoolParam = 0x03939e34u;
static constexpr u32 kInitStrParam = 0x03939e98u;
static constexpr u32 kInitS32Param = 0x03939f00u;
static constexpr u32 kInitVec3Param = 0x0393a1a0u;
static constexpr u32 kFormatFixedStr64Ctor = 0x03939f64u;
static constexpr u32 kFormatFixedStr64Dtor = 0x03939ba4u;
static constexpr u32 kGetEyeSetAt = 0x0393a0d4u;
static constexpr u32 kVec3Ctor = 0x0393a0f0u;
static constexpr u32 kAllocSpineNodes = 0x0393a214u;
static constexpr u32 kGetSpineNodeAt = 0x0393a42cu;
static constexpr u32 kSearchResList = 0x0393a448u;
static constexpr u32 kAllocBoneGroups = 0x0393a4bcu;
static constexpr u32 kFixedStr32Ctor = 0x0393a604u;
static constexpr u32 kSearchResObj = 0x0393a77cu;
static constexpr u32 kAllocStrParams = 0x0393a7f0u;
static constexpr u32 kTrimBufferedStr = 0x0393a8f4u;
static constexpr u32 kGetS32ValPtr = 0x03939cc0u;
static constexpr u32 kGetSafeStrLen = 0x03939cc8u;
static constexpr u32 kGetStrBufBegin = 0x03939d58u;
static constexpr u32 kGetBoneGroupBufEnd = 0x03939b10u;
static constexpr u32 kFormatFixedStr64Format = 0x030b0e10u;

inline void applyArchive(BoneControl* self, u8* data) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> archive_buf;
    const auto* archive = botw::abi::call<agl::utl::ResParameterArchive*>(
        agl::utl::kResParameterArchiveCtor, archive_buf.ptr(), data);
    struct ArchiveSlot {
        agl::utl::ResParameterArchive arc;
        be<u32> zero{0};
        explicit ArchiveSlot(gptr<void> d) : arc{d} {}
    };
    botw::GuestLocal<ArchiveSlot> arg(archive->mData);
    const u32 fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0x54u);
    botw::abi::call<void>(fn, self, &arg->arc);
#else
    (void)self;
    (void)data;
#endif
}

inline void initInlineBool(agl::utl::Parameter<bool>* param, bool val, const char* name,
                           const char* label, const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, label, meta, obj);
    param->mValue = val;
}

inline void initInlineF32(agl::utl::Parameter<f32>* param, f32 val, const char* name,
                          const char* label, const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, label, meta, obj);
    param->mValue = val;
}

inline void initInlineS32(agl::utl::Parameter<s32>* param, s32 val, const char* name,
                          const char* label, const char* meta, agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, label, meta, obj);
    param->mValue = val;
}

inline void initInlineStr(agl::utl::Parameter<sead::SafeString>* param, const char* val,
                          const char* name, const char* label, const char* meta,
                          agl::utl::IParameterObj* obj) {
    detail::initParamWithMeta(param, name, label, meta, obj);
    botw::GuestLocal<sead::SafeString> ss_val(val);
    botw::abi::call<void>(kSafeStrAssignOp, &param->mValue, ss_val.ptr());
}

inline void callInitBool(agl::utl::Parameter<bool>* param, bool val, const char* name,
                         const char* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    botw::GuestLocal<u8> def_val(val ? 1u : 0u);
    auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(), name, 0u);
    auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(), label, 0u);
    botw::abi::call<void>(kInitBoolParam, param, def_val.ptr(), n, l, obj);
    botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
}

inline void callInitS32(agl::utl::Parameter<s32>* param, s32 val, const char* name,
                        const char* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    botw::GuestLocal<be<s32>> def_val(val);
    auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(), name, 0u);
    auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(), label, 0u);
    botw::abi::call<void>(kInitS32Param, param, def_val.ptr(), n, l, obj);
    botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
}

inline void callInitF32(agl::utl::Parameter<f32>* param, f32 val, const char* name,
                        const char* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    botw::GuestLocal<be<f32>> def_val(val);
    auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(), name, 0u);
    auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(), label, 0u);
    botw::abi::call<void>(kInitF32Param, param, def_val.ptr(), n, l, obj);
    botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
}

inline void callInitStr(agl::utl::Parameter<sead::SafeString>* param, const char* val,
                        const char* name, const char* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_val(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    auto* v = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_val.ptr(), val, 0u);
    auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(), name, 0u);
    auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(), label, 0u);
    botw::abi::call<void>(kInitStrParam, param, v, n, l, obj);
    botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_val.ptr(), 2u);
}

inline void callInitVec3(agl::utl::Parameter<sead::Vector3f>* param, const sead::Vector3f* val,
                         const char* name, const char* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
    auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(), name, 0u);
    auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(), label, 0u);
    botw::abi::call<void>(kInitVec3Param, param, val, n, l, obj);
    botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
}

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

inline void constructEyeSet(BoneControl::EyeSet* es, const char* empty) {
    detail::constructParamObjWithVtable(&es->mObj, kParamObjVtable);
    constructParamStr(&es->mBoneName, empty);
    constructParamScalar(&es->mIsControlTexture, kParamBoolVtable);
    constructParamStr(&es->mMaterialName, empty);
    constructParamStr(&es->mForwardBoneName, empty);
    constructParamScalar(&es->mForwardAxis, kParamS32Vtable);
    constructParamScalar(&es->mAxisLR, kParamS32Vtable);
    constructParamScalar(&es->mAxisUD, kParamS32Vtable);
    constructParamScalar(&es->mLTransLimit, kParamF32Vtable);
    constructParamScalar(&es->mRTransLimit, kParamF32Vtable);
    constructParamScalar(&es->mDTransLimit, kParamF32Vtable);
    constructParamScalar(&es->mUTransLimit, kParamF32Vtable);
    constructParamScalar(&es->mIsCorrectForward, kParamBoolVtable);
    constructParamScalar(&es->mAxisCorrect, kParamS32Vtable);
    constructParamScalar(&es->mCorrectRot, kParamF32Vtable);
    constructParamScalar(&es->mLRotLimit, kParamF32Vtable);
    constructParamScalar(&es->mRRotLimit, kParamF32Vtable);
    constructParamScalar(&es->mDRotLimit, kParamF32Vtable);
    constructParamScalar(&es->mURotLimit, kParamF32Vtable);
    constructParamScalar(&es->mOffset, kParamVec3Vtable);
}

inline void addObjNamed(BoneControl* self, agl::utl::IParameterObj* obj, const char* name) {
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
    auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(), name, 0u);
    detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(self), obj, *n);
    botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
}

} // namespace

bool BoneControl::parse_(u8* data, u32 size, void* parent_heap) {
    (void)size;
    if (!data)
        return true;

#if BOTW_GUEST_LAYOUT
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

    const char* meta_whole = detail::rodataStr<0x1033c470u>("");
    const char* meta_eyeball = detail::rodataStr<0x1033c471u>("");
    const char* meta_str = detail::rodataStr<0x1033c472u>("");
    const char* meta_int = detail::rodataStr<0x1033c473u>("");
    const char* empty_str = detail::rodataStr<0x1033ca84u>("");
    const char* empty_rodata = detail::rodataStr<0x10263a00u>("");

    // Whole
    initInlineF32(&mNeckAndEyeRatio, 0.0f, detail::rodataStr<0x1033caccu>("neckAndEyeRatio"),
                  detail::rodataStr<0x1033cd14u>("首向けと眼球制御の比率"), meta_whole, &mWholeObj);
    initInlineBool(&mIsFaceCtrlInvalid, true, detail::rodataStr<0x1033cd38u>("isFaceCtrlInvalid"),
                   detail::rodataStr<0x1033cadcu>("顔全体無効"), meta_eyeball, &mWholeObj);
    detail::addObjVirtual(
        reinterpret_cast<agl::utl::IParameterList*>(this), &mWholeObj,
        *botw::GuestLocal<sead::SafeString>(detail::rodataStr<0x1033ca5cu>("Whole")));

    // EyeBall
    initInlineBool(&mIsEyeBallCtrlInvalid, false,
                   detail::rodataStr<0x1033cfe4u>("isEyeBallCtrlInvalid"),
                   detail::rodataStr<0x1033caecu>("無効にする"), meta_eyeball, &mEyeBallObj);
    initInlineBool(
        &mIsEyeBallRotWorldAxis, false, detail::rodataStr<0x1033cd4cu>("isEyeBallRotWorldAxis"),
        detail::rodataStr<0x1033cffcu>("ワールド軸で回転する"), meta_eyeball, &mEyeBallObj);
    initInlineStr(&mEyeBallSRTName, empty_str, detail::rodataStr<0x1033d01cu>("eyeBallSRTName"),
                  detail::rodataStr<0x1033d02cu>("眼球SRT名"), meta_str, &mEyeBallObj);
    initInlineF32(&mEyeRotRateLR, 0.0f, detail::rodataStr<0x1033d03cu>("eyeRotRateLR"),
                  detail::rodataStr<0x1033d04cu>("左右回転比率"), meta_whole, &mEyeBallObj);
    initInlineF32(&mEyeRotRateUD, 0.0f, detail::rodataStr<0x1033d060u>("eyeRotRateUD"),
                  detail::rodataStr<0x1033d070u>("上下回転比率"), meta_whole, &mEyeBallObj);
    initInlineF32(&mEyeMinRotPerFrame, 0.5f, detail::rodataStr<0x1033cd64u>("eyeMinRotPerFrame"),
                  detail::rodataStr<0x1033cd78u>("フレーム毎の最小回転量"), meta_whole,
                  &mEyeBallObj);
    initInlineF32(&mEyeMaxRotPerFrame, 6.0f, detail::rodataStr<0x1033cd9cu>("eyeMaxRotPerFrame"),
                  detail::rodataStr<0x1033cdb0u>("フレーム毎の最大回転量"), meta_whole,
                  &mEyeBallObj);
    initInlineS32(&mEyeSetNum, 0, detail::rodataStr<0x1033cdd4u>("eyeSetNum"),
                  detail::rodataStr<0x1033d084u>("眼球セット数"), meta_int, &mEyeBallObj);
    detail::addObjVirtual(
        reinterpret_cast<agl::utl::IParameterList*>(this), &mEyeBallObj,
        *botw::GuestLocal<sead::SafeString>(detail::rodataStr<0x1033ca54u>("EyeBall")));

    applyArchive(this, data);

    // EyeSet array
    const s32 eye_set_num = static_cast<s32>(mEyeSetNum.mValue);
    if (eye_set_num > 0) {
        void* resolved_heap = detail::resolveHeap(parent_heap);
        auto* es_buf = static_cast<EyeSet*>(
            detail::heapAlloc(resolved_heap, static_cast<u32>(eye_set_num) * sizeof(EyeSet), 4));
        if (!es_buf)
            return false;
        for (s32 i = 0; i < eye_set_num; ++i) {
            constructEyeSet(&es_buf[i], empty_rodata);
        }
        mEyeSets.mSize = eye_set_num;
        mEyeSets.mBuffer = es_buf;

        const char* es_fmt = detail::rodataStr<0x1033cc44u>("EyeSet_%02d");
        const char* label_bone = detail::rodataStr<0x1033d0dcu>("ボーン名");
        const char* label_offset = detail::rodataStr<0x1033cb2cu>("オフセット");
        const char* key_bone = detail::rodataStr<0x1033d0d0u>("boneName");
        const char* key_axis_lr = detail::rodataStr<0x1033ca88u>("axisLR");
        const char* label_axis_lr = detail::rodataStr<0x1033cb0cu>("左右回転軸");
        const char* key_axis_ud = detail::rodataStr<0x1033ca90u>("axisUD");
        const char* label_axis_ud = detail::rodataStr<0x1033cb1cu>("上下回転軸");
        const char* key_axis_correct = detail::rodataStr<0x1033ccc4u>("axisCorrect");
        const char* key_offset = detail::rodataStr<0x1033ca98u>("offset");
        const char* key_l_rot = detail::rodataStr<0x1033cdf8u>("lRotLimit");
        const char* label_l_rot = detail::rodataStr<0x1033d194u>("左向き角上限");
        const char* key_r_rot = detail::rodataStr<0x1033ce04u>("rRotLimit");
        const char* label_r_rot = detail::rodataStr<0x1033d1a8u>("右向き角上限");
        const char* key_d_rot = detail::rodataStr<0x1033ce10u>("dRotLimit");
        const char* label_d_rot = detail::rodataStr<0x1033d1bcu>("下向き角上限");
        const char* key_u_rot = detail::rodataStr<0x1033ce1cu>("uRotLimit");
        const char* label_u_rot = detail::rodataStr<0x1033d1d0u>("上向き角上限");

        for (s32 i = 0; i < eye_set_num; ++i) {
            botw::GuestLocal<sead::FixedSafeString<64>> es_name(sead::SafeString::NoInitTag{});
            botw::abi::call<void>(kFormatFixedStr64Ctor, es_name.ptr(),
                                  detail::rodataStr<0x1033ca84u>(""));
            botw::abi::call<void>(kFormatFixedStr64Format, es_name.ptr(), es_fmt, i);

            auto eye_at = [&]() { return botw::abi::call<EyeSet*>(kGetEyeSetAt, &mEyeSets, i); };
            auto eye_inline = [&]() {
                const u32 idx = (static_cast<u32>(i) < static_cast<u32>(mEyeSets.mSize))
                                    ? static_cast<u32>(i)
                                    : 0u;
                return &mEyeSets.mBuffer[idx];
            };
            auto* es = eye_inline();
            initInlineBool(
                &es->mIsControlTexture, false, detail::rodataStr<0x1033d098u>("isControlTexture"),
                detail::rodataStr<0x1033cc50u>("テクスチャ制御する"), meta_eyeball, &es->mObj);
            es = eye_inline();
            initInlineStr(&es->mMaterialName, empty_str,
                          detail::rodataStr<0x1033d0acu>("materialName"),
                          detail::rodataStr<0x1033d0bcu>("マテリアル名"), meta_str, &es->mObj);
            es = eye_inline();
            initInlineStr(&es->mBoneName, empty_str, key_bone, label_bone, meta_str, &es->mObj);
            es = eye_inline();
            initInlineStr(&es->mForwardBoneName, empty_str,
                          detail::rodataStr<0x1033cafcu>("forwardBoneName"),
                          detail::rodataStr<0x1033d0ecu>("前方方向ボーン名"), meta_str, &es->mObj);
            es = eye_inline();
            initInlineS32(&es->mForwardAxis, 1, detail::rodataStr<0x1033cc6cu>("forwardAxis"),
                          detail::rodataStr<0x1033d108u>("前方方向とする軸"), meta_int, &es->mObj);
            es = eye_inline();
            initInlineS32(&es->mAxisLR, 0, key_axis_lr, label_axis_lr, meta_int, &es->mObj);
            es = eye_inline();
            initInlineS32(&es->mAxisUD, 0, key_axis_ud, label_axis_ud, meta_int, &es->mObj);
            es = eye_inline();
            initInlineF32(&es->mLTransLimit, 0.0f, detail::rodataStr<0x1033cc78u>("lTransLimit"),
                          detail::rodataStr<0x1033d124u>("左移動量上限"), meta_whole, &es->mObj);
            es = eye_inline();
            initInlineF32(&es->mRTransLimit, 0.0f, detail::rodataStr<0x1033cc84u>("rTransLimit"),
                          detail::rodataStr<0x1033d138u>("右移動量上限"), meta_whole, &es->mObj);
            es = eye_inline();
            initInlineF32(&es->mDTransLimit, 0.0f, detail::rodataStr<0x1033cc90u>("dTransLimit"),
                          detail::rodataStr<0x1033d14cu>("下移動量上限"), meta_whole, &es->mObj);
            es = eye_inline();
            initInlineF32(&es->mUTransLimit, 0.0f, detail::rodataStr<0x1033cc9cu>("uTransLimit"),
                          detail::rodataStr<0x1033d160u>("上移動量上限"), meta_whole, &es->mObj);
            es = eye_inline();
            initInlineBool(
                &es->mIsCorrectForward, false, detail::rodataStr<0x1033d174u>("isCorrectForward"),
                detail::rodataStr<0x1033cca8u>("前方方向を補正する"), meta_eyeball, &es->mObj);
            es = eye_inline();
            initInlineS32(&es->mAxisCorrect, 0, key_axis_correct,
                          detail::rodataStr<0x1033cde0u>("補正軸"), meta_int, &es->mObj);

            auto* es_o = eye_at();
            callInitF32(&eye_at()->mCorrectRot, 0.0f, detail::rodataStr<0x1033d188u>("correctRot"),
                        detail::rodataStr<0x1033cdecu>("補正量"), &es_o->mObj);
            es_o = eye_at();
            callInitF32(&eye_at()->mLRotLimit, 0.0f, key_l_rot, label_l_rot, &es_o->mObj);
            es_o = eye_at();
            callInitF32(&eye_at()->mRRotLimit, 0.0f, key_r_rot, label_r_rot, &es_o->mObj);
            es_o = eye_at();
            callInitF32(&eye_at()->mDRotLimit, 0.0f, key_d_rot, label_d_rot, &es_o->mObj);
            es_o = eye_at();
            callInitF32(&eye_at()->mURotLimit, 0.0f, key_u_rot, label_u_rot, &es_o->mObj);

            botw::GuestLocal<sead::Vector3f> offset_val;
            botw::abi::call<void>(kVec3Ctor, offset_val.ptr(), 0.0f, 0.0f, 0.0f);
            es_o = eye_at();
            callInitVec3(&eye_at()->mOffset, offset_val.ptr(), key_offset, label_offset,
                         &es_o->mObj);

            detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(this),
                                  &eye_at()->mObj, *es_name);
            botw::abi::call<void>(kFormatFixedStr64Dtor, es_name.ptr(), 0u);
        }
    }

    // Spine
    const char* label_invalid = detail::rodataStr<0x1033cac0u>("無効");
    callInitBool(&mIsInvalid, false, detail::rodataStr<0x1033ce28u>("isInvalid"), label_invalid,
                 &mSpineObj);
    callInitBool(&mIsBasisSelfPosNeckLR, false,
                 detail::rodataStr<0x1033d1e4u>("isBasisSelfPosNeckLR"),
                 detail::rodataStr<0x1033ce34u>("左右計算を自分の位置基準にする"), &mSpineObj);
    callInitBool(&mIsBasisSelfPosNeckUD, false,
                 detail::rodataStr<0x1033d1fcu>("isBasisSelfPosNeckUD"),
                 detail::rodataStr<0x1033ce64u>("上下計算を自分の位置基準にする"), &mSpineObj);
    callInitBool(&mIsBattleNeckRecalcUD, false,
                 detail::rodataStr<0x1033d214u>("isBattleNeckRecalcUD"),
                 detail::rodataStr<0x1033d22cu>("戦闘時の首向け上下角を再計算する"), &mSpineObj);
    callInitBool(&mSpineDisableBaseDirAlongXZ, false,
                 detail::rodataStr<0x1033d260u>("spineDisableBaseDirAlongXZ"),
                 detail::rodataStr<0x1033ce94u>("基準方向をXZ平面に沿わせない"), &mSpineObj);
    callInitF32(&mSpineRotRate, 0.0f, detail::rodataStr<0x1033d27cu>("spineRotRate"),
                detail::rodataStr<0x1033d28cu>("回転比率"), &mSpineObj);
    callInitF32(&mSpineRetRotRate, 0.0f, detail::rodataStr<0x1033cb3cu>("spineRetRotRate"),
                detail::rodataStr<0x1033d29cu>("戻り回転比率"), &mSpineObj);
    callInitStr(&mSpineNeckBaseBone, empty_str, detail::rodataStr<0x1033cec0u>("spineNeckBaseBone"),
                detail::rodataStr<0x1033ced4u>("首向け基準位置ボーン名"), &mSpineObj);
    callInitVec3(&mNeckPosOffset, botw::global_ptr_at<const sead::Vector3f, kGlobalZeroVec3>(),
                 detail::rodataStr<0x1033cef8u>("neckPosOffset"),
                 detail::rodataStr<0x1033cb2cu>("オフセット"), &mSpineObj);
    callInitS32(&mSpineNodeNum, 0, detail::rodataStr<0x1033d2b0u>("spineNodeNum"),
                detail::rodataStr<0x1033d2c0u>("背骨ノード数"), &mSpineObj);
    callInitS32(&mSpineNeckNodeNum, 0, detail::rodataStr<0x1033d2d4u>("spineNeckNodeNum"),
                detail::rodataStr<0x1033ccd0u>("首とみなすノード数"), &mSpineObj);
    addObjNamed(this, &mSpineObj, detail::rodataStr<0x1033ca64u>("Spine"));

    applyArchive(this, data);

    // SpineNode array
    const auto* spine_node_num_ptr = botw::abi::call<const be<s32>*>(kGetS32ValPtr, &mSpineNodeNum);
    const s32 spine_node_num = static_cast<s32>(*spine_node_num_ptr);
    if (spine_node_num > 0) {
        if (!botw::abi::call<bool>(kAllocSpineNodes, &mSpineNodes, spine_node_num, parent_heap, 4))
            return false;

        const char* sn_fmt = detail::rodataStr<0x1033d2e8u>("SpineNode_%02d");
        const char* key_bone = detail::rodataStr<0x1033d0d0u>("boneName");
        const char* label_bone = detail::rodataStr<0x1033d0dcu>("ボーン名");
        const char* key_rot_world = detail::rodataStr<0x1033d2f8u>("isRotWorldAxis");
        const char* label_rot_world = detail::rodataStr<0x1033cffcu>("ワールド軸で回転する");
        const char* key_axis_lr = detail::rodataStr<0x1033ca88u>("axisLR");
        const char* label_axis_lr = detail::rodataStr<0x1033cb0cu>("左右回転軸");
        const char* key_axis_ud = detail::rodataStr<0x1033ca90u>("axisUD");
        const char* label_axis_ud = detail::rodataStr<0x1033cb1cu>("上下回転軸");
        const char* key_enable_correct = detail::rodataStr<0x1033cb4cu>("isEnableCorrect");
        const char* label_enable_correct = detail::rodataStr<0x1033d368u>("左右回転時に補正する");
        const char* key_axis_correct = detail::rodataStr<0x1033ccc4u>("axisCorrect");
        const char* label_axis_correct = detail::rodataStr<0x1033cb5cu>("補正回転軸");
        const char* key_l_correct = detail::rodataStr<0x1033d388u>("lCorrect");
        const char* label_l_correct = detail::rodataStr<0x1033d394u>("左向き補正回転量");
        const char* key_r_correct = detail::rodataStr<0x1033d3b0u>("rCorrect");
        const char* label_r_correct = detail::rodataStr<0x1033d3bcu>("右向き補正回転量");
        const char* key_l_bcorrect = detail::rodataStr<0x1033d3d8u>("lBattleCorrect");
        const char* label_l_bcorrect = detail::rodataStr<0x1033cb6cu>("左向き補正回転量（戦闘時）");
        const char* key_r_bcorrect = detail::rodataStr<0x1033d3e8u>("rBattleCorrect");
        const char* label_r_bcorrect = detail::rodataStr<0x1033cb94u>("右向き補正回転量（戦闘時）");
        const char* key_min_rot = detail::rodataStr<0x1033d348u>("minRotPerFrame");
        const char* label_min_rot = detail::rodataStr<0x1033cd78u>("フレーム毎の最小回転量");
        const char* key_max_rot = detail::rodataStr<0x1033d358u>("maxRotPerFrame");
        const char* label_max_rot = detail::rodataStr<0x1033cdb0u>("フレーム毎の最大回転量");

        for (s32 i = 0; i < spine_node_num; ++i) {
            botw::GuestLocal<sead::FixedSafeString<64>> sn_name(sead::SafeString::NoInitTag{});
            botw::abi::call<void>(kFormatFixedStr64Ctor, sn_name.ptr(), empty_str);
            botw::abi::call<void>(kFormatFixedStr64Format, sn_name.ptr(), sn_fmt, i);

            auto sn_at = [&]() {
                return botw::abi::call<SpineNode*>(kGetSpineNodeAt, &mSpineNodes, i);
            };
            auto* sn_o = sn_at();
            callInitStr(&sn_at()->mBoneName, empty_str, key_bone, label_bone, &sn_o->mObj);
            sn_o = sn_at();
            callInitBool(&sn_at()->mIsRotWorldAxis, false, key_rot_world, label_rot_world,
                         &sn_o->mObj);
            sn_o = sn_at();
            callInitS32(&sn_at()->mAxisLR, 0, key_axis_lr, label_axis_lr, &sn_o->mObj);
            sn_o = sn_at();
            callInitS32(&sn_at()->mAxisUD, 0, key_axis_ud, label_axis_ud, &sn_o->mObj);
            sn_o = sn_at();
            callInitF32(&sn_at()->mLLimit, 0.0f, detail::rodataStr<0x1033caa0u>("lLimit"),
                        detail::rodataStr<0x1033d194u>("左向き角上限"), &sn_o->mObj);
            sn_o = sn_at();
            callInitF32(&sn_at()->mRLimit, 0.0f, detail::rodataStr<0x1033caa8u>("rLimit"),
                        detail::rodataStr<0x1033d1a8u>("右向き角上限"), &sn_o->mObj);
            sn_o = sn_at();
            callInitF32(&sn_at()->mDLimit, 0.0f, detail::rodataStr<0x1033cab0u>("dLimit"),
                        detail::rodataStr<0x1033d1bcu>("下向き角上限"), &sn_o->mObj);
            sn_o = sn_at();
            callInitF32(&sn_at()->mULimit, 0.0f, detail::rodataStr<0x1033cab8u>("uLimit"),
                        detail::rodataStr<0x1033d1d0u>("上向き角上限"), &sn_o->mObj);
            sn_o = sn_at();
            callInitF32(&sn_at()->mLBattleLimit, 0.0f,
                        detail::rodataStr<0x1033d308u>("lBattleLimit"),
                        detail::rodataStr<0x1033cf08u>("左向き角上限（戦闘時）"), &sn_o->mObj);
            sn_o = sn_at();
            callInitF32(&sn_at()->mRBattleLimit, 0.0f,
                        detail::rodataStr<0x1033d318u>("rBattleLimit"),
                        detail::rodataStr<0x1033cf2cu>("右向き角上限（戦闘時）"), &sn_o->mObj);
            auto sn_inline = [&]() {
                const u32 idx = (static_cast<u32>(i) < static_cast<u32>(mSpineNodes.mSize))
                                    ? static_cast<u32>(i)
                                    : 0u;
                return &mSpineNodes.mBuffer[idx];
            };
            auto* sn = sn_at();
            callInitF32(&sn->mDBattleLimit, 0.0f, detail::rodataStr<0x1033d328u>("dBattleLimit"),
                        detail::rodataStr<0x1033cf50u>("下向き角上限（戦闘時）"),
                        &sn_inline()->mObj);
            sn = sn_at();
            callInitF32(&sn_inline()->mUBattleLimit, 0.0f,
                        detail::rodataStr<0x1033d338u>("uBattleLimit"),
                        detail::rodataStr<0x1033cf74u>("上向き角上限（戦闘時）"), &sn->mObj);
            sn = sn_at();
            {
                botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
                botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
                auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(),
                                                             key_min_rot, 0u);
                auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(),
                                                             label_min_rot, 0u);
                botw::abi::call<void>(kInitF32Param, &sn_inline()->mMinRotPerFrame,
                                      botw::global_ptr_at<const be<f32>, 0x1033c46cu>(), n, l,
                                      &sn->mObj);
                botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
                botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
            }
            sn = sn_at();
            {
                botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::NoInitTag{});
                botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
                auto* n = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_name.ptr(),
                                                             key_max_rot, 0u);
                auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(),
                                                             label_max_rot, 0u);
                botw::abi::call<void>(kInitF32Param, &sn_inline()->mMaxRotPerFrame,
                                      botw::global_ptr_at<const be<f32>, 0x1033c468u>(), n, l,
                                      &sn->mObj);
                botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
                botw::abi::call<void>(kSafeStrDtor, ss_name.ptr(), 2u);
            }
            callInitBool(&sn_inline()->mIsEnableCorrect, false, key_enable_correct,
                         label_enable_correct, &sn_inline()->mObj);
            sn = sn_at();
            callInitS32(&sn_inline()->mAxisCorrect, 0, key_axis_correct, label_axis_correct,
                        &sn->mObj);
            callInitF32(&sn_inline()->mLCorrect, 0.0f, key_l_correct, label_l_correct,
                        &sn_inline()->mObj);
            sn = sn_at();
            callInitF32(&sn_inline()->mRCorrect, 0.0f, key_r_correct, label_r_correct, &sn->mObj);
            sn = sn_at();
            callInitF32(&sn_inline()->mLBattleCorrect, 0.0f, key_l_bcorrect, label_l_bcorrect,
                        &sn->mObj);
            sn_o = sn_at();
            callInitF32(&sn_at()->mRBattleCorrect, 0.0f, key_r_bcorrect, label_r_bcorrect,
                        &sn_o->mObj);

            detail::addObjVirtual(reinterpret_cast<agl::utl::IParameterList*>(this),
                                  &sn_inline()->mObj, *sn_name);
            botw::abi::call<void>(kFormatFixedStr64Dtor, sn_name.ptr(), 0u);
        }
    }

    // FootIkController
    callInitBool(&mIsInvalidFt, true, detail::rodataStr<0x1033ccecu>("isInvalidFt"), label_invalid,
                 &mFootIkObj);
    callInitS32(&mCalculateTypeFt, 1, detail::rodataStr<0x1033cbbcu>("calculateTypeFt"),
                detail::rodataStr<0x1033cbccu>("計算タイプ"), &mFootIkObj);
    callInitF32(&mAnkleOffsetYFt, 0.125f, detail::rodataStr<0x1033d3f8u>("ankleOffsetYFt"),
                detail::rodataStr<0x1033d408u>("地面から足首(Ankle)までの高さ"), &mFootIkObj);
    callInitF32(&mAnkleOffsetAngleDegFt, -27.0f,
                detail::rodataStr<0x1033cf98u>("ankleOffsetAngleDegFt"),
                detail::rodataStr<0x1033d434u>("足首オフセット角度(Deg)"), &mFootIkObj);
    callInitF32(&mAnkleAngleLimitUpDegFt, 90.0f,
                detail::rodataStr<0x1033d458u>("ankleAngleLimitUpDegFt"),
                detail::rodataStr<0x1033d470u>("上方向への足首回転最大角度(Deg)"), &mFootIkObj);
    callInitF32(&mAnkleAngleLimitDownDegFt, -90.0f,
                detail::rodataStr<0x1033d4a0u>("ankleAngleLimitDownDegFt"),
                detail::rodataStr<0x1033d4bcu>("下方向への足首回転最大角度(Deg)"), &mFootIkObj);
    callInitF32(&mAnkleHeightLimitRateFt, 0.8f,
                detail::rodataStr<0x1033d4ecu>("ankleHeightLimitRateFt"),
                detail::rodataStr<0x1033d504u>("地面に対して足位置の制限比率"), &mFootIkObj);
    callInitF32(&mWaistDownRateFt, 0.7f, detail::rodataStr<0x1033cbdcu>("waistDownRateFt"),
                detail::rodataStr<0x1033ccf8u>("腰を落とす最長比率"), &mFootIkObj);
    callInitF32(&mKneeRotateAngleMinDegFt, 0.0f,
                detail::rodataStr<0x1033cbecu>("kneeRotateAgnleMinDegFt"),
                detail::rodataStr<0x1033d530u>("ヒザの最小回転角度(Deg)"), &mFootIkObj);
    callInitF32(&mKneeRotateAngleMaxDegFt, 180.0f,
                detail::rodataStr<0x1033cc04u>("kneeRotateAgnleMaxDegFt"),
                detail::rodataStr<0x1033d554u>("ヒザの最大回転角度(Deg)"), &mFootIkObj);
    callInitBool(&mEnableLimitThighAngleFt, false,
                 detail::rodataStr<0x1033cc1cu>("enableLimitThighAngleFt"),
                 detail::rodataStr<0x1033cfb0u>("モモの角度制限を行なうか?"), &mFootIkObj);
    callInitF32(&mThighRotateAngleMinDegFt, -180.0f,
                detail::rodataStr<0x1033d578u>("thighRotateAngleMinDegFt"),
                detail::rodataStr<0x1033d594u>("モモの最小回転角度(Deg)"), &mFootIkObj);
    callInitF32(&mThighRotateAngleMaxDegFt, 180.0f,
                detail::rodataStr<0x1033d5b8u>("thighRotateAngleMaxDegFt"),
                detail::rodataStr<0x1033d5d4u>("モモの最大回転角度(Deg)"), &mFootIkObj);
    addObjNamed(this, &mFootIkObj, detail::rodataStr<0x1033d5f8u>("FootIkController"));

    // BoneGroups
    const char* bg_list_key = detail::rodataStr<0x1033d60cu>("BoneGroups");
    botw::GuestLocal<sead::SafeString> ss_bg_list(bg_list_key);
    const agl::utl::ResParameterListData* bg_res = botw::abi::call<agl::utl::ResParameterListData*>(
        kSearchResList, root.ptr(), ss_bg_list.ptr());
    if (bg_res) {
        const s32 bg_count = static_cast<s32>(bg_res->getNumLists());
        if (bg_count > 0) {
            if (!botw::abi::call<bool>(kAllocBoneGroups, &mBoneGroups, bg_count, parent_heap, 4))
                return false;

            botw::GuestLocal<sead::FixedSafeString<32>> bg_name(sead::SafeString::NoInitTag{});
            botw::GuestLocal<sead::SafeString> ss_bg_prefix(
                detail::rodataStr<0x1033d618u>("BoneGroup_"));
            botw::abi::call<void>(kFixedStr32Ctor, bg_name.ptr(), ss_bg_prefix.ptr());
            const s32 bg_base_len = botw::abi::call<s32>(kGetSafeStrLen, bg_name.ptr());

            botw::GuestLocal<sead::FixedSafeString<32>> bone_name(sead::SafeString::NoInitTag{});
            botw::GuestLocal<sead::SafeString> ss_bone_prefix(
                detail::rodataStr<0x1033ca6cu>("Bone_"));
            botw::abi::call<void>(kFixedStr32Ctor, bone_name.ptr(), ss_bone_prefix.ptr());
            const s32 bone_base_len = botw::abi::call<s32>(kGetSafeStrLen, bone_name.ptr());

            const char* fmt = detail::rodataStr<0x1033cac8u>("%d");
            const char* bones_key = detail::rodataStr<0x1033ca74u>("Bones");
            const char* group_name_key = detail::rodataStr<0x1033cfd8u>("GroupName");
            const char* label_group = detail::rodataStr<0x1033cc34u>("グループ名");
            const char* label_bone = detail::rodataStr<0x1033d0dcu>("ボーン名");
            const char* param_key = detail::rodataStr<0x1033ca7cu>("Param");

            auto* end_bg = botw::abi::call<BoneGroup*>(kGetBoneGroupBufEnd, &mBoneGroups);
            BoneGroup* bg = mBoneGroups.mBuffer;
            for (s32 i = 0; bg != end_bg; ++bg, ++i) {
                botw::GuestLocal<agl::utl::ResParameterList> elem_list;
#if BOTW_GUEST_LAYOUT
                const u32 res_addr = botw::host_to_guest(bg_res);
                const u32 lists_off =
                    static_cast<u32>(*botw::guest_to_host<be<u16>>(res_addr + 0x06u)) << 2;
                elem_list->mPtr = gptr<agl::utl::ResParameterListData>::from_raw(
                    res_addr + lists_off + static_cast<u32>(i) * 12u);
#endif
                botw::GuestLocal<sead::SafeString> ss_bones_key(bones_key);
                const agl::utl::ResParameterObjData* bones_obj =
                    botw::abi::call<agl::utl::ResParameterObjData*>(kSearchResObj, elem_list.ptr(),
                                                                    ss_bones_key.ptr());
                if (!bones_obj)
                    continue;

                callInitStr(&bg->mGroupName, empty_str, group_name_key, label_group,
                            &bg->mParamObj);

                const s32 bone_count = static_cast<s32>(bones_obj->getNumParameters());
                if (bone_count > 0) {
                    if (!botw::abi::call<bool>(kAllocStrParams, &bg->mBones, bone_count,
                                               parent_heap, 4)) {
                        return false;
                    }
                }

                auto* bone_it = botw::abi::call<agl::utl::Parameter<sead::SafeString>*>(
                    kGetStrBufBegin, &bg->mBones);
                const s32 actual_count = static_cast<s32>(bg->mBones.mSize);
                auto* bone_end = bone_it + actual_count;
                for (s32 j = 0; bone_it != bone_end; ++bone_it, ++j) {
                    botw::abi::call<void>(kTrimBufferedStr, bone_name.ptr(), bone_base_len);
                    detail::bufferedStrAppendIndex(bone_name.ptr(), fmt, j);
                    botw::GuestLocal<sead::SafeString> ss_val(sead::SafeString::NoInitTag{});
                    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::NoInitTag{});
                    auto* v = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_val.ptr(),
                                                                 empty_str, 0u);
                    auto* l = botw::abi::call<sead::SafeString*>(kSafeStrCtor, ss_label.ptr(),
                                                                 label_bone, 0u);
                    botw::abi::call<void>(kInitStrParam, bone_it, v, bone_name.ptr(), l,
                                          &bg->mBonesObj);
                    botw::abi::call<void>(kSafeStrDtor, ss_label.ptr(), 2u);
                    botw::abi::call<void>(kSafeStrDtor, ss_val.ptr(), 2u);
                }

                detail::addObjVirtual(&bg->mList, &bg->mBonesObj,
                                      *botw::GuestLocal<sead::SafeString>(bones_key));
                detail::addObjVirtual(&bg->mList, &bg->mParamObj,
                                      *botw::GuestLocal<sead::SafeString>(param_key));

                botw::abi::call<void>(kTrimBufferedStr, bg_name.ptr(), bg_base_len);
                detail::bufferedStrAppendIndex(bg_name.ptr(), fmt, i);
                detail::addListVirtual(&mBoneGroupsList, &bg->mList, *bg_name);
            }
            detail::addListVirtual(reinterpret_cast<agl::utl::IParameterList*>(this),
                                   &mBoneGroupsList,
                                   *botw::GuestLocal<sead::SafeString>(bg_list_key));
        }
    }

    applyArchive(this, data);
    return true;
}

BOTW_EXPORT(0x039366a4, &BoneControl::parse_);

} // namespace ksys::res
