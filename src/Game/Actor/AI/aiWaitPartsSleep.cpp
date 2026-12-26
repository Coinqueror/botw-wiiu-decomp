#include "Game/Actor/AI/aiWaitPartsSleep.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

using ParentActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1016f9d8u>;
using PartActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1016f9a8u>;

} // namespace

void WaitPartsSleep::calc_() {
    auto* child = static_cast<ksys::act::ai::ActionBase*>(props::getCurrentChild(this));
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        if (!aiIsChildChangeable(child))
            return;
    } else {
        if (aiIsChildFinished(child)) {
            aiSetFinished(this);
            return;
        }
        aiSetFailed(child);
        return;
    }

    void* actor = dynamicCast<ParentActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (actor == nullptr) {
        aiSetFinished(this);
        return;
    }

    botw::GuestLocal<props::ActorHandle> ref;
    ref->flag0 = 0u;
    ref->actor = nullptr;
    ref->flag8 = 0u;

    bool all_sleeping = true;
    const u8* sentinel = static_cast<const u8*>(actor) + 0xbf0u;
    for (const u8* node = rawPtr(fieldAt<gptr<u8>>(actor, 0xbf4u)); node != sentinel;
         node = rawPtr(fieldAt<gptr<u8>>(node, 0x04u))) {
        const u8* link_wrap = rawPtr(fieldAt<gptr<u8>>(node, 0x08u));
        const s32 id = static_cast<s32>(fieldAt<be<s32>>(link_wrap, 0x14u));
        if (id == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        } else {
            void* mgr = rawPtr(fieldAt<gptr<void>>(link_wrap, 0x10u));
            void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
            const u32 flag = static_cast<u32>(fieldAt<u8>(link_wrap, 0x18u));
            void* target = botw::abi::call<void*>(0x0378d8dcu, mgr, id, flag);
            if (target != nullptr) {
                void* part = dynamicCast<PartActorTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), part);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }
        if (botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u) {
            all_sleeping = false;
            break;
        }
    }
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    if (all_sleeping)
        aiSetFinished(this);
}

bool WaitPartsSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1c0u, 0x1048e1c4u, 0x1016f998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016f988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016f978u>>(type);
}

BOTW_EXPORT(0x02968918, (&constructAiZero<WaitPartsSleep, kAiCtor, 0x1016fa04u>));
BOTW_EXPORT(0x0296897c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029689e8, &WaitPartsSleep::calc_);
BOTW_EXPORT(0x02968eb0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02968eec, &aiPostLeave);
BOTW_EXPORT(0x02968ef8, &WaitPartsSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
