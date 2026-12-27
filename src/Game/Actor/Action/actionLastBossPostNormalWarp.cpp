// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossPostNormalWarp.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr f32 kEpsilon = 1.1920928955078125e-07f;
constexpr f32 kTwoPi = 6.28318548f;

void clearNamedEffectEntry(void* mgr, u32 ro_addr, const char* literal) {
    botw::GuestLocal<sead::SafeString> key;
    detail::writeGuestPtr(key.ptr(), 0x00, ro_addr);
    detail::writeGuestPtr(key.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
    (void)literal;
#if !BOTW_GUEST_LAYOUT
    *key.ptr() = sead::SafeString(literal);
#endif
    if (void* entry = botw::abi::call<void*>(0x03171cd8u, mgr, key.ptr())) {
        botw::abi::call<void>(0x031707ccu, entry);
    }
}

} // namespace

void LastBossPostNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 wait_time = static_cast<f32>(*detail::ptrOf(mWaitTime_s));
    if (wait_time == 0.0f) {
        mWaitTimer = 0.0f;
        mWaitTimerReset = 0.0f;
    } else {
        const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
        const u32 bits = (rnd >> 9) | 0x3f800000u;
        f32 unit = 0.0f;
        std::memcpy(&unit, &bits, sizeof(unit));
        const f32 span = static_cast<f32>(*detail::ptrOf(mWaitTime_s));
        const f32 duration = std::fmaf(unit - 1.0f, wait_time, span);
        mWaitTimer = duration;
        mWaitTimerReset = duration;
    }
    mWaitBlendFrame = -1.0f;

    void* char_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (char_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    if (botw::abi::call<u32>(0x0344a464u, char_ctrl) != 3u) {
        botw::GuestLocal<be<u32>> mode(3u);
        botw::abi::call<void>(0x0344a898u, char_ctrl, mode.ptr());
    }

    if (!detail::readBool(*detail::ptrOf(mNoCryAnime_s))) {
        mASName_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 0u, 0u, 0u, -1.0f);
    }

    void* zero_vec = detail::globalPtr(0x10549dd0u);
    botw::abi::call<void>(0x0344ae90u, char_ctrl, zero_vec);
    botw::abi::call<void>(0x0344afc8u, char_ctrl, zero_vec);

    if (!detail::readBool(*detail::ptrOf(mIsKeepDisableDraw_d))) {
        mSyncBlendFrame = -1.0f;
        mSyncDuration = 30.0f;
        mSyncTimer = 30.0f;
        mSyncTimerReset = 30.0f;

        botw::GuestLocal<detail::LocalStorage<12>> query;
        detail::writeGuestPtr(query.ptr(), 0x00, horse_detail::kNullCharAddr);
        detail::writeGuestPtr(query.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
        if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 8u, query.ptr(), 0u, 0u) !=
            0u) {
            botw::abi::call<void>(0x02476efcu, detail::ptrOf(mActor), 0u, 1u);
            const f32 out_dur = detail::readField<f32>(query.ptr(), 0x08);
            mSyncBlendFrame = -1.0f;
            mSyncDuration = out_dur;
            mSyncTimer = out_dur;
            mSyncTimerReset = out_dur;
        }
    }

#if BOTW_GUEST_LAYOUT
    mStartedWait = detail::ptrOf(mNoCryAnime_s)->raw_be();
#else
    mStartedWait = detail::readBool(*detail::ptrOf(mNoCryAnime_s)) ? 1u : 0u;
#endif
    if (!detail::readBool(*detail::ptrOf(mIsTurnToTarget_s))) {
        botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x029508d8u, detail::ptrOf(mActor));
    }
}

