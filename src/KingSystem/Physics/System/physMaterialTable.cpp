// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physMaterialTable.h"

#include <cstring>

#include "KingSystem/Physics/System/physParamParse.h"

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
void initSubMaterialTableObj(agl::utl::ParameterList* plist, MaterialTable::SubValues* table,
                             agl::utl::ResParameterListData* res_list, sead::Heap* str_heap,
                             sead::FixedSafeString<32>* default_str) {
    const s32 obj_num = res_list->getNumObjects();
    auto* objects = detail::getObjects(res_list);

    const auto* empty = botw::guest_to_host<const sead::SafeString>(0x10549fecu);
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102cc729u));

    for (s32 i = 0; i < MaterialTable::kNumMaterials && i < obj_num; ++i) {
        MaterialTable::SubValues* obj = &table[i];
        botw::GuestLocal<be<s32>> mat_idx(i);
        const char* mat_name =
            botw::abi::call<const char*>(MaterialTable::kMaterialToTextFn, mat_idx.ptr());
        botw::GuestLocal<sead::SafeString> obj_name(mat_name);
        plist->addObj(obj, *obj_name);

        obj->num_values = static_cast<s32>(objects[i].getNumParameters());

        for (s32 submat = 0; submat < MaterialTable::kNumSubMaterials; ++submat) {
            auto* key = botw::abi::call<sead::FixedSafeString<32>*>(
                MaterialTable::kOperatorNewHeapFn,
                static_cast<u32>(sizeof(sead::FixedSafeString<32>)), str_heap, 4u);
            if (key) {
                key = botw::abi::call<sead::FixedSafeString<32>*>(
                    MaterialTable::kFormatSubMatStrFn, key,
                    botw::guest_to_host<const char>(0x102cc9e8u), submat);
            }

            agl::utl::Parameter<sead::FixedSafeString<32>>* param = &obj->values[submat];

            default_str->mStringTop = default_str->mBuffer;
            default_str->mVtable = gptr<const void>::from_raw(0x10263950u);
            default_str->mBufferSize = 32;
            botw::abi::call<void>(0x030b0fbcu, default_str);
            default_str->mVtable = gptr<const void>::from_raw(MaterialTable::kTempFixedStrVtable);

            empty->callAssureTermination();
            const char* empty_src = empty->mStringTop.get();
            if (default_str->mStringTop.get() != empty_src) {
                empty->callAssureTermination();
                detail::copyTerminated(default_str, empty_src);
            }

            default_str->mVtable = gptr<const void>::from_raw(MaterialTable::kSubMatParamVtable);
            botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, param, key, key, meta.ptr(),
                                  obj);

            default_str->callAssureTermination();
            const char* copy_src = default_str->mStringTop.get();
            if (param->mValue.mStringTop.get() != copy_src) {
                default_str->callAssureTermination();
                detail::copyTerminated(&param->mValue, copy_src);
            }
        }
    }
}
#endif

} // namespace

void MaterialTable::loadMaterialTable(sead::Heap* heap, agl::utl::ResParameterArchive* archive) {
#if BOTW_GUEST_LAYOUT
    (void)heap;
    botw::GuestLocal<agl::utl::ResParameterArchive> arch_copy;
    arch_copy->mData = archive->mData;
    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cc9c4u));
        mMaterialTablePIO.addList(&mMaterialTablePList, *name);
    }

    const auto* zero_vec = botw::guest_to_host<const sead::Vector2f>(0x10549db0u);
    u32 zx = 0;
    u32 zy = 0;
    std::memcpy(&zx, &zero_vec->x, sizeof(zx));
    std::memcpy(&zy, &zero_vec->y, sizeof(zy));

    for (s32 i = 0; i < kNumMaterials; ++i) {
        Values* obj = &mMaterialTable[i];
        botw::GuestLocal<be<s32>> mat_idx(i);
        const char* mat_name = botw::abi::call<const char*>(kMaterialToTextFn, mat_idx.ptr());
        botw::GuestLocal<sead::SafeString> obj_name(mat_name);
        mMaterialTablePList.addObj(obj, *obj_name);

        for (s32 j = 0; j < kNumMaterials; ++j) {
            botw::GuestLocal<be<s32>> target_idx(j);
            const char* target_name =
                botw::abi::call<const char*>(kMaterialToTextFn, target_idx.ptr());
            agl::utl::Parameter<sead::Vector2f>* param = &obj->values[j];
            botw::GuestLocal<sead::SafeString> key_name(target_name);
            botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102cc728u));
            botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, param, key_name.ptr(),
                                  key_name.ptr(), meta.ptr(), obj);
            std::memcpy(&param->mValue.x, &zx, sizeof(zx));
            std::memcpy(&param->mValue.y, &zy, sizeof(zy));
        }
    }

    botw::abi::call<void>(kApplyArchiveMaterialFn, this, arch_copy.ptr());
#else
    (void)heap;
    (void)archive;
#endif
}

void MaterialTable::loadSubMaterialTable(sead::Heap* heap, agl::utl::ResParameterArchive* archive) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> arch_copy;
    arch_copy->mData = archive->mData;
    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cca2cu));
        mSubMaterialTablePIO.addList(&mSubMaterialTablePList, *name);
    }

    auto* root_list = detail::getRootList(*archive);
    auto* lists = detail::getLists(root_list);

    botw::GuestLocal<sead::SafeString> heap_name(sead::SafeString::fromGuestAddr(0x102cc9d4u));
    auto* str_heap =
        botw::abi::call<sead::Heap*>(kFrameHeapCreateFn, 0u, heap_name.ptr(), heap, 4u, 1u, 0u);

    botw::GuestLocal<sead::FixedSafeString<32>> default_str;
    initSubMaterialTableObj(&mSubMaterialTablePList, mSubMaterialTable, &lists[0], str_heap,
                            default_str.ptr());

    const u32 num_lists = root_list->getNumLists();
    if (num_lists >= 2u) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cc9f4u));
        mSubMaterialTablePIO.addList(&mSoundSubMaterialTablePList, *name);
        // The game reads the first list again, not the second one.
        initSubMaterialTableObj(&mSoundSubMaterialTablePList, mSoundSubMaterialTable, &lists[0],
                                str_heap, default_str.ptr());
    }

    if (num_lists >= 3u) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cca0cu));
        mSubMaterialTablePIO.addList(&mSoundMatchingSubMaterialTablePList, *name);
        initSubMaterialTableObj(&mSoundMatchingSubMaterialTablePList,
                                mSoundMatchingSubMaterialTable, &lists[2], str_heap,
                                default_str.ptr());
    }

    auto* hv = reinterpret_cast<const detail::HeapView*>(str_heap);
    const u32 adjust_fn = *botw::guest_to_host<be<u32>>(hv->mVtable.raw() + 0x2cu);
    botw::abi::call<void>(adjust_fn, str_heap);

    botw::abi::call<void>(kApplyArchiveSubMaterialFn, this, arch_copy.ptr());
#else
    (void)heap;
    (void)archive;
#endif
}

BOTW_EXPORT(0x034c6e08, &MaterialTable::loadMaterialTable);
BOTW_EXPORT(0x034c6ff4, &MaterialTable::loadSubMaterialTable);

} // namespace ksys::phys
