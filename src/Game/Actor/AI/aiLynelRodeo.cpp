#include "Game/Actor/AI/aiLynelRodeo.h"

#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void LynelRodeo::calc_() {
    botw::abi::call<void>(0x02750bc0u, this);
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);

    if (aiIsCurrentChildRaw(this, rodataStr<0x10123f1cu>("振り落す"))) {
        auto* tgt = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
        boss::propagateVec3Param<0x10123f04u, 0x02751438u, 0x027515f8u>(child, "TargetPos", tgt);
    }

    const char* rampage_name = rodataStr<0x10123f10u>("暴れる");
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (!aiIsCurrentChildRaw(this, rampage_name))
            aiSetFinished(this);
        else
            botw::abi::call<void>(0x02750c4cu, this);
        return;
    }

    if (!aiIsChildChangeable(child))
        return;
    void* ride = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u);
    if (ride == nullptr) {
        aiSetFailed(this);
        return;
    }
    if (!aiIsCurrentChildRaw(this, rampage_name))
        return;
    const u32 flags = static_cast<u32>(fieldAt<be<u32>>(ride, 0x100u));
    if ((flags & 0xffu) != 0u && (flags & 0x400u) != 0u && (flags & 0xffu) == 1u)
        return;
    botw::abi::call<void>(0x02750c4cu, this);
}

bool LynelRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb50u, 0x1048cb4cu, 0x10123e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123e68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10123e58u>>(type);
}

BOTW_EXPORT(0x02750920, (&constructAiZero<LynelRodeo, kAiCtor, 0x10123f50u>));
BOTW_EXPORT(0x0275098c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02750f00, &LynelRodeo::calc_);
BOTW_EXPORT(0x02751744, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02751780, &aiPostLeave);
BOTW_EXPORT(0x0275178c, &LynelRodeo::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
