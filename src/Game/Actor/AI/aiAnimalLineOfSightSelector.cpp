// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalLineOfSightSelector.h"

#include <limits>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

bool queryLineOfSight(void* nav, void* los_cfg, const sead::Vector3f* target_pos, s32 gear,
                      f32 arg_f2) {
    u32 row = static_cast<u32>(fieldAt<be<u32>>(los_cfg, 0xb8u));
    const u32 table = static_cast<u32>(fieldAt<be<u32>>(los_cfg, 0xf4u));
    f32 scale{};
    if (gear == 0 || table == 0u) {
        scale = static_cast<f32>(botw::global_at<be<f32>, 0x1054d580u>());
    } else {
        const s32 count = static_cast<s32>(fieldAt<be<u32>>(los_cfg, 0xf8u));
        if (static_cast<s32>(row) >= count)
            row = 0u;
        const u32 addr = table + (row << 5) + (static_cast<u32>(gear) << 3) - 4u;
        scale = static_cast<f32>(*ptrFromGuest<const be<f32>>(addr));
    }
    const f32 dist = scale * static_cast<f32>(fieldAt<be<f32>>(los_cfg, 0xecu));
    return botw::abi::call<u32>(0x02b836ccu, dist, arg_f2, 0u, nav, target_pos) != 0u;
}

} // namespace

bool AnimalLineOfSightSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2ccu, 0x1048b2d0u, 0x100ca1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca180u>>(type);
}

bool AnimalLineOfSightSelector::init_(sead::Heap* heap) { return true; }

void AnimalLineOfSightSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    void* los_cfg = virtualCall<void*>(rawPtr(mActor), 0xe8u, 131u);
    void* target_info = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
    if (nav == nullptr || los_cfg == nullptr || target_info == nullptr) {
        aiSetFailed(this);
        return;
    }

    fieldAt<u8>(this, 0x40u) = 1u;
    fieldAt<be<f32>>(this, 0x3cu) = -1.0f;
    const f32 restrict_frames = static_cast<f32>(*rawPtr(mGearUpRestrictionFrames_s));
    fieldAt<be<f32>>(this, 0x38u) = restrict_frames;
    fieldAt<be<f32>>(this, 0x34u) = restrict_frames;

    botw::GuestLocal<sead::Vector3f> target_pos;
    fieldAt<be<u32>>(target_pos.ptr(), 0x0u) = fieldAt<be<u32>>(target_info, 0x34u);
    fieldAt<be<u32>>(target_pos.ptr(), 0x4u) = fieldAt<be<u32>>(target_info, 0x38u);
    fieldAt<be<u32>>(target_pos.ptr(), 0x8u) = fieldAt<be<u32>>(target_info, 0x3cu);

    s32 gear = static_cast<s32>(*rawPtr(mStartGear_s));
    while (gear > static_cast<s32>(*rawPtr(mMinGear_s))) {
        const s32 clamped_gear = gear > 0 ? gear : 1;
        if (queryLineOfSight(nav, los_cfg, target_pos.ptr(), clamped_gear, -1.0f))
            break;
        --gear;
    }

    switch (static_cast<u32>(gear)) {
    case 1u:
        aiChangeChildRaw(this, rodataStr<0x100ca20cu>("Gear1"), params);
        break;
    case 2u:
        aiChangeChildRaw(this, rodataStr<0x100ca214u>("Gear2"), params);
        break;
    case 3u:
        aiChangeChildRaw(this, rodataStr<0x100ca21cu>("Gear3"), params);
        break;
    case 4u:
        aiChangeChildRaw(this, rodataStr<0x100ca224u>("Gear4"), params);
        break;
    default:
        aiChangeChildRaw(this, rodataStr<0x100ca20cu>("Gear1"), params);
        gear = 1;
        aiSetFailed(this);
        break;
    }
    fieldAt<be<s32>>(this, 0x44u) = gear;
}

void AnimalLineOfSightSelector::calc_() {
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    void* los_cfg = virtualCall<void*>(rawPtr(mActor), 0xe8u, 131u);
    void* target_info = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
    if (nav == nullptr || los_cfg == nullptr || target_info == nullptr) {
        aiSetFailed(this);
        return;
    }

    if (fieldAt<u8>(this, 0x40u) != 0u) {
        botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x34u));
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x34u)) >
              std::numeric_limits<f32>::epsilon())) {
            fieldAt<u8>(this, 0x40u) = 0u;
        }
    }

    botw::GuestLocal<sead::Vector3f> target_pos;
    fieldAt<be<u32>>(target_pos.ptr(), 0x0u) = fieldAt<be<u32>>(target_info, 0x34u);
    fieldAt<be<u32>>(target_pos.ptr(), 0x4u) = fieldAt<be<u32>>(target_info, 0x38u);
    fieldAt<be<u32>>(target_pos.ptr(), 0x8u) = fieldAt<be<u32>>(target_info, 0x3cu);

    const s32 cur_gear = static_cast<s32>(fieldAt<be<s32>>(this, 0x44u));
    const bool cur_ok = queryLineOfSight(nav, los_cfg, target_pos.ptr(), cur_gear, 10.0f);
    if (!cur_ok) {
        botw::abi::call<void>(0x024d51c0u, this);
    } else if (fieldAt<u8>(this, 0x40u) == 0u &&
               queryLineOfSight(nav, los_cfg, target_pos.ptr(), cur_gear + 1, 10.0f)) {
        botw::abi::call<void>(0x024d5310u, this);
    }

    auto* child = vcallGetCurrentChild();
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
        return;

    if (!aiIsChildFinished(child))
        aiSetFailed(this);
    else
        aiSetFinished(this);
}

void AnimalLineOfSightSelector::leave_() {}

void AnimalLineOfSightSelector::loadParams_() {
    getStaticParam(&mStartGear_s, "StartGear");
    getStaticParam(&mMinGear_s, "MinGear");
    getStaticParam(&mMaxGear_s, "MaxGear");
    getStaticParam(&mGearUpRestrictionFrames_s, "GearUpRestrictionFrames");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024d5f14, &AnimalLineOfSightSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d4dc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d4e1c, &AnimalLineOfSightSelector::init_);
BOTW_EXPORT(0x024d4e24, &AnimalLineOfSightSelector::enter_);
BOTW_EXPORT(0x024d5468, &AnimalLineOfSightSelector::calc_);
BOTW_EXPORT(0x024d5790, &AnimalLineOfSightSelector::leave_);
BOTW_EXPORT(0x024d5794, &AnimalLineOfSightSelector::loadParams_);

} // namespace uking::ai
