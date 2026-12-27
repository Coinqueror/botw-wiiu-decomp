#include "Game/Actor/AI/aiGuardianBeam.h"

#include "Game/Actor/AI/aiBossCommon.h"

namespace uking::ai {

void GuardianBeam::calc_() {
    constexpr f32 kTimerEpsilon = 1.1920929e-07f;
    using BeamActorType = sead::RuntimeTypeInfo::TypeNode<0x10486470u, 0x10486474u, 0x10106718u>;

    auto* eye_pos = botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>();
    botw::GuestLocal<sead::Vector3f> target_pos(*eye_pos);
    botw::abi::call<void>(0x0379864cu, rawPtr(mActor), target_pos.ptr());

    const char* pre_impact_name = rodataStr<0x10106770u>("着弾前");
    if (aiIsCurrentChildRaw(this, pre_impact_name)) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        boss::propagateVec3Param<0x10106760u, 0x02676130u, 0x026762f0u>(child, "EyePos",
                                                                        target_pos.ptr());
        f32 max_dist = static_cast<f32>(*rawPtr(mBlastDist_s));
        if (void* actor = dynamicCast<BeamActorType>(rawPtr(mActor), 0xe8u)) {
            const f32 actor_dist = static_cast<f32>(fieldAt<be<f32>>(actor, 0x840u));
            if (actor_dist < max_dist)
                max_dist = actor_dist;
        }
        auto* raw_actor = rawPtr(mActor);
        botw::GuestLocal<sead::Vector3f> actor_pos;
        actor_pos->x = fieldAt<be<f32>>(raw_actor, 0x204u);
        actor_pos->y = fieldAt<be<f32>>(raw_actor, 0x214u);
        actor_pos->z = fieldAt<be<f32>>(raw_actor, 0x224u);
        const f32 dist_sq = botw::abi::call<f32>(0x03c6fcc8u, target_pos.ptr(), actor_pos.ptr());
        if (dist_sq > max_dist * max_dist) {
            if (void* obj = rawPtr(mBlastObjA)) {
                botw::GuestLocal<sead::Vector3f> pos(*actor_pos.ptr());
                botw::abi::call<void>(0x03486d80u, obj, pos.ptr(), 1u);
                botw::abi::call<void>(0x03489708u, obj, eye_pos, kTimerEpsilon);
            }
            if (void* obj = rawPtr(mBlastObjB)) {
                botw::GuestLocal<sead::Vector3f> pos(*actor_pos.ptr());
                botw::abi::call<void>(0x03486d80u, obj, pos.ptr(), 1u);
                botw::abi::call<void>(0x03489708u, obj, eye_pos, kTimerEpsilon);
            }
            botw::abi::call<void>(0x02675ad0u, this);
            return;
        }
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (child == nullptr)
        return;
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child) && !aiIsChildChangeable(child))
        return;

    if (aiIsCurrentChildRaw(this, pre_impact_name)) {
        botw::abi::call<void>(0x02675ad0u, this);
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x10106768u>("爆発"))) {
        botw::abi::call<void>(0x02675b90u, this);
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x1010677cu>("爆発後"))) {
        botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);
        if (void* chem = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u))
            botw::abi::call<void>(0x031979fcu, chem, 0u, 3u, 0u, 1u, 0u);
        aiSetFinished(this);
    }
}

bool GuardianBeam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c34cu, 0x1048c350u, 0x101066d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101066c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101066b8u>>(type);
}

BOTW_EXPORT(0x02675820, (&constructAiZero<GuardianBeam, kAiCtor, 0x1010679cu>));
BOTW_EXPORT(0x02675894, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02675bec, &GuardianBeam::calc_);
BOTW_EXPORT(0x0267643c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02676478, &aiPostLeave);
BOTW_EXPORT(0x02676484, &GuardianBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
