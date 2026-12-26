#include "Game/Actor/AI/aiMagneGearRoot.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

bool isGearGrabbed(const void* actor) {
    void* holder = virtualCall<void*>(actor, 0xe8u, 127u);
    return virtualCall<u32>(holder, 0x0u, 2u) != 0u;
}

} // namespace

void MagneGearRoot::calc_() {
    const void* actor = rawPtr(mActor);
    const bool grabbed = isGearGrabbed(actor);
    auto* child = static_cast<ksys::act::ai::ActionBase*>(props::getCurrentChild(this));

    const char* normal_str = rodataStr<0x10124fccu>("通常");
    const char* grabbed_str = rodataStr<0x10124fd4u>("マグネ捕まり中");
    const char* fitted_str = rodataStr<0x10124fecu>("はめ込まれた");

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        if (aiIsChildChangeable(child)) {
            if (props::isCurrentChild(this, normal_str)) {
                if (isGearGrabbed(actor))
                    props::changeChild(this, grabbed_str);
            } else if (props::isCurrentChild(this, grabbed_str)) {
                if (!isGearGrabbed(actor))
                    props::changeChild(this, normal_str);
            } else if (props::isCurrentChild(this, fitted_str)) {
                if (static_cast<s32>(mGrabFrames) > 5 && isGearGrabbed(actor))
                    props::changeChild(this, grabbed_str);
            }
        }
    } else if (props::isCurrentChild(this, grabbed_str)) {
        props::changeChild(this, fitted_str);
        botw::abi::call<u32>(0x0359baa8u, actor, rodataStr<0x10124fc8u>("Put"), 0u);
    }

    if (!grabbed) {
        const s32 next = static_cast<s32>(mGrabFrames) + 1;
        mGrabFrames = (next < 100) ? next : 100;
    } else {
        mGrabFrames = 0;
    }
}

bool MagneGearRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bed4u, 0x1048bed8u, 0x10124fb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10124f90u>>(type);
}

BOTW_EXPORT(0x02757af8, (&constructAiZero<MagneGearRoot, kAiCtor, 0x10125008u>));
BOTW_EXPORT(0x02757b64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02757bd4, &MagneGearRoot::calc_);
BOTW_EXPORT(0x02757ed8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02757f14, &aiPostLeave);
BOTW_EXPORT(0x02757f20, &MagneGearRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
