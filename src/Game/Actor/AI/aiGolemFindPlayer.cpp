// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemFindPlayer.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GolemFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02653034u, this); // base::loadParams_
    getStaticParam(&mSearchExplosiveDist_s, "SearchExplosiveDist");
}

bool GolemFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02653024u, this, heap);
}

void GolemFindPlayer::calc_() {
    botw::abi::call<void>(0x0265302cu, this);
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child) || aiIsChildFailed(child) || !aiIsChildChangeable(child))
        return;

    const char* battle_name = rodataStr<0x10102198u>("戦闘");
    const char* threat_name = rodataStr<0x101021a0u>("威嚇");
    if (!aiIsCurrentChildRaw(this, battle_name) && !aiIsCurrentChildRaw(this, threat_name))
        return;

    botw::GuestLocal<LocalStorage<12>> handle{};
    handle->raw[0] = 0u;
    fieldAt<be<u32>>(handle.ptr(), 4u) = 0u;
    handle->raw[8] = 0u;

    void* link = botw::abi::call<void*>(0x0294bf4cu, rawPtr(mActor));
    if (static_cast<s32>(fieldAt<be<s32>>(link, 4u)) == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
    } else {
        void* link_mgr = rawPtr(fieldAt<gptr<void>>(link, 0u));
        void* lock = botw::abi::call<void*>(0x0378d87cu, link_mgr);
        void* target = botw::abi::call<void*>(0x0378d8dcu, link_mgr,
                                              static_cast<s32>(fieldAt<be<s32>>(link, 4u)),
                                              fieldAt<u8>(link, 8u));
        if (target != nullptr) {
            using ActorType =
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10102160u>;
            void* cast = dynamicCast<ActorType>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), cast);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (botw::abi::call<u32>(0x02d3ed30u, handle.ptr()) == 0u) {
        const f32 dist = static_cast<f32>(*rawPtr(mSearchExplosiveDist_s));
        void* found =
            botw::abi::call<void*>(0x02954b60u, rawPtr(mActor), 1u, dist, 999.0f, 3.14159274f);
        if (botw::abi::call<u32>(0x0378da88u, found) != 0u) {
            auto* actor = rawPtr(mActor);
            const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, actor);
            if (botw::abi::call<u32>(0x02b66eecu, actor, target_pos, 0, -1) != 0u)
                virtualCall<void>(this, 0x0cu, 40u);
        }
    }
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

void GolemFindPlayer::leave_() { botw::abi::call<void>(0x02653030u, this); }

BOTW_EXPORT(0x0265a9d4, &GolemFindPlayer::loadParams_);

BOTW_EXPORT(0x0265a704, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02652fd0u>);
BOTW_EXPORT(0x0265a758, &GolemFindPlayer::init_);
BOTW_EXPORT(0x0265a760, &GolemFindPlayer::calc_);
BOTW_EXPORT(0x0265a9d0, &GolemFindPlayer::leave_);
BOTW_EXPORT(0x0265acd8, &aiHandlePendingChildChange);

} // namespace uking::ai
