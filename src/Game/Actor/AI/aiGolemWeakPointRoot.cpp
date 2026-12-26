#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGolemWeakPointRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GolemWeakPointRoot* GolemWeakPointRoot::construct(GolemWeakPointRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GolemWeakPointRoot*>(detail::allocObject(0x158u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0296da68u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10104144u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0xec), 3u, 0xcu, 0x02667028u);

    detail::writeGuestPtr(self, 0x130, 0x101040ccu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x110));
    detail::writeField<u32>(self, 0x11c, 0xffffffffu);
    detail::writeField<u32>(self, 0x120, 0xffffffffu);
    detail::writeField<u32>(self, 0x124, 0u);
    detail::writeField<u32>(self, 0x128, 0u);
    detail::writeField<u8>(self, 0x12c, 0u);
    detail::writeGuestPtr(self, 0x130, 0x101040fcu);

    detail::writeField<u32>(self, 0x140, 0u);
    detail::writeField<u32>(self, 0x144, 0u);
    detail::writeField<u32>(self, 0x148, 0u);
    detail::writeField<u32>(self, 0x14c, detail::guestAddrOf(detail::addOffset(self, 0x144)));
    detail::writeField<u32>(self, 0x150, 0u);
    detail::writeGuestPtr(self, 0x154, 0x10104134u);
    return self;
}

void GolemWeakPointRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0296df70u, this, params);
    auto* actor = rawPtr(mActor);
    auto* view = actorView(actor);
    mStartPosX = static_cast<f32>(view->mPosX);
    mStartPosY = static_cast<f32>(view->mPosY);
    mStartPosZ = static_cast<f32>(view->mPosZ);
    botw::abi::call<void>(0x02c1b484u, actor, mField144);
    auto* parent = botw::abi::call<ksys::act::Actor*>(0x0378de50u, mParentLink, 0u, rawPtr(mActor));
    using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101040bcu>;
    if (auto* target = dynamicCast<ActorType>(parent, 0xe8u)) {
        const f32 scale = virtualCall<f32>(target, 0xe8u, 138u);
        botw::abi::call<void>(0x037b13acu, rawPtr(mActor), scale);
    }
}

void GolemWeakPointRoot::calc_() {
    botw::abi::call<void>(0x0296e874u, this);
    if (const auto* pos = botw::abi::call<const sead::Vector3f*>(0x02b75304u, rawPtr(mActor))) {
        mStartPosX = pos->x;
        mStartPosY = pos->y;
        mStartPosZ = pos->z;
    }

    if (mHasHit != 0u) {
        mHasHit = 0u;
        botw::abi::call<void>(0x0378da14u, mHitTargetLink);
        virtualCallThis<void>(this, 0x130u, 2u, mHitTargetLink);

        botw::GuestLocal<LocalStorage<48>> mtx{};
        fieldAt<be<f32>>(mtx.ptr(), 0x00u) = 1.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x04u) = 0.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x08u) = 0.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x0cu) = static_cast<f32>(mStartPosX);
        fieldAt<be<f32>>(mtx.ptr(), 0x10u) = 0.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x14u) = 1.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x18u) = 0.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x1cu) = static_cast<f32>(mStartPosY);
        fieldAt<be<f32>>(mtx.ptr(), 0x20u) = 0.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x24u) = 0.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x28u) = 1.0f;
        fieldAt<be<f32>>(mtx.ptr(), 0x2cu) = static_cast<f32>(mStartPosZ);

        const u32 hit_idx = static_cast<u32>(mHitCount);
        virtualCall<void>(this, 0x0cu, 37u, hit_idx, mtx.ptr());
        mHitCount = hit_idx + 1u;
    }

    using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101040bcu>;
    void* parent = botw::abi::call<void*>(0x0378de50u, mParentLink, 0u, 0u);
    if (void* p = dynamicCast<ActorType>(parent, 0xe8u)) {
        bool any_hit = false;
        if (botw::abi::call<u32>(0x02c19940u, p) != 0u) {
            const s32 count = botw::abi::call<s32>(0x02c1998cu, p);
            for (s32 i = 0; i < count; ++i) {
                void* entry = botw::abi::call<void*>(0x02c19904u, p, i);
                if (entry != nullptr &&
                    botw::abi::call<u32>(0x03396390u, static_cast<u8*>(entry) + 0x34u) != 0u) {
                    any_hit = true;
                    break;
                }
            }
        }
        const f32 parent_value = virtualCall<f32>(p, 0xe8u, 138u);
        botw::abi::call<void>(0x037b13acu, rawPtr(mActor), parent_value);
        if (any_hit) {
            if (void* sub = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u))) {
                botw::GuestLocal<be<u32>> a(3u);
                botw::abi::call<void>(0x034878b0u, sub, a.ptr());
                botw::GuestLocal<be<u32>> b(5u);
                botw::abi::call<void>(0x034878b0u, sub, b.ptr());
            }
            return;
        }
    }

    botw::GuestLocal<LocalStorage<12>> handle{};
    handle->raw[0] = 0u;
    fieldAt<be<u32>>(handle.ptr(), 4u) = 0u;
    handle->raw[8] = 0u;
    void* link = botw::abi::call<void*>(0x02b62ba8u);
    if (static_cast<s32>(fieldAt<be<s32>>(link, 4u)) == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
    } else {
        void* link_mgr = rawPtr(fieldAt<gptr<void>>(link, 0u));
        void* lock = botw::abi::call<void*>(0x0378d87cu, link_mgr);
        void* target = botw::abi::call<void*>(0x0378d8dcu, link_mgr,
                                              static_cast<s32>(fieldAt<be<s32>>(link, 4u)),
                                              fieldAt<u8>(link, 8u));
        if (target != nullptr) {
            void* cast = dynamicCast<ActorType>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), cast);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (botw::abi::call<u32>(0x02d3b340u, handle.ptr()) == 0u) {
        if (void* sub = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u))) {
            botw::GuestLocal<be<u32>> a(3u);
            botw::abi::call<void>(0x0348792cu, sub, a.ptr());
            botw::GuestLocal<be<u32>> b(5u);
            botw::abi::call<void>(0x0348792cu, sub, b.ptr());
        }
    }
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

bool GolemWeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2c4u, 0x1048c2c8u, 0x101040ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x101040acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010409cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010408cu>>(type);
}

void GolemWeakPointRoot::loadParams_() { botw::abi::call<void>(0x0296edc0u, this); }

bool GolemWeakPointRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x080000aau) {
        mHasHit = 1u;
        const auto* sender = static_cast<const be<u32>*>(msgSender(msg));
        for (u32 i = 0; i < 4u; ++i)
            mHitSender[i] = sender[i];
        return true;
    }
    return botw::abi::call<bool>(0x0296ee94u, this, &msg);
}

BOTW_EXPORT(0x0266615c, &GolemWeakPointRoot::construct);
BOTW_EXPORT(0x02666568, &GolemWeakPointRoot::enter_);
BOTW_EXPORT(0x02666644, &GolemWeakPointRoot::calc_);
BOTW_EXPORT(0x02667104, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02667140, &aiPostLeave);
BOTW_EXPORT(0x02667150, &GolemWeakPointRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026669e4, &GolemWeakPointRoot::loadParams_);
BOTW_EXPORT(0x026669e8, &GolemWeakPointRoot::handleMessage_);

} // namespace uking::ai
