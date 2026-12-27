// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossClonesSpawnForDemo.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void PriestBossClonesSpawnForDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (actor == nullptr) {
        detail::setFailed(this);
        return;
    }

    if (botw::abi::call<void*>(0x0208c174u, this) == nullptr) {
        detail::setFailed(this);
    } else {
        botw::abi::call<void>(0x02c1a924u, detail::ptrOf(mActor));
        actor = detail::ptrOf(mActor);
        bool force_slot2 = false;
        if (detail::readField<u32>(actor, 0xfc) != 0u) {
            force_slot2 = true;
        } else if (void* sub = detail::readPtr(actor, 0x4fc)) {
            if ((detail::readField<u32>(sub, 0x00) & 0x00020000u) != 0u) {
                force_slot2 = true;
            }
        }

        bool should_bind = true;
        if (force_slot2) {
            mCloneIndex = 2;
        } else {
            void* meta = botw::abi::call<void*>(0x0208c174u, this);
            const u32 mode = detail::readField<u32>(meta, 0x28);
            if (mode == 1u) {
                mCloneIndex = 2;
            } else if (mode == 3u) {
                mCloneIndex = 1;
            } else if (static_cast<s32>(mCloneIndex) == -1) {
                should_bind = false;
            }
        }

        if (should_bind) {
            botw::GuestLocal<detail::LocalStorage<12>> handle;
            detail::writeField<u8>(handle.ptr(), 0x00, 0u);
            detail::writeField<u32>(handle.ptr(), 0x04, 0u);
            detail::writeField<u8>(handle.ptr(), 0x08, 0u);
            void* meta = botw::abi::call<void*>(0x0208c174u, this);
            if (botw::abi::call<u32>(0x02b481a0u, meta, static_cast<s32>(mCloneIndex),
                                     handle.ptr()) != 0u) {
                if (detail::readPtr(detail::ptrOf(mActor), 0x3a0) != nullptr &&
                    botw::abi::call<void*>(0x030e2cb4u, handle.ptr(), 0u) != nullptr) {
                    void* target = botw::abi::call<void*>(0x030e2cb4u, handle.ptr(), 0u);
                    botw::abi::call<void>(0x034c44a4u,
                                          detail::readPtr(detail::ptrOf(mActor), 0x3a0), target);
                }
            }
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        }
    }

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xffffffdfu);
    mDelayTimer = 0.0f;
    mMoveTimer = 0.0f;
    mDelayCounter = 0;

    sead::Vector3f* offset = detail::ptrOf(mOffset_d);
    const f32 ox = static_cast<f32>(offset->x);
    mMoveDir.x = ox;
    const f32 oy = static_cast<f32>(offset->y);
    mMoveDir.y = oy;
    const f32 oz = static_cast<f32>(offset->z);
    mMoveDir.z = oz;

    const f32 len_sq = std::fmaf(oz, oz, std::fmaf(ox, ox, oy * oy));
    f32 len = len_sq;
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        mMoveDir.x = ox * inv;
        mMoveDir.y = oy * inv;
        mMoveDir.z = oz * inv;
        len = len_sq * inv;
    }

    const f32 base_speed =
        len / static_cast<f32>(static_cast<s32>(*detail::ptrOf(mDurationFrame_d)));
    mBaseSpeed = base_speed;
    const f32 cur_speed = botw::abi::call<f32>(0x0208c1f8u, this, base_speed);
    mCurSpeed = cur_speed;
    mPendingAS = 1u;
    mDecelProgress = 0.0f;
}

