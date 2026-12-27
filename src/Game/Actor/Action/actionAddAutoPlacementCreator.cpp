// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddAutoPlacementCreator.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

bool AddAutoPlacementCreator::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487280u, 0x1048727cu, 0x10014e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014e60u>>(type);
}

void AddAutoPlacementCreator::loadParams_() {
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mActorName_m, "ActorName");
    getMapUnitParam(&mShape_m, "Shape");
}

void AddAutoPlacementCreator::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (mIsAdded != 0u)
        return;

    constexpr f32 kTolerance = 0.01f;
    constexpr f32 kExtraRange = 100.0f;
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::SafeString> sphere_name(sead::SafeString::fromGuestAddr(0x10014eb0u));
    botw::GuestLocal<sead::SafeString> box_name(sead::SafeString::fromGuestAddr(0x10014eacu));

    s32 shape_type = 0;
    if (ui_detail::safeStringEqual(mShape_m, *sphere_name)) {
        const f32 scale_x = detail::readField<f32>(actor, 0x274);
        const f32 scale_z = detail::readField<f32>(actor, 0x27c);
        const f32 diff = scale_x - scale_z;
        if (diff < -kTolerance || diff > kTolerance) {
            botw::GuestLocal<sead::SafeString> msg(sead::SafeString::fromGuestAddr(0x10014eb8u));
            botw::abi::call<void>(0x033a2d50u, actor, msg.ptr(), 0u);
            return;
        }
    } else if (ui_detail::safeStringEqual(mShape_m, *box_name)) {
        shape_type = 1;
    } else {
        botw::GuestLocal<sead::SafeString> msg(sead::SafeString::fromGuestAddr(0x10014ef8u));
        botw::abi::call<void>(0x033a2d50u, actor, msg.ptr(), 0u);
        return;
    }

    botw::GuestLocal<sead::Vector3f> rot_axis;
    botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(actor, 0x1f8),
                          detail::globalPtr(0x10549de8u), rot_axis.ptr());
    const f32 rot_diff = static_cast<f32>(rot_axis->y) - 1.0f;
    if (rot_diff < -kTolerance || rot_diff > kTolerance) {
        botw::GuestLocal<sead::SafeString> msg(sead::SafeString::fromGuestAddr(0x10014f20u));
        botw::abi::call<void>(0x033a2d50u, actor, msg.ptr(), 0u);
        return;
    }

    void* creator_mgr = detail::readGlobalPtr(0x10463578u);
    if (!creator_mgr)
        return;
    if (botw::abi::call<u32>(0x029fca30u, creator_mgr, actor, &mActorName_m,
                             static_cast<s32>(*detail::ptrOf(mCount_m)), shape_type) == 0u) {
        return;
    }

    f32 draw_dist_sq = detail::readField<f32>(actor, 0x284);
    if (draw_dist_sq < 0.0f)
        draw_dist_sq = 0.0f;
    const f32 draw_dist = (draw_dist_sq > 0.0f)
                              ? std::fma(detail::invSqrt(draw_dist_sq), draw_dist_sq, kExtraRange)
                              : kExtraRange;
    detail::writeField<f32>(actor, 0x284, draw_dist * draw_dist);
    mIsAdded = 1u;
}

void AddAutoPlacementCreator::leave_() {
    if (mIsAdded == 0u)
        return;
    if (void* creator_mgr = detail::readGlobalPtr(0x10463578u))
        botw::abi::call<void>(0x029fcb58u, creator_mgr, detail::ptrOf(mActor));
    mIsAdded = 0u;
}

BOTW_EXPORT(0x020b4398, &AddAutoPlacementCreator::leave_);
BOTW_EXPORT(0x020b3ff8, &AddAutoPlacementCreator::enter_);
BOTW_EXPORT(0x020b43ec, &AddAutoPlacementCreator::loadParams_);
BOTW_EXPORT(0x020b3f9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b4574, &AddAutoPlacementCreator::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
