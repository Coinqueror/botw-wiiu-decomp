// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMetalObjectBuried.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

bool MetalObjectBuried::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc4cu, 0x1048cc48u, 0x101276e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101276d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101276c8u>>(type);
}

bool MetalObjectBuried::init_(sead::Heap*) {
    fieldAt<u8>(this, 0x3Eu) = 0;
    return true;
}

void MetalObjectBuried::calc_() {
    if (!props::isCurrentChildRodata<0x10127730u>(this, "地中") ||
        !(static_cast<f32>(mRadius) > 0.0f)) {
        return;
    }

    void* actor = rawPtr(mActor);
    void* holder = virtualCall<void*>(actor, 0xe8u, 127u);

    if (mIsPulledOut == 0u) {
        if (holder == nullptr)
            return;
        if (virtualCall<u32>(holder, 0x0u, 2u) != 0u) {
            void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10467be0u>());
            if (mgr != nullptr && (botw::abi::call<u32>(0x02e2a0d4u, mgr) != 0u ||
                                   static_cast<bool>(*rawPtr(mIsIgnoreResistanceArea_s)))) {
                const auto* ref = botw::abi::call<const sead::Vector3f*>(0x02e2a13cu, mgr);
                botw::GuestLocal<sead::Vector3f> ref_pos;
                *ref_pos.ptr() = *ref;

                botw::GuestLocal<sead::Vector3f> hit_pos;
                botw::GuestLocal<sead::Vector3f> pull_dir;
                botw::GuestLocal<be<f32>> dist_out;
                const u32 hit =
                    botw::abi::call<u32>(0x02762960u, this, hit_pos.ptr(), pull_dir.ptr(),
                                         dist_out.ptr(), ref_pos.ptr(), 1.600000023841858f);
                if (hit != 0u) {
                    props::normalizeVec3(*pull_dir.ptr());
                    mIsPulledOut = 1u;
                    const sead::Vector3f cur_pos = props::readActorPos(actor);
                    mOriginPosX = cur_pos.x;
                    mOriginPosY = cur_pos.y;
                    mOriginPosZ = cur_pos.z;
                    mPullDirX = pull_dir->x;
                    mPullDirY = pull_dir->y;
                    mPullDirZ = pull_dir->z;
                    if (mDigOutPlayed == 0u) {
                        botw::GuestLocal<LocalStorage<0x10>> handle;
                        std::memset(handle.ptr(), 0, sizeof(*handle.ptr()));
                        botw::abi::call<void>(0x0383e968u, actor, rodataStr<0x10127738u>("DigOut"),
                                              2u, handle.ptr());
                        botw::abi::call<void>(0x0383f3d8u, handle.ptr(), hit_pos.ptr());
                        mDigOutPlayed = 1u;
                    }
                } else if (static_cast<f32>(*dist_out.ptr()) > static_cast<f32>(mRadius) * 3.0f) {
                    botw::abi::call<void>(0x02e2a178u, mgr);
                }
            }
        }
        if (mIsPulledOut == 0u)
            return;
    }

    botw::GuestLocal<sead::Vector3f> cur_pos;
    *cur_pos.ptr() = props::readActorPos(actor);
    const f32 moved = botw::abi::call<f32>(0x03c6fd44u, &mOriginPosX, cur_pos.ptr());
    const f32 r = static_cast<f32>(mRadius);

    if (moved < r + r) {
        const f32 dx = static_cast<f32>(mPullDirX) * 3.0f;
        const f32 dy = static_cast<f32>(mPullDirY) * 3.0f;
        const f32 dz = static_cast<f32>(mPullDirZ) * 3.0f;
        botw::GuestLocal<sead::Vector3f> probe_pos;
        probe_pos->x = static_cast<f32>(cur_pos->x) + dx * r;
        probe_pos->y = static_cast<f32>(cur_pos->y) + dy * r;
        probe_pos->z = static_cast<f32>(cur_pos->z) + dz * r;
        if (botw::abi::call<u32>(0x02762960u, this, nullptr, nullptr, nullptr, probe_pos.ptr(),
                                 1.0f) != 0u) {
            const f32 len = botw::abi::call<f32>(0x03c6fcf0u, static_cast<u8*>(actor) + 0x25cu);
            const f32 speed = static_cast<f32>(*rawPtr(mPullOutSpeed_s));
            const f32 dt = props::getCoreSlotDeltaTime(0xc0u);
            const f32 step = std::fabs(len - speed) * 0.10000000149011612f * dt;
            botw::GuestLocal<be<f32>> cur_len;
            *cur_len.ptr() = len;
            botw::abi::call<u32>(0x02034490u, cur_len.ptr(), speed, step);

            const f32 target_speed = static_cast<f32>(*rawPtr(mPullOutSpeed_s));
            botw::GuestLocal<sead::Vector3f> vel;
            vel->x = static_cast<f32>(mPullDirX) * target_speed;
            vel->y = static_cast<f32>(mPullDirY) * target_speed;
            vel->z = static_cast<f32>(mPullDirZ) * target_speed;
            botw::abi::call<void>(0x0339e0c0u, actor, vel.ptr());
            return;
        }
    }

    botw::abi::call<void>(0x02762898u, this);
}

void MetalObjectBuried::leave_() {}

void MetalObjectBuried::loadParams_() {
    getStaticParam(&mPullOutSpeed_s, "PullOutSpeed");
    getStaticParam(&mCheckGroundRadiusScale_s, "CheckGroundRadiusScale");
    getStaticParam(&mIsIgnoreResistanceArea_s, "IsIgnoreResistanceArea");
    getStaticParam(&mIsCheckGrabYPosFix_s, "IsCheckGrabYPosFix");
    getStaticParam(&mIsCheckSelfY_s, "IsCheckSelfY");
    getMapUnitParam(&mIsInGround_m, "IsInGround");
    getMapUnitParam(&mEnableRevival_m, "EnableRevival");
}

bool MetalObjectBuried::handleMessage_(const ksys::Message& message) {
    if (msgType(message) != 0x03000007u)
        return false;
    if (static_cast<bool>(*rawPtr(mEnableRevival_m))) {
        botw::abi::call<void>(0x0379f010u, rawPtr(mActor), 1u, 0u);
    } else {
        botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);
    }
    return true;
}

BOTW_EXPORT(0x02763a00, &MetalObjectBuried::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02762748, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276279c, &MetalObjectBuried::init_);
BOTW_EXPORT(0x027632a0, &MetalObjectBuried::calc_);
BOTW_EXPORT(0x0276373c, &MetalObjectBuried::leave_);
BOTW_EXPORT(0x02763740, &MetalObjectBuried::loadParams_);
BOTW_EXPORT(0x02763854, &MetalObjectBuried::handleMessage_);
} // namespace uking::ai
