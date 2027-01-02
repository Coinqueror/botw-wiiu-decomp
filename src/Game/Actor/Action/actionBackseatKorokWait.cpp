// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackseatKorokWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct BackseatKorokMtx33 {
    be<f32> m[3][3];
};
BOTW_CHECK_SIZE(BackseatKorokMtx33, 0x24);

struct BackseatKorokMtx34 {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(BackseatKorokMtx34, 0x30);

inline bool sameKorokSafeString(void* as_entry, sead::SafeString& target) {
    detail::vcallAt<void>(as_entry, 0x04, 0x1c);
    detail::vcallAt<void>(as_entry, 0x04, 0x1c);
    target.callAssureTermination();
    const u32 lhs_ea = detail::readField<u32>(as_entry, 0x00);
    const u32 rhs_ea = detail::readField<u32>(&target, 0x00);
    if (lhs_ea == rhs_ea)
        return true;
    const u8 term = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 lc = detail::readGuest<u8>(lhs_ea + i);
        const u8 rc = detail::readGuest<u8>(rhs_ea + i);
        if (lc != rc)
            return false;
        if (lc == term)
            return true;
    }
    return false;
}

inline void playKorokAS(BackseatKorokWait* self, sead::SafeString& name, f32 blend_time) {
    name.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, self, name.cstr(), 0u, 0u, 0u, blend_time);
}

} // namespace

BackseatKorokWait* BackseatKorokWait::construct(BackseatKorokWait* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BackseatKorokWait*>(detail::allocObject(0x3cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1001fdacu);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    for (s32 off = 0x18; off < 0x38; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u8>(self, 0x38, 0u);
    return self;
}

bool BackseatKorokWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487804u, 0x10487808u, 0x1001fd00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001fcf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001fce0u>>(type);
}

void BackseatKorokWait::leave_() {}

void BackseatKorokWait::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos{};
    detail::writeField<u32>(actor_pos.ptr(), 0x00, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(actor_pos.ptr(), 0x04, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(actor_pos.ptr(), 0x08, detail::readField<u32>(actor, 0x224));

    const void* player_pos_src = botw::abi::call<const void*>(0x02b62a40u);
    botw::GuestLocal<sead::Vector3f> player_pos{};
    detail::copyWords(player_pos.ptr(), player_pos_src, 3u);

    const f32 neg_one = detail::readGlobal<f32>(0x1001fd40u);
    if (detail::readField<u8>(this, 0x38) != 0u) {
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), player_pos.ptr());
        if (dist > static_cast<f32>(*detail::ptrOf(mAppearDist_s))) {
            detail::writeField<u8>(this, 0x38, 0u);
            void* as_entry = botw::abi::call<void*>(
                0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
            if (sameKorokSafeString(as_entry, mWaitASName_s))
                playKorokAS(this, mAppearASName_s, neg_one);
        }
    } else {
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), player_pos.ptr());
        if (dist < static_cast<f32>(*detail::ptrOf(mDisappearDist_s))) {
            detail::writeField<u8>(this, 0x38, 1u);
            playKorokAS(this, mDisappearASName_s, neg_one);
        }
    }

    void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
    void* as_entry = botw::abi::call<void*>(0x0370e458u, as_ctrl, 0u, 0u);
    if (detail::readField<u8>(this, 0x38) != 0u) {
        if (sameKorokSafeString(as_entry, mDisappearASName_s)) {
            botw::abi::call<void>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                  0u);
        }
    } else {
        bool handled = false;
        if (sameKorokSafeString(as_entry, mDisappearASName_s) &&
            botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            playKorokAS(this, mAppearASName_s, neg_one);
            handled = true;
        }
        if (!handled) {
            void* as_entry2 = botw::abi::call<void*>(
                0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
            if (sameKorokSafeString(as_entry2, mAppearASName_s) &&
                botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                playKorokAS(this, mWaitASName_s, neg_one);
            }
        }
    }

    const f32 zero = detail::readGlobal<f32>(0x1001fcdcu);
    botw::GuestLocal<sead::Vector3f> to_player{};
    to_player->x = static_cast<f32>(player_pos->x) - static_cast<f32>(actor_pos->x);
    to_player->y = zero;
    to_player->z = static_cast<f32>(player_pos->z) - static_cast<f32>(actor_pos->z);

    void* cur_actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> forward{};
    detail::writeField<u32>(forward.ptr(), 0x00, detail::readField<u32>(cur_actor, 0x200));
    forward->y = zero;
    detail::writeField<u32>(forward.ptr(), 0x08, detail::readField<u32>(cur_actor, 0x220));

    botw::GuestLocal<sead::Vector3f> axis{};
    botw::GuestLocal<be<f32>> angle{};
    botw::abi::call<void>(0x037cd9b8u, axis.ptr(), angle.ptr(), forward.ptr(), to_player.ptr(),
                          detail::globalPtr(0x10549de8u));

    const f32 dt1 = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    const f32 blend = botw::abi::call<f32>(0x0202356cu, detail::readGlobal<f32>(0x1001fd44u), dt1);
    const f32 turn_y = (static_cast<f32>(*angle) * (detail::readGlobal<f32>(0x1001fd48u) - blend)) *
                       static_cast<f32>(axis->y);
    const f32 dt2 = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));

    botw::GuestLocal<sead::Vector3f> rot{};
    rot->x = zero * dt2;
    rot->y = turn_y * dt2;
    rot->z = zero * dt2;

    botw::GuestLocal<BackseatKorokMtx33> rot_mtx{};
    botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), rot.ptr());

    botw::GuestLocal<BackseatKorokMtx34> mtx{};
    detail::copyWords(mtx.ptr(), detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), 12u);
    botw::abi::call<void>(0x03c6fe90u, mtx.ptr(), rot_mtx.ptr(), mtx.ptr());
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x2ac, mtx.ptr(), 0u, 1u);
}

void BackseatKorokWait::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getStaticParam(&mAppearASName_s, "AppearASName");
    getStaticParam(&mDisappearASName_s, "DisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

bool BackseatKorokWait::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_2 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb94, static_cast<u32>(0u));
        return true;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x1001fd30u));
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_3 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb94, static_cast<u32>(0u));
        return true;
    }
}

BOTW_EXPORT(0x020f9ac0, &BackseatKorokWait::construct);
BOTW_EXPORT(0x020f9c28, &BackseatKorokWait::init_);
BOTW_EXPORT(0x020f9e38, &BackseatKorokWait::calc_);
BOTW_EXPORT(0x020fa800, &BackseatKorokWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020f9bd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020fa614, &BackseatKorokWait::leave_);
BOTW_EXPORT(0x020fa618, &BackseatKorokWait::loadParams_);

} // namespace uking::action
