// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physParamSet.h"

#include <new>

#include "KingSystem/Physics/RigidBody/physRigidBodySetParam.h"
#include "KingSystem/Physics/System/physCharacterControllerParam.h"
#include "KingSystem/Physics/System/physContactInfoParam.h"
#include "KingSystem/Physics/System/physParamParse.h"

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
constexpr u32 kSearchListIndexFn = 0x03adf278u;
constexpr u32 kSupportBoneParamCtor = 0x0381b63cu;
constexpr u32 kRagdollParamCtor = 0x03814620u;
constexpr u32 kClothSetParamCtor = 0x0380a3e0u;
constexpr u32 kClothSetParamParse = 0x0380a680u;
constexpr u32 kEdgeRigidBodySetParamCtor = 0x038d5ad4u;
constexpr u32 kEdgeRigidBodySetParamParse = 0x038d5c2cu;
constexpr u32 kGetRigidBodySet = 0x034c8f7cu;
#endif

#if BOTW_GUEST_LAYOUT
agl::utl::ResParameterListData* findParamSetChildList(agl::utl::ResParameterListData* parent,
                                                      u32 name_rodata_addr) {
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_rodata_addr));
    const u32 hash = botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, name.ptr());
    botw::GuestLocal<agl::utl::ResParameterList> list_wrap(parent);
    const s32 idx = botw::abi::call<s32>(kSearchListIndexFn, list_wrap.ptr(), hash);
    if (idx == -1)
        return nullptr;
    return detail::getLists(parent) + static_cast<u32>(idx);
}
#endif

} // namespace

ParamSet::ParamSet()
    : use_rigid_body_set_num(0, "use_rigid_body_set_num", "use_rigid_body_set_num", "", &obj,
                             kParamS32Vtable),
      use_character_controller(false, "use_character_controller", "use_character_controller", "",
                               &obj, kParamBoolVtable),
      use_ragdoll(false, "use_ragdoll", "use_ragdoll", "", &obj, kParamBoolVtable),
      use_support_bone(false, "use_support_bone", "use_support_bone", "", &obj, kParamBoolVtable),
      use_cloth(false, "use_cloth", "use_cloth", "", &obj, kParamBoolVtable),
      use_contact_info(false, "use_contact_info", "use_contact_info", "", &obj, kParamBoolVtable),
      use_system_group_handler(true, "use_system_group_handler", "use_system_group_handler", "",
                               &obj, kParamBoolVtable),
      use_edge_rigid_body_num(0, "use_edge_rigid_body_num", "use_edge_rigid_body_num", "", &obj,
                              kParamS32Vtable) {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kVtable);
#endif
    rigid_body_sets.mBuffer = nullptr;
    rigid_body_sets.mSize = 0;
}

ParamSet* ParamSet::construct(ParamSet* self) {
    if (!self) {
#if BOTW_GUEST_LAYOUT
        self =
            botw::abi::call<ParamSet*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(ParamSet)));
        if (!self)
            return nullptr;
#else
        return new ParamSet();
#endif
    }
    new (self) ParamSet;
    return self;
}

RigidBodySetParam* ParamSet::getRigidBodySet(s32 idx) {
    return &rigid_body_sets[static_cast<u32>(idx)];
}

