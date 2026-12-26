#include "Game/Actor/AI/aiMagnetglove.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

using TargetActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10125f7cu>;
using PlayerActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486320u, 0x10486324u, 0x10125facu>;

} // namespace

void Magnetglove::calc_() {
    const char* disappear_str = rodataStr<0x10125fe0u>("消滅");
    if (props::isCurrentChild(this, disappear_str))
        return;

    const u32 holder = botw::abi::call<u32>(0x02b62ba8u);
    void* actor = rawPtr(mActor);
    void* raw_target = botw::abi::call<void*>(0x0378de50u, holder, 0u, actor);
    void* target = dynamicCast<TargetActorTypeNode>(raw_target, 0xe8u);
    void* player = dynamicCast<PlayerActorTypeNode>(target, 0xe8u);
    if (player == nullptr) {
        aiSetFailed(this);
        return;
    }

    botw::abi::call<void>(0x0378dce8u, mTargetLink, player, 0u);
    // The game passes the link itself as the argument, too.
    virtualCall<void>(mTargetLink, 0x14u, 9u, mTargetLink);
    mBoneIdxB = -1;
    mBoneIdxA = -1;
    mBoneName = rodataStr<0x1012600cu>("Weapon_R");
    botw::abi::call<void>(0x03798804u, actor, mTargetLink);
    if (void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u)))
        botw::abi::call<void>(0x03486cd4u, phys, static_cast<u8*>(actor) + 0x1f8u, 1u);

    auto* child = static_cast<ksys::act::ai::ActionBase*>(props::getCurrentChild(this));
    const char* hold_str = rodataStr<0x10125fe8u>("所持");
    const char* force_str = rodataStr<0x10125ff0u>("マグネフォース発生");
    const bool force_active =
        (static_cast<u32>(fieldAt<be<u32>>(player, 0x8e0u)) & 0x00400000u) != 0u;

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        if (!aiIsChildChangeable(child))
            return;
        if (props::isCurrentChild(this, hold_str)) {
            if (force_active) {
                props::changeChild(this, force_str);
                return;
            }
        } else if (props::isCurrentChild(this, force_str)) {
            if (force_active)
                return;
        } else {
            return;
        }
        botw::abi::call<void>(0x0379884cu, actor, mTargetLink);
        props::changeChild(this, disappear_str);
    } else if (props::isCurrentChild(this, hold_str) && force_active) {
        props::changeChild(this, force_str);
    }
}

bool Magnetglove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cbe8u, 0x1048cbecu, 0x10125f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10125f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10125f4cu>>(type);
}

BOTW_EXPORT(0x0275cb98, &Magnetglove::calc_);
BOTW_EXPORT(0x0275d0f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275d12c, &aiPostLeave);
BOTW_EXPORT(0x0275d138, &Magnetglove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
