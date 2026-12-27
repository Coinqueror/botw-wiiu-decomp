// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalEatAction.h"

#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

void AnimalEatAction::calc_() {
    constexpr f32 kEpsilon = 1.1920928955078125e-7f;
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x424);
    if (!as_list || !comp) {
        detail::setFailed(this);
        return;
    }

    struct ActorHandleStorage {
        u8 mFlag{};
        u8 mPad[3]{};
        gptr<void> mProc{};
        u8 mExtra{};
        u8 mPad2[3]{};
    };
    botw::GuestLocal<ActorHandleStorage> handle;
    void* link = detail::ptrOf(mTargetActor_d);
    void* target = nullptr;
    if (detail::readField<s32>(link, 0x04) == -1) {
        botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), nullptr);
    } else {
        void* proc_mgr = detail::readPtr(link, 0x00);
        void* lock = botw::abi::call<void*>(0x0378d87cu, proc_mgr);
        void* found =
            botw::abi::call<void*>(0x0378d8dcu, proc_mgr, detail::readField<s32>(link, 0x04),
                                   detail::readField<u8>(link, 0x08));
        if (found) {
            found = horse_detail::checkVtableRtti(found, 0xe8, horse_detail::kActorRttiGuardAddr,
                                                  horse_detail::kActorRttiSlotAddr, 0x100171e4u);
            target = botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), found);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    struct RawSafeString {
        be<u32> str;
        be<u32> vtbl;
    };
    botw::GuestLocal<RawSafeString> desc;
    desc->str = detail::readGlobal<u32>(0x100171acu);
    desc->vtbl = detail::readGlobal<u32>(0x100171b0u);
    const u32 eat_event =
        botw::abi::call<u32>(0x0370f324u, as_list, 56u, 0u, 0u, 0u, desc.ptr(), 1u);

    auto* wait_as = detail::globalPtr<const sead::SafeString>(0x1054d5e8u);
    if (target) {
        if (eat_event != 0u) {
            mEatFlags = static_cast<u8>(mEatFlags | 2u);
            if (detail::vcallAt<u32>(this, 0x0c, 0x104) == 0u)
                detail::setFailed(this);
            botw::GuestLocal<be<u32>> msg(11u);
            botw::abi::call<void>(0x030e0af4u, handle.ptr(), msg.ptr());
        }
    } else if ((mEatFlags & 4u) == 0u && (mEatFlags & 2u) == 0u) {
        mEatFlags = static_cast<u8>(mEatFlags | 4u);
        botw::abi::call<void>(0x032ff5a8u, detail::fieldPtr(comp, 0x08), wait_as);
    }

    if ((mEatFlags & 4u) != 0u) {
        if (static_cast<f32>(mWaitTimer) > kEpsilon) {
            botw::abi::call<void>(0x037924b4u, &mWaitTimer);
        } else if ((mEatFlags & 2u) != 0u) {
            detail::setFinished(this);
        } else {
            detail::setFailed(this);
        }
    } else if ((mEatFlags & 1u) == 0u && botw::abi::call<s32>(0x0370e3bcu, as_list, 0u, 0u) != 0) {
        mEatFlags = static_cast<u8>(mEatFlags | 4u);
        botw::abi::call<void>(0x032ff5a8u, detail::fieldPtr(comp, 0x08), wait_as);
    }

    if (void* nav = botw::abi::call<void*>(0x037966a8u, actor)) {
        botw::abi::call<void>(0x03309c1cu, comp, as_list, nav);
    }
    botw::abi::call<void>(0x03713060u, as_list, 1u, 0u, 0.0f);
    botw::abi::call<void>(0x03713060u, as_list, 2u, 0u, 0.0f);
    mEatFlags = static_cast<u8>(mEatFlags & ~1u);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

void AnimalEatAction::loadParams_() {
    getStaticParam(&mMinFramesPlayWaitAS_s, "MinFramesPlayWaitAS");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool AnimalEatAction::init_(sead::Heap* heap) { return true; }

void AnimalEatAction::leave_() {}

bool AnimalEatAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873dcu, 0x104873e0u, 0x100171d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100171c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100171b4u>>(type);
}

BOTW_EXPORT(0x020c30d4, &AnimalEatAction::loadParams_);

BOTW_EXPORT(0x020c2b00, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c2b54, &AnimalEatAction::init_);
BOTW_EXPORT(0x020c2c84, &AnimalEatAction::calc_);
BOTW_EXPORT(0x020c30d0, &AnimalEatAction::leave_);
BOTW_EXPORT(0x020c350c, &AnimalEatAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