bool ParamSet::doParse(agl::utl::IParameterList* bphysics, agl::utl::ResParameterArchive* archive,
                       sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    auto* param_set = detail::getLists(detail::getRootList(*archive));
    if (param_set->getNumObjects() < 1)
        return false;

    detail::applyResObj(&obj, detail::getObjects(param_set));

    const s32 num_rigid_body_sets = static_cast<s32>(use_rigid_body_set_num.mValue);
    if (num_rigid_body_sets > 0) {
        auto* buf = detail::tryAllocArray<RigidBodySetParam>(detail::heapOrCurrent(heap),
                                                             num_rigid_body_sets);
        if (buf) {
            for (s32 i = 0; i < num_rigid_body_sets; ++i)
                RigidBodySetParam::construct(&buf[i]);
            rigid_body_sets.mBuffer = buf;
            rigid_body_sets.mSize = num_rigid_body_sets;
        }

        auto* rbs_list = findParamSetChildList(param_set, 0x102ccca8u);
        if (!rbs_list)
            return false;

        const u32 num_lists = rbs_list->getNumLists();
        auto* child_lists = detail::getLists(rbs_list);
        for (u32 i = 0; i < num_lists; ++i) {
            RigidBodySetParam* set = getRigidBodySet(static_cast<s32>(i));
            botw::GuestLocal<agl::utl::ResParameterList> child_wrap(&child_lists[i]);
            if (!set->parse(child_wrap.ptr(), heap))
                return false;
        }
    }

    if (use_character_controller.mValue) {
        auto* cc = botw::abi::call<CharacterControllerParam*>(
            kOperatorNewHeap, static_cast<u32>(sizeof(CharacterControllerParam)), heap, 4u);
        if (cc)
            cc = CharacterControllerParam::construct(cc);
        character_controller = cc;

        auto* cc_list = findParamSetChildList(param_set, 0x102ccc78u);
        botw::GuestLocal<agl::utl::ResParameterList> cc_wrap(cc_list);
        if (!character_controller->parse(cc_wrap.ptr(), heap))
            return false;
    }

    if (use_contact_info.mValue) {
        auto* ci = botw::abi::call<ContactInfoParam*>(
            kOperatorNewHeap, static_cast<u32>(sizeof(ContactInfoParam)), heap, 4u);
        if (ci)
            ci = ContactInfoParam::construct(ci);
        contact_info = ci;

        auto* ci_list = findParamSetChildList(param_set, 0x102cccb8u);
        botw::GuestLocal<agl::utl::ResParameterList> ci_wrap(ci_list);
        if (!contact_info->parse(ci_wrap.ptr(), heap))
            return false;
    }

    if (use_support_bone.mValue) {
        auto* sb = botw::abi::call<SupportBoneParam*>(kOperatorNewHeap, 0x34u, heap, 4u);
        if (sb)
            sb = botw::abi::call<SupportBoneParam*>(kSupportBoneParamCtor, sb);
        support_bone = sb;
        botw::GuestLocal<sead::SafeString> sb_name(sead::SafeString::fromGuestAddr(0x102ccc8cu));
        addObj(reinterpret_cast<agl::utl::IParameterObj*>(sb), *sb_name);
    }

    if (use_ragdoll.mValue) {
        auto* rg = botw::abi::call<RagdollParam*>(kOperatorNewHeap, 0x84u, heap, 4u);
        if (rg)
            rg = botw::abi::call<RagdollParam*>(kRagdollParamCtor, rg);
        ragdoll = rg;
        botw::GuestLocal<sead::SafeString> rg_name(sead::SafeString::fromGuestAddr(0x102ccc68u));
        addObj(reinterpret_cast<agl::utl::IParameterObj*>(rg), *rg_name);
    }

    if (use_cloth.mValue) {
        auto* cl = botw::abi::call<ClothSetParam*>(kOperatorNewHeap, 0x10cu, heap, 4u);
        if (cl)
            cl = botw::abi::call<ClothSetParam*>(kClothSetParamCtor, cl);
        cloth_set = cl;

        auto* cl_list = findParamSetChildList(param_set, 0x102ccc70u);
        if (cl_list) {
            botw::GuestLocal<sead::SafeString> cl_name(
                sead::SafeString::fromGuestAddr(0x102ccc70u));
            addList(reinterpret_cast<agl::utl::IParameterList*>(cl), *cl_name);
            botw::GuestLocal<agl::utl::ResParameterList> cl_wrap(cl_list);
            if (!botw::abi::call<bool>(kClothSetParamParse, cl, cl_wrap.ptr(), heap))
                return false;
        }
    }

    const s32 edge_num = static_cast<s32>(use_edge_rigid_body_num.mValue);
    if (edge_num > 0) {
        auto* edge = botw::abi::call<EdgeRigidBodySetParam*>(kOperatorNewHeap, 0x2cu, heap, 4u);
        if (edge)
            edge = botw::abi::call<EdgeRigidBodySetParam*>(kEdgeRigidBodySetParamCtor, edge);
        edge_rigid_body_set = edge;
        botw::abi::call<void>(kEdgeRigidBodySetParamParse, edge, edge_num, heap);
        botw::GuestLocal<sead::SafeString> edge_name(sead::SafeString::fromGuestAddr(0x102ccc98u));
        addList(reinterpret_cast<agl::utl::IParameterList*>(edge), *edge_name);
    }

    botw::GuestLocal<agl::utl::ResParameterList> param_set_wrap(param_set);
    applyResParameterList(param_set_wrap.ptr());

    num_rigid_bodies_with_link_matrix = 0;
    const char nul = *botw::guest_to_host<const char>(0x10263a00u);
    for (s32 set_idx = 0; set_idx < num_rigid_body_sets; ++set_idx) {
        auto* set = botw::abi::call<RigidBodySetParam*>(kGetRigidBodySet, this, set_idx);
        const s32 num_bodies = set->getNumRigidBodies();
        for (s32 body_idx = 0; body_idx < num_bodies; ++body_idx) {
            if (set->rigid_bodies[static_cast<u32>(body_idx)].link_matrix[0] != nul)
                num_rigid_bodies_with_link_matrix =
                    static_cast<s32>(num_rigid_bodies_with_link_matrix) + 1;
        }
    }

    botw::GuestLocal<sead::SafeString> self_name(sead::SafeString::fromGuestAddr(0x102cccccu));
    bphysics->addList(this, *self_name);
    return true;
#else
    (void)bphysics;
    (void)archive;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x034c89e4, &ParamSet::construct);
BOTW_EXPORT(0x034c8f98, &ParamSet::doParse);

} // namespace ksys::phys