void LastBossPostNormalWarp::calc_() {
    void* char_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (detail::readBool(*detail::ptrOf(mIsTurnToTarget_s)) && char_ctrl != nullptr) {
        botw::abi::call<void>(0x02b7f8a0u, mRotCtrl, detail::ptrOf(mActor));
        void* raw_target = botw::abi::call<void*>(0x02b62a40u, this);
        botw::GuestLocal<sead::Vector3f> target;
        target->x = detail::readField<f32>(raw_target, 0x00);
        target->y = detail::readField<f32>(raw_target, 0x04);
        target->z = detail::readField<f32>(raw_target, 0x08);

        void* actor = detail::ptrOf(mActor);
        f32 dx = static_cast<f32>(target->x) - detail::readField<f32>(actor, 0x204);
        f32 dz = static_cast<f32>(target->z) - detail::readField<f32>(actor, 0x224);
        const f32 len_sq = std::fmaf(dx, dx, dz * dz);
        f32 dy = 0.0f;
        if (len_sq > 0.0f) {
            const f32 inv = detail::invSqrt(len_sq);
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = dx;
        dir->y = dy;
        dir->z = dz;

        botw::abi::call<void>(0x02b7fe28u, mRotCtrl, dir.ptr(), detail::globalPtr(0x10549de8u), 1u,
                              0.0199999996f, kTwoPi, 0.0f);
        botw::abi::call<void>(0x02b81480u, mRotCtrl, char_ctrl);
        botw::abi::call<void>(0x0344ae90u, char_ctrl, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), target.ptr());
    }

    if (!detail::readBool(*detail::ptrOf(mIsKeepDisableDraw_d))) {
        botw::GuestLocal<detail::LocalStorage<12>> query;
        detail::writeGuestPtr(query.ptr(), 0x00, horse_detail::kNullCharAddr);
        detail::writeGuestPtr(query.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
        if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 8u, query.ptr(), 0u, 0u) !=
            0u) {
            botw::abi::call<void>(0x02476efcu, detail::ptrOf(mActor), 0u, 1u);
            const f32 out_dur = detail::readField<f32>(query.ptr(), 0x08);
            mSyncBlendFrame = -1.0f;
            mSyncDuration = out_dur;
            mSyncTimer = out_dur;
            mSyncTimerReset = out_dur;
        }

        if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 8u, 0u, 0u, 0u) != 0u) {
            botw::abi::call<void>(0x037924b4u, &mSyncTimer);
            const f32 ratio = static_cast<f32>(mSyncTimer) / static_cast<f32>(mSyncDuration);
#if BOTW_GUEST_LAYOUT
            const u32 effect_sync = detail::ptrOf(mIsPartsWarpEffectSync_d)->raw_be();
#else
            const u32 effect_sync =
                detail::readBool(*detail::ptrOf(mIsPartsWarpEffectSync_d)) ? 1u : 0u;
#endif
            detail::vcallAt<void>(this, 0x0c, 0x10c, detail::ptrOf(mActor), effect_sync, ratio);
        } else if (botw::abi::call<u32>(0x02953444u, detail::ptrOf(mActor), 8u, 0u, 0u, 0u) != 0u) {
            clearNamedEffectEntry(detail::readPtr(detail::ptrOf(mActor), 0x3d0), 0x10077e5cu,
                                  "LockOn");
            clearNamedEffectEntry(detail::readPtr(detail::ptrOf(mActor), 0x3d0), 0x10077e54u,
                                  "AutoAim");
            detail::vcallAt<void>(this, 0x0c, 0x104);
            void* actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x364,
                                    detail::readField<u32>(actor, 0x364) & 0xfffeffffu);
        }
    }

    if (static_cast<u8>(mStartedWait) == 0u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u)
            return;
        if (static_cast<u8>(mStartedWait) == 0u &&
            botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            mStartedWait = 1u;
            if (static_cast<f32>(*detail::ptrOf(mWaitTime_s)) > 0.0f) {
                botw::abi::call<void>(0x037946f0u, this,
                                      horse_detail::rodataStr<0x10077e64u>("Wait"), 0u, 0u, 0u,
                                      -1.0f);
            } else {
                detail::setFinished(this);
            }
        }
    }

    botw::abi::call<void>(0x037924b4u, &mWaitTimer);
    if (static_cast<f32>(mWaitTimer) > kEpsilon)
        return;

    if (!detail::readBool(*detail::ptrOf(mIsCheckDistFromTarget_s))) {
        detail::setFinished(this);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = detail::readField<f32>(actor, 0x204);
    pos->y = detail::readField<f32>(actor, 0x214);
    pos->z = detail::readField<f32>(actor, 0x224);
    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), detail::ptrOf(mTargetPos_d));
    if (dist < 140.0f) {
        detail::setFinished(this);
    } else {
        detail::setFailed(this);
    }
}

void LastBossPostNormalWarp::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoCryAnime_s, "NoCryAnime");
    getStaticParam(&mIsTurnToTarget_s, "IsTurnToTarget");
    getStaticParam(&mIsCheckDistFromTarget_s, "IsCheckDistFromTarget");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossPostNormalWarp::init_(sead::Heap* heap) { return true; }

bool LastBossPostNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898f8u, 0x104898f4u, 0x10077ddcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077dccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077dbcu>>(type);
}

BOTW_EXPORT(0x022d8b50, &LastBossPostNormalWarp::enter_);
BOTW_EXPORT(0x022d8dac, &LastBossPostNormalWarp::calc_);
BOTW_EXPORT(0x022d931c, &LastBossPostNormalWarp::loadParams_);

BOTW_EXPORT(0x022d8930, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022d8b48, &LastBossPostNormalWarp::init_);
BOTW_EXPORT(0x022da0bc, &LastBossPostNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
