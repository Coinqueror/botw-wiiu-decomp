// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackseatKorokLight.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

namespace {

void initDefaultSafeString(sead::SafeString* str) {
#if BOTW_GUEST_LAYOUT
    str->mStringTop = gptr<const char>::from_raw(0x10263a00u);
    str->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    str->mStringTop = "";
#endif
}

s32 findModelPartIndex(void* model, const char* part_name) {
    const botw::GuestLocal<sead::SafeString> name(part_name);
    return botw::abi::call<s32>(0x039860ecu, model, name.ptr());
}

void setModelPartVisible(void* model, s32 packed_idx, s32 visible) {
    const s32 slot = packed_idx >> 16;
    const u32 count = detail::readField<u32>(model, 0x1cu);
    void* entry = nullptr;
    if (static_cast<u32>(slot) < count) {
        void* entries = detail::readPtr(model, 0x24u);
        entry = detail::readPtr(entries, static_cast<u32>(slot) * 4u);
    }
    void* obj = detail::readPtr(entry, 0x0u);
    detail::vcallAt<void>(obj, 0x74u, 0x1b4u, static_cast<s32>(static_cast<s16>(packed_idx)),
                          visible);
}

struct LocalRandom {
    u8 state[16];
};

struct Matrix34f {
    be<f32> m[3][4];
};

f32 readWorldTimeScale() {
    void* world_param = detail::readGlobalPtr(0x1047c258u);
    const u32 idx = botw::abi::call<u32>(0x020077c4u);
    const u32 mode = detail::readGlobal<u32>(0x1054aba0u + idx * 4u);
    const u32 off = (mode < 3u) ? (0xc0u + mode * 4u) : 0xc0u;
    return static_cast<f32>(*detail::readPtr<be<f32>>(world_param, static_cast<s32>(off)));
}

} // namespace

BackseatKorokLight* BackseatKorokLight::construct(BackseatKorokLight* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BackseatKorokLight*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001fbdcu);
    self->mAppearDist_s = nullptr;
    self->mDisappearDist_s = nullptr;
    initDefaultSafeString(&self->mGroundWaitASName_s);
    initDefaultSafeString(&self->mGroundAppearASName_s);
    initDefaultSafeString(&self->mGroundDisappearASName_s);
    initDefaultSafeString(&self->mFlyWaitASName_s);
    initDefaultSafeString(&self->mFlyAppearASName_s);
    initDefaultSafeString(&self->mFlyDisappearASName_s);
    initDefaultSafeString(&self->mPlacementType_m);
    self->mFlag52 = 0u;
    self->mIsVisible = 1u;
    self->mIsGround = 1u;
    return self;
}

void BackseatKorokLight::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x54) != 1u) {
        const f32 ax = detail::readField<f32>(actor, 0x204);
        const f32 az = detail::readField<f32>(actor, 0x224);
        void* player_pos = botw::abi::call<void*>(0x02b62a40u);
        const f32 px = detail::readField<f32>(player_pos, 0x00);
        const f32 pz = detail::readField<f32>(player_pos, 0x08);
        const f32 dz = az - pz;
        const f32 dx = ax - px;
        const f32 dist_sq = std::fma(dx, dx, dz * dz);
        const f32 dis = static_cast<f32>(*detail::ptrOf(mDisappearDist_s));
        detail::writeField<u8>(this, 0x51, (dist_sq < dis * dis) ? 1u : 0u);
        const f32 app = static_cast<f32>(*detail::ptrOf(mAppearDist_s));
        if (dist_sq > app * app) {
            detail::writeField<u8>(this, 0x52, 1u);
            void* act2 = detail::ptrOf(mActor);
            detail::writeField<u32>(act2, 0x364, detail::readField<u32>(act2, 0x364) & ~0x20u);
        } else {
            detail::writeField<u8>(this, 0x52, 0u);
        }
    }

    void* act3 = detail::ptrOf(mActor);
    detail::writeField<f32>(this, 0x58, detail::readField<f32>(act3, 0x214));
    detail::writeField<f32>(this, 0x54, detail::readField<f32>(act3, 0x204));
    detail::writeField<f32>(this, 0x5c, detail::readField<f32>(act3, 0x224));
    const f32 blend = detail::readGlobal<f32>(0x1001fb28u);
    if (detail::readField<u8>(this, 0x50) != 0u) {
        detail::vcallAt<void>(&mGroundWaitASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mGroundWaitASName_s, 0), 0u, 0u,
                              0u, blend);
    } else {
        detail::vcallAt<void>(&mFlyWaitASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mFlyWaitASName_s, 0), 0u, 0u, 0u,
                              blend);
    }
}

