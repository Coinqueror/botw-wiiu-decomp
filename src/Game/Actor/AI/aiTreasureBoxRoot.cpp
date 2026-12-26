// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTreasureBoxRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

bool TreasureBoxRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0b8u, 0x1048e0bcu, 0x1016ba40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ba30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ba20u>>(type);
}

void TreasureBoxRoot::calc_() {
    void* actor = rawPtr(mActor);
    const char* buried_str = rodataStr<0x1016ba9cu>("地中");
    if (props::isCurrentChild(this, buried_str) && mGroundCheckActive == 0u) {
        const u32 active = botw::abi::call<u32>(0x02952f04u, actor, 1u, 1.0f, 1.0f);
        mGroundCheckActive = static_cast<u8>(active);
        if (active != 0u) {
            void* root_actor = rawPtr(mActor);
            const u32 flags = static_cast<u32>(fieldAt<be<u32>>(root_actor, 0x364u));
            fieldAt<be<u32>>(root_actor, 0x364u) = flags & ~0x20u;
        }
    }

    const bool grabbed = props::hasPhysicsHolder(actor);
    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10467be0u>());
    const u32 mgr_state = (mgr != nullptr) ? botw::abi::call<u32>(0x02e2a0d4u, mgr) : 0u;
    if ((!grabbed || mgr_state == 0u) && mIsEmerging == 0u)
        return;

    if (!props::isCurrentChild(this, buried_str))
        return;

    if (mgr != nullptr)
        botw::abi::call<void>(0x02e2a178u, mgr);
    mIsEmerging = 1u;

    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    botw::GuestLocal<sead::Vector3f> pos;
    *pos.ptr() = zero_vec;
    *pos.ptr() = props::readActorPos(actor);

    botw::GuestLocal<sead::Vector3f> dir;
    *dir.ptr() = zero_vec;

    const u32 dug_out = botw::abi::call<u32>(0x0293e69cu, this, pos.ptr(), dir.ptr(), 1u,
                                             static_cast<f32>(*rawPtr(mInGroundOffsetY_s)),
                                             static_cast<f32>(*rawPtr(mInGroundScale_s)));

    if (mDigOutPlayed == 0u) {
        botw::GuestLocal<LocalStorage<0x10>> handle;
        std::memset(handle.ptr(), 0, sizeof(*handle.ptr()));
        botw::abi::call<void>(0x0383e968u, actor, rodataStr<0x1016baa4u>("DigOut"), 2u,
                              handle.ptr());
        botw::abi::call<void>(0x0383f3d8u, handle.ptr(), pos.ptr());
        mDigOutPlayed = 1u;
    }

    const f32 jump_power = static_cast<f32>(*rawPtr(mJumpPower_s));
    const auto& up = botw::global_at<sead::Vector3f, 0x10549de8u>();
    const f32 jx = static_cast<f32>(up.x) * jump_power;
    const f32 jy = static_cast<f32>(up.y) * jump_power;
    const f32 jz = static_cast<f32>(up.z) * jump_power;

    void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u));
    if (phys == nullptr)
        return;

    if (dug_out == 0u) {
        botw::abi::call<void>(0x0293dfb0u, this);
        return;
    }

    const sead::Vector3f cur_pos = props::readActorPos(actor);
    botw::GuestLocal<sead::Vector3f> target_pos;
    target_pos->x = static_cast<f32>(cur_pos.x) + jx;
    target_pos->y = static_cast<f32>(cur_pos.y) + jy;
    target_pos->z = static_cast<f32>(cur_pos.z) + jz;

    constexpr f32 kEpsilon = 1.1920928955078125e-7f; // 0x34000000
    botw::abi::call<void>(0x0348a4bcu, phys, target_pos.ptr(), 0u, kEpsilon);

    if (static_cast<bool>(*rawPtr(mDebugDraw_s))) {
        botw::GuestLocal<sead::Vector3f> dbg_pos;
        *dbg_pos.ptr() = zero_vec;
        *dbg_pos.ptr() = props::readActorPos(actor);
        botw::abi::call<void>(0x034898ecu, phys, dbg_pos.ptr());
    }
}

void TreasureBoxRoot::leave_() {}

void TreasureBoxRoot::loadParams_() {
    getStaticParam(&mInGroundOffsetY_s, "InGroundOffsetY");
    getStaticParam(&mInGroundScale_s, "InGroundScale");
    getStaticParam(&mOnGroundOffsetY_s, "OnGroundOffsetY");
    getStaticParam(&mOnGroundScale_s, "OnGroundScale");
    getStaticParam(&mJumpPower_s, "JumpPower");
    getStaticParam(&mDebugDraw_s, "DebugDraw");
    getMapUnitParam(&mIsInGround_m, "IsInGround");
    getMapUnitParam(&mEnableRevival_m, "EnableRevival");
}

bool TreasureBoxRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) != 0x03000007u)
        return false;
    if (!static_cast<bool>(*rawPtr(mEnableRevival_m))) {
        botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);
    } else {
        botw::abi::call<void>(0x0379f010u, rawPtr(mActor), 1u, 0u);
    }
    return true;
}

BOTW_EXPORT(0x0293ef7c, &TreasureBoxRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0293df3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0293e9b4, &TreasureBoxRoot::calc_);
BOTW_EXPORT(0x0293ec98, &TreasureBoxRoot::leave_);
BOTW_EXPORT(0x0293ec9c, &TreasureBoxRoot::loadParams_);
BOTW_EXPORT(0x0293edd0, &TreasureBoxRoot::handleMessage_);

} // namespace uking::ai