void PriestBossClonesSpawnForDemo::calc_() {
    if (botw::abi::call<void*>(0x0208c174u, this) == nullptr)
        return;

    const s32 delay_count = static_cast<s32>(mDelayCounter);
    if (delay_count > 0) {
        botw::abi::call<void>(0x0379241cu, &mDelayTimer, 1.0f);
        const f32 delay_target = static_cast<f32>(static_cast<s32>(mDelayCounter));
        if (!(static_cast<f32>(mDelayTimer) > delay_target)) {
            botw::GuestLocal<detail::LocalStorage<12>> handle;
            detail::writeField<u8>(handle.ptr(), 0x00, 0u);
            detail::writeField<u32>(handle.ptr(), 0x04, 0u);
            detail::writeField<u8>(handle.ptr(), 0x08, 0u);
            void* meta = botw::abi::call<void*>(0x0208c174u, this);
            if (botw::abi::call<u32>(0x02b481a0u, meta, static_cast<s32>(mCloneIndex),
                                     handle.ptr()) != 0u) {
                void* obj = botw::abi::call<void*>(0x030e3a9cu, handle.ptr());
                botw::GuestLocal<sead::Vector3f> pos;
                pos->x = detail::readField<f32>(obj, 0x0c);
                pos->y = detail::readField<f32>(obj, 0x1c);
                pos->z = detail::readField<f32>(obj, 0x2c);
                botw::abi::call<void>(0x0339ded4u, detail::ptrOf(mActor), pos.ptr());
            }
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
            return;
        }
        void* actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xffffffdfu);
        mDelayCounter = 0;
    }

    if (static_cast<u8>(mPendingAS) != 0u &&
        static_cast<u8>(mASName_d.cstr()[0]) != horse_detail::nullByte()) {
        mASName_d.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, mASName_d.cstr(), 0u, 0u, 0u, -1.0f);
        mPendingAS = 0u;
    }

    botw::abi::call<void>(0x0379241cu, &mMoveTimer, 1.0f);
    const s32 dur_i = static_cast<s32>(*detail::ptrOf(mDurationFrame_d));
    const f32 dur_f = static_cast<f32>(dur_i);

    if (botw::abi::call<u32>(0x0208c600u, this) != 0u) {
        const f32 step = botw::abi::call<f32>(0x03c6fcf0u, detail::ptrOf(mOffset_d));
        if (detail::vcallAt<u32>(this, 0x0c, 0x104) != 0u) {
            detail::setFinished(this);
        }
        botw::abi::call<void>(0x0208c64cu, this, step);
        return;
    }

    const s32 decel_i = static_cast<s32>(*detail::ptrOf(mDecelerationFrame_d));
    const f32 start_decel = static_cast<f32>(dur_i - decel_i);
    const f32 timer = static_cast<f32>(mMoveTimer);
    const f32 main_t = timer > start_decel ? start_decel : timer;
    const f32 decel_f = static_cast<f32>(decel_i);
    f32 rem = timer - start_decel;
    if (rem < 0.0f) {
        rem = 0.0f;
    } else if (rem > decel_f) {
        rem = decel_f;
    }

    f32 base_speed = static_cast<f32>(mBaseSpeed);
    f32 cur_speed = static_cast<f32>(mCurSpeed);
    f32 step = main_t * (base_speed + cur_speed);
    if (!(timer > dur_f) && rem > 0.0f) {
        const f32 ratio = detail::vcallAt<f32>(this, 0x0c, 0x10c, rem / decel_f);
        const f32 next_prog = static_cast<f32>(mDecelProgress) + ratio;
        base_speed = static_cast<f32>(mBaseSpeed);
        cur_speed = static_cast<f32>(mCurSpeed);
        step = std::fmaf(next_prog, base_speed, step);
        step = std::fmaf(cur_speed, rem, step);
        mDecelProgress = next_prog;
    } else {
        step = std::fmaf(static_cast<f32>(mDecelProgress), base_speed, step);
        step = std::fmaf(cur_speed, rem, step);
    }
    botw::abi::call<void>(0x0208c64cu, this, step);
}

void PriestBossClonesSpawnForDemo::loadParams_() {
    getDynamicParam(&mDurationFrame_d, "DurationFrame");
    getDynamicParam(&mDecelerationFrame_d, "DecelerationFrame");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mOffset_d, "Offset");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487128u, 0x10487124u, 0x10011138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011118u>>(type);
}

void PriestBossClonesSpawnForDemo::leave_() {
    void* ptr_1 = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
    u32 val_2 = detail::readField<u32>(ptr_1, 0xd0);
    botw::abi::call<void>(0x034c44a4u, ptr_1, val_2);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_3 & 0xffffffdfu)));
    botw::abi::call<void>(0x02c1a75cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0208c390, &PriestBossClonesSpawnForDemo::enter_);
BOTW_EXPORT(0x0208ccc8, &PriestBossClonesSpawnForDemo::calc_);
BOTW_EXPORT(0x0208d024, &PriestBossClonesSpawnForDemo::leave_);
BOTW_EXPORT(0x0208c118, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208d074, &PriestBossClonesSpawnForDemo::loadParams_);
BOTW_EXPORT(0x0208dbf0, &PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