bool BackseatKorokLight::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877fcu, 0x10487800u, 0x1001fac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001fab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001faa8u>>(type);
}

void BackseatKorokLight::leave_() {}

void BackseatKorokLight::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mGroundWaitASName_s, "GroundWaitASName");
    getStaticParam(&mGroundAppearASName_s, "GroundAppearASName");
    getStaticParam(&mGroundDisappearASName_s, "GroundDisappearASName");
    getStaticParam(&mFlyWaitASName_s, "FlyWaitASName");
    getStaticParam(&mFlyAppearASName_s, "FlyAppearASName");
    getStaticParam(&mFlyDisappearASName_s, "FlyDisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

bool BackseatKorokLight::init_(sead::Heap* heap) {
    (void)heap;
    const botw::GuestLocal<sead::SafeString> ground(horse_detail::rodataStr<0x1001fad8u>("Ground"));
    const bool is_ground = horse_detail::safeStringEqual(mPlacementType_m, *ground);
    mIsGround = is_ground ? 1u : 0u;

    void* model = detail::readPtr(detail::ptrOf(mActor), 0x330u);
    if (model != nullptr) {
        const s32 idx_l002 = findModelPartIndex(
            model, horse_detail::rodataStr<0x1001fae0u>("Mt_Korogu_PlantL_C_002"));
        const s32 idx_l000 = findModelPartIndex(
            model, horse_detail::rodataStr<0x1001faf8u>("Mt_Korogu_PlantL_C_000"));
        const s32 idx_r000 = findModelPartIndex(
            model, horse_detail::rodataStr<0x1001fb10u>("Mt_Korogu_PlantR_C_000"));
        if (static_cast<u8>(mIsGround) != 0u) {
            botw::GuestLocal<LocalRandom> rng;
            botw::abi::call<void>(0x030c4938u, rng.ptr());
            const u32 variant = botw::abi::call<u32>(0x030c499cu, rng.ptr()) & 3u;
            setModelPartVisible(model, idx_l000, variant < 2u ? 1 : 0);
            setModelPartVisible(model, idx_r000, (variant == 0u || variant == 2u) ? 1 : 0);
            setModelPartVisible(model, idx_l002, 0);
        } else {
            setModelPartVisible(model, idx_l000, 0);
            setModelPartVisible(model, idx_r000, 0);
            setModelPartVisible(model, idx_l002, 1);
        }
        model = detail::readPtr(detail::ptrOf(mActor), 0x330u);
    }
    if (model != nullptr) {
        botw::abi::call<void>(0x03986efcu, model, 0, -1);
    }
    return true;
}

void BackseatKorokLight::calc_() {
    void* actor = detail::ptrOf(mActor);
    const auto* pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
    const f32 px = static_cast<f32>(pos->x);
    const f32 pz = static_cast<f32>(pos->z);
    const f32 dx = static_cast<f32>(mPos.x) - px;
    const f32 dz = static_cast<f32>(mPos.z) - pz;
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    const f32 disappear_dist = static_cast<f32>(*detail::ptrOf(mDisappearDist_s));
    const f32 appear_dist = static_cast<f32>(*detail::ptrOf(mAppearDist_s));
    mIsVisible = (dist_sq < disappear_dist * disappear_dist) ? 1u : 0u;
    mFlag52 = (dist_sq > appear_dist * appear_dist) ? 1u : 0u;

    void* as_list = detail::readPtr(actor, 0x394u);
    const bool is_ground = static_cast<u8>(mIsGround) != 0u;
    const sead::SafeString* wait_as = is_ground ? &mGroundWaitASName_s : &mFlyWaitASName_s;
    const sead::SafeString* appear_as = is_ground ? &mGroundAppearASName_s : &mFlyAppearASName_s;
    const sead::SafeString* disappear_as =
        is_ground ? &mGroundDisappearASName_s : &mFlyDisappearASName_s;

    if (botw::abi::call<u32>(0x0370e3bcu, as_list, 0u, 0u) != 0u) {
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
        const botw::GuestLocal<sead::SafeString> local_as(cur_as->cstr());
        if (horse_detail::safeStringEqual(*local_as, *disappear_as)) {
            u32 flags = detail::readField<u32>(actor, 0x364u) | 0x20u;
            detail::writeField<u32>(actor, 0x364u, flags);
            if (static_cast<u8>(mFlag52) != 0u) {
                detail::writeField<u32>(actor, 0x364u, flags & ~0x20u);
                appear_as->callAssureTermination();
                botw::abi::call<void>(0x037946f0u, this, appear_as->cstr(), 0u, 0u, 0u, -1.0f);
            }
        } else if (horse_detail::safeStringEqual(*local_as, *appear_as)) {
            wait_as->callAssureTermination();
            botw::abi::call<void>(0x037946f0u, this, wait_as->cstr(), 0u, 0u, 0u, -1.0f);
        }
    } else if (static_cast<u8>(mIsVisible) != 0u) {
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
        if (horse_detail::safeStringEqual(*cur_as, *wait_as)) {
            disappear_as->callAssureTermination();
            botw::abi::call<void>(0x037946f0u, this, disappear_as->cstr(), 0u, 0u, 0u, -1.0f);
        }
    }

    if (static_cast<u8>(mIsVisible) != 0u)
        return;

    botw::GuestLocal<sead::Vector3f> to_target;
    to_target->x = px - static_cast<f32>(mPos.x);
    to_target->y = 0.0f;
    to_target->z = pz - static_cast<f32>(mPos.z);

    botw::GuestLocal<sead::Vector3f> front;
    front->x = detail::readField<f32>(actor, 0x200u);
    front->y = 0.0f;
    front->z = detail::readField<f32>(actor, 0x220u);

    botw::GuestLocal<sead::Vector3f> axis;
    botw::GuestLocal<be<f32>> angle;
    botw::abi::call<void>(0x037cd9b8u, axis.ptr(), angle.ptr(), front.ptr(), to_target.ptr(),
                          detail::globalPtr<void>(0x10549de8u));

    const f32 scale1 = readWorldTimeScale();
    const f32 factor = 1.0f - botw::abi::call<f32>(0x0202356cu, 0.9f, scale1);
    const f32 rot_y = static_cast<f32>(*angle) * factor * static_cast<f32>(axis->y);
    const f32 scale2 = readWorldTimeScale();

    botw::GuestLocal<sead::Vector3f> rot_vec;
    rot_vec->x = 0.0f * scale2;
    rot_vec->y = rot_y * scale2;
    rot_vec->z = 0.0f * scale2;

    botw::GuestLocal<Matrix34f> rot_mtx;
    botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), rot_vec.ptr());

    botw::GuestLocal<Matrix34f> actor_mtx;
    for (s32 r = 0; r < 3; ++r) {
        for (s32 c = 0; c < 4; ++c) {
            actor_mtx->m[r][c] = detail::readField<f32>(actor, 0x1f8 + (r * 4 + c) * 4);
        }
    }
    botw::abi::call<void>(0x03c6fe90u, actor_mtx.ptr(), rot_mtx.ptr(), actor_mtx.ptr());
    detail::vcallAt<void>(actor, 0xe8u, 0x2acu, actor_mtx.ptr(), 0u, 1u);
}

BOTW_EXPORT(0x020f89a4, &BackseatKorokLight::construct);
BOTW_EXPORT(0x020f8b34, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020f8b88, &BackseatKorokLight::init_);
BOTW_EXPORT(0x020f9050, &BackseatKorokLight::enter_);
BOTW_EXPORT(0x020f91f8, &BackseatKorokLight::calc_);
BOTW_EXPORT(0x020f97b8, &BackseatKorokLight::leave_);
BOTW_EXPORT(0x020f97bc, &BackseatKorokLight::loadParams_);
BOTW_EXPORT(0x020f9a04, &BackseatKorokLight::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
