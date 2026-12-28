// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRunaway.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include <cstring>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct NpcGParamObjView {
    BOTW_PAD(0x00, 0xbc);
    be<u32> mFieldBC{};
};
BOTW_CHECK_OFFSET(NpcGParamObjView, mFieldBC, 0xbc);

struct NpcSub3B0View {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mFlags0C{};
};
BOTW_CHECK_OFFSET(NpcSub3B0View, mFlags0C, 0x0c);

struct NpcRunawayActorView {
    BOTW_PAD(0x00, 0x3b0);
    gptr<NpcSub3B0View> mSub3B0{};
};
BOTW_CHECK_OFFSET(NpcRunawayActorView, mSub3B0, 0x3b0);

struct NpcActorStateView {
    BOTW_PAD(0x00, 0xb6c);
    be<s32> mFieldB6C{};
    BOTW_PAD(0xb70, 0x0c);
    be<s32> mFieldB7C{};
};
BOTW_CHECK_OFFSET(NpcActorStateView, mFieldB6C, 0xb6c);
BOTW_CHECK_OFFSET(NpcActorStateView, mFieldB7C, 0xb7c);

struct RunawayActorView {
    BOTW_PAD(0x00, 0x200);
    be<f32> mFrontX;
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x08);
    be<f32> mFrontY;
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x08);
    be<f32> mFrontZ;
    be<f32> mPosZ;
    BOTW_PAD(0x228, 0x174);
    gptr<void> mParamHolder39C;
};
BOTW_CHECK_OFFSET(RunawayActorView, mFrontX, 0x200);
BOTW_CHECK_OFFSET(RunawayActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(RunawayActorView, mFrontY, 0x210);
BOTW_CHECK_OFFSET(RunawayActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(RunawayActorView, mFrontZ, 0x220);
BOTW_CHECK_OFFSET(RunawayActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(RunawayActorView, mParamHolder39C, 0x39c);

struct RunawayLinkStorage {
    u8 mRaw[0x0c];
};

struct RunawayAcquireHandle {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mPtr4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};

struct RunawayTreeCallback {
    be<s16> mDelta{};
    be<s16> mIndex{};
    be<u32> mFunc{};
};

struct RunawayMatrix33f {
    f32 m[3][3];
};

constexpr f32 kRunawayTimerEpsilon = 1.1920928955078125e-07f;
constexpr f32 kRunawayHalfPi = 1.5707963705062866f;

using RunawayActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10131514u>;
using RunawayWeaponTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048624cu, 0x104864acu, 0x10131534u>;

void initRunawayHandle(RunawayAcquireHandle* handle) {
    handle->mFlag0 = 0u;
    handle->mPtr4 = 0u;
    handle->mFlag8 = 0u;
}

void acquireRunawayHandleFromLink(const void* link, RunawayAcquireHandle* handle) {
    initRunawayHandle(handle);
    const s32 id = static_cast<s32>(fieldAt<be<s32>>(link, 0x04u));
    if (id == -1) {
        botw::abi::call<u32>(0x031f9dc0u, handle, nullptr);
        return;
    }

    void* mgr = rawPtr(fieldAt<gptr<void>>(link, 0x00u));
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
    const u8 flag = fieldAt<u8>(link, 0x08u);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, id, flag);
    if (proc) {
        void* cast_actor = dynamicCast<RunawayActorTypeNode>(proc, 0xe8u);
        botw::abi::call<u32>(0x031f9dc0u, handle, cast_actor);
    }
    if (lock)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void releaseRunawayHandle(RunawayAcquireHandle* handle) {
    botw::abi::call<void>(0x031f9d70u, handle, 2u);
}

sead::Vector3f readRunawayActorPos(const RunawayActorView* actor) {
    sead::Vector3f pos;
    pos.x = static_cast<f32>(actor->mPosX);
    pos.y = static_cast<f32>(actor->mPosY);
    pos.z = static_cast<f32>(actor->mPosZ);
    return pos;
}

sead::Vector3f readRunawayActorFront(const RunawayActorView* actor) {
    sead::Vector3f front;
    front.x = static_cast<f32>(actor->mFrontX);
    front.y = static_cast<f32>(actor->mFrontY);
    front.z = static_cast<f32>(actor->mFrontZ);
    return front;
}

void propagateRunawayTargetPos(ksys::act::ai::ActionBase* node, const void* pos_ptr) {
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101316d8u>("TargetPos"));
    botw::GuestLocal<RunawayTreeCallback> callback;
    callback->mDelta = 0;
    callback->mIndex = -1;
    callback->mFunc = 0x027c4118u;

    do {
        if ((fieldAt<u8>(node, 0x0bu) & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 29u, i);
                botw::GuestLocal<RunawayTreeCallback> cb_copy(*callback);
                botw::abi::call<void>(0x027c4820u, sub, pos_ptr, key.ptr(), cb_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x027c4118u, static_cast<u8*>(static_cast<void*>(node)) + 4u, pos_ptr,
                              key.ptr());
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 25u);
    } while (node != nullptr);
}

} // namespace

void NPCRunaway::RunawayTimer::tick() { botw::abi::call<void>(0x037924b4u, this); }

void NPCRunaway::RunawayTimer::reset(f32 time) {
    mTime = time;
    mPrevTime = time;
    mRate = -1.0f;
}

bool NPCRunaway::RunawayTimer::passed(f32 threshold) const {
    return botw::abi::call<u32>(0x0379253cu, this, threshold) != 0u;
}

void NPCRunaway::notifyRewardObj_() const {
    void* obj = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor));
    if (!obj || botw::abi::call<u32>(0x033a5e98u, obj) == 0u)
        return;

    botw::GuestLocal<sead::Vector3f> pos(
        readRunawayActorPos(reinterpret_cast<const RunawayActorView*>(rawPtr(mActor))));
    const s32 neg_type = -static_cast<s32>(static_cast<s8>(fieldAt<u8>(obj, 82u)));
    botw::abi::call<void>(0x033aa248u, obj, pos.ptr(), neg_type);
}

bool NPCRunaway::canStartRunawayTimer_() const {
    if (static_cast<s32>(mGParamValue) <= 0)
        return false;
    const auto* actor = reinterpret_cast<const RunawayActorView*>(rawPtr(mActor));
    const void* holder = rawPtr(actor->mParamHolder39C);
    const void* arr = rawPtr(fieldAt<gptr<void>>(holder, 0x78u));
    const u32 count = static_cast<u32>(fieldAt<be<u32>>(arr, 0x240u));
    auto* entries = rawPtr(fieldAt<gptr<gptr<void>>>(arr, 0x244u));
    if (count > 38u)
        entries += 38;
    const void* slot = rawPtr(*entries);
    return fieldAt<u8>(slot, 0xacu) == 0u;
}

void NPCRunaway::resetRunawayTimer_() {
    const f32 time = 30.0f * static_cast<f32>(static_cast<s32>(mGParamValue));
    mTimer50.reset(time);
}

void NPCRunaway::tryHandleEnemySeen_() {
    botw::GuestLocal<RunawayLinkStorage> link;
    botw::abi::call<void>(0x0378dca0u, link.ptr());

    botw::GuestLocal<RunawayAcquireHandle> handle;
    initRunawayHandle(handle.ptr());

    if (botw::abi::call<u32>(0x027c1534u, this, handle.ptr()) != 0u &&
        botw::abi::call<u32>(0x030e005cu, handle.ptr(), link.ptr()) != 0u &&
        botw::abi::call<u32>(0x02b41c78u, rawPtr(mActor), link.ptr()) == 0u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10131684u>("驚く")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x1013168cu>("逃走")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x10131694u>("待機"))) {
            mFlag4D = 1u;
            if ((static_cast<u32>(static_cast<s32>(*rawPtr(mTerrorLayer_d))) & 4u) == 0u)
                aiCallWithName<void>(0x02b3fb5cu, rawPtr(mActor),
                                     rodataStr<0x101316ccu>("TerrorEnemy"));
        }
    }

    releaseRunawayHandle(handle.ptr());
    botw::abi::call<void>(0x0378da14u, link.ptr());
}

void NPCRunaway::updateSurprisedChild_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;

    if (canStartRunawayTimer_()) {
        resetRunawayTimer_();
        botw::abi::call<void>(0x027c17b4u, this);
    } else {
        botw::abi::call<void>(0x027c1744u, this);
    }
}

void NPCRunaway::updateEscapeChild_(bool flag24) {
    if (mFlag4D != 0u)
        mTimer50.tick();

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFailed(child)) {
        botw::abi::call<void>(0x027c1744u, this);
        return;
    }

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(cur)) {
        auto* cur2 = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (!aiIsChildChangeable(cur2)) {
            if (static_cast<f32>(mTimer50.mTime) > kRunawayTimerEpsilon)
                return;
            if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) != 3 || !flag24)
                return;
            botw::GuestLocal<sead::Vector3f> pos(
                readRunawayActorPos(reinterpret_cast<const RunawayActorView*>(rawPtr(mActor))));
            const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), rawPtr(mTargetPos_d));
            if (dist < static_cast<f32>(*rawPtr(mCorneredDistance_s))) {
                mStandTimer.reset(3600.0f);
                botw::abi::call<void>(0x027c1744u, this);
            }
            return;
        }
    }

    if (botw::abi::call<u32>(0x027c18bcu, this) != 0u) {
        botw::abi::call<void>(0x027c17b4u, this);
        return;
    }

    auto* cur3 = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(cur3))
        botw::abi::call<void>(0x027c09bcu, this);
}

void NPCRunaway::updateWaitChild_(bool flag25, bool flag26) {
    botw::GuestLocal<sead::Vector3f> target_pos(*rawPtr(mTargetPos_d));
    botw::GuestLocal<sead::Vector3f> target_vel(*rawPtr(mTargetPos_d));

    botw::GuestLocal<RunawayAcquireHandle> handle;
    initRunawayHandle(handle.ptr());
    if (botw::abi::call<u32>(0x027c1534u, this, handle.ptr()) != 0u) {
        const auto* mtx = botw::abi::call<const u8*>(0x030e3a9cu, handle.ptr());
        target_pos->x = static_cast<f32>(fieldAt<be<f32>>(mtx, 0x0cu));
        target_pos->y = static_cast<f32>(fieldAt<be<f32>>(mtx, 0x1cu));
        target_pos->z = static_cast<f32>(fieldAt<be<f32>>(mtx, 0x2cu));

        const auto* v = botw::abi::call<const u8*>(0x030e3c50u, handle.ptr());
        target_vel->x = static_cast<f32>(fieldAt<be<f32>>(v, 0x00u));
        target_vel->y = static_cast<f32>(fieldAt<be<f32>>(v, 0x04u));
        target_vel->z = static_cast<f32>(fieldAt<be<f32>>(v, 0x08u));
    }

    if (botw::abi::call<u32>(0x027c18d4u, this) != 0u) {
        botw::abi::call<void>(0x02b42140u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x027c1b24u, this);
    } else if (botw::abi::call<u32>(0x027c18bcu, this) != 0u) {
        botw::abi::call<void>(0x027c17b4u, this);
    } else if (flag25 || flag26) {
        mStandTimer.reset(3600.0f);
        resetRunawayTimer_();
    } else {
        if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) != 3)
            mStandTimer.tick();

        if (!(static_cast<f32>(mStandTimer.mTime) > kRunawayTimerEpsilon)) {
            if (!aiIsChildFinished(this))
                notifyRewardObj_();
            aiSetFinished(this);
        }
    }

    botw::abi::call<void>(0x02b41a80u, rawPtr(mActor), target_vel.ptr());
    propagateRunawayTargetPos(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u),
                              target_pos.ptr());
    releaseRunawayHandle(handle.ptr());
}

void NPCRunaway::updateCorneredChild_(bool flag24, bool flag25, bool flag26) {
    botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
    if (flag24) {
        void* obj = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
        if (!dynamicCast<RunawayWeaponTypeNode>(obj, 0x1cu))
            return;
        if (virtualCall<s32>(obj, 0x1cu, 7u) != 15)
            return;

        botw::GuestLocal<sead::Vector3f> dir;
        if (botw::abi::call<u32>(0x027c1c60u, this, dir.ptr()) != 0u) {
            const auto* actor = reinterpret_cast<const RunawayActorView*>(rawPtr(mActor));
            const sead::Vector3f front = readRunawayActorFront(actor);
            botw::GuestLocal<sead::Vector3f> pos(readRunawayActorPos(actor));

            const f32 dz = dir->z;
            const f32 len_sq = std::fma(dir->x, dir->x, dz * dz);
            dir->y = 0.0f;
            if (len_sq > 0.0f) {
                const f32 inv = invSqrt(len_sq);
                dir->x *= inv;
                dir->y *= inv;
                dir->z *= inv;
            }
            const f32 dot = std::fma(front.z, dir->z, front.x * dir->x + front.y * dir->y);
            const f32 sign = (dot >= 0.0f) ? 1.0f : -1.0f;

            botw::GuestLocal<sead::Vector3f> angles;
            angles->x = 0.0f;
            angles->y = kRunawayHalfPi * sign;
            angles->z = 0.0f;
            botw::GuestLocal<RunawayMatrix33f> mtx;
            botw::abi::call<void>(0x020225b4u, mtx.ptr(), angles.ptr());
            botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), dir.ptr(), dir.ptr());

            pos->x += dir->x;
            pos->y += dir->y;
            pos->z += dir->z;
            botw::abi::call<void>(0x027c2028u, this, pos.ptr());
        } else {
            botw::abi::call<void>(0x027c212cu, this);
        }
        return;
    }

    if (static_cast<f32>(mCorneredTimer.mTime) > 0.0f) {
        mCorneredTimer.tick();
        if (static_cast<f32>(mCorneredTimer.mTime) > kRunawayTimerEpsilon)
            return;
        botw::abi::call<void>(0x027c21b8u, this);
        return;
    }

    if (botw::abi::call<u32>(0x027c18d4u, this) != 0u) {
        botw::abi::call<void>(0x02b42140u, rawPtr(mActor), 1u);
        mCorneredTimer.reset(static_cast<f32>(*rawPtr(mStandRateTime_s)) * 10.0f);
    } else if (flag25 || flag26) {
        mStandTimer.reset(3600.0f);
    } else if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) != 3) {
        mStandTimer.tick();
        if (!(static_cast<f32>(mStandTimer.mTime) > kRunawayTimerEpsilon))
            mCorneredTimer.reset(static_cast<f32>(*rawPtr(mStandRateTime_s)) * 10.0f);
    }
}

void NPCRunaway::updateFaintChild_(bool flag25) {
    botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
    mStunTimer.tick();
    if (static_cast<f32>(mStunTimer.mTime) > kRunawayTimerEpsilon)
        return;

    if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3 || flag25)
        mStunTimer.reset(300.0f);
    else
        aiChangeChildRaw(this, rodataStr<0x101316acu>("起き上がる"), nullptr);
}

void NPCRunaway::updateWakeUpChild_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;

    botw::abi::call<void>(0x0294c7ecu, rawPtr(mActor), 0u);
    if (botw::abi::call<u32>(0x027c18d4u, this) != 0u) {
        botw::abi::call<void>(0x02b42140u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x027c1b24u, this);
        if (auto* npc = reinterpret_cast<NpcActorStateView*>(rawPtr(mNpcActor))) {
            npc->mFieldB7C = 2;
            botw::abi::call<void>(0x02b41cd4u, rawPtr(mActor), 2u);
            auto* npc2 = reinterpret_cast<NpcActorStateView*>(rawPtr(mNpcActor));
            npc2->mFieldB6C = 0;
        }
        return;
    }

    if (!aiIsChildFinished(this))
        notifyRewardObj_();
    aiSetFinished(this);
}

void NPCRunaway::updateStandUpChild_() {
    mRiseTimer.tick();
    if (static_cast<f32>(mRiseTimer.mTime) > kRunawayTimerEpsilon)
        return;

    if (static_cast<f32>(mStandTimer.mTime) > kRunawayTimerEpsilon)
        botw::abi::call<void>(0x027c1b24u, this);
    else
        aiSetFinished(this);
}

void NPCRunaway::updateRewardChild_(const void* global_target_pos) {
    bool is_state3 = false;
    if (botw::abi::call<u32>(0x0378da88u, mField98) != 0u) {
        botw::GuestLocal<RunawayAcquireHandle> handle;
        acquireRunawayHandleFromLink(mField98, handle.ptr());
        is_state3 = botw::abi::call<u32>(0x0202d630u, handle.ptr()) != 0u;
        releaseRunawayHandle(handle.ptr());
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child) || is_state3) {
        aiSetFinished(this);
        return;
    }

    mFaintTimer.tick();
    if (mFaintTimer.passed(0.0f))
        aiCallWithName<void>(0x02b3fb5cu, rawPtr(mActor),
                             rodataStr<0x10131714u>("ClearTerrorEnemy"));

    if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3) {
        if (canStartRunawayTimer_()) {
            resetRunawayTimer_();
            botw::abi::call<void>(0x027c17b4u, this);
        } else {
            botw::abi::call<void>(0x027c1744u, this);
        }
    }

    const void* arg = botw::abi::call<const void*>(0x02b62ba8u);
    botw::abi::call<void>(0x02b41b24u, rawPtr(mActor), arg);
    propagateRunawayTargetPos(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u),
                              global_target_pos);
}

void NPCRunaway::calc_() {
    const void* global_target_pos = botw::abi::call<const void*>(0x02b62a40u);
    botw::abi::call<void>(0x027c0b20u, this);
    const bool flag24 = botw::abi::call<u32>(0x027c0fb0u, this, 0u) != 0u;
    const bool flag25 = botw::abi::call<u32>(0x027c11e4u, this) != 0u;
    const bool flag26 = botw::abi::call<u32>(0x027c1384u, this) != 0u;
    if (flag24)
        mFlag4C = 1u;

    const s32 terror_arg = (static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3) ? 3 : 0;
    botw::abi::call<void>(0x02b41e74u, rawPtr(mActor), terror_arg);

    if (mFlag4D == 0u)
        tryHandleEnemySeen_();

    if (aiIsCurrentChildRaw(this, rodataStr<0x10131684u>("驚く"))) {
        updateSurprisedChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1013168cu>("逃走"))) {
        updateEscapeChild_(flag24);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x10131694u>("待機"))) {
        updateWaitChild_(flag25, flag26);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x101316e4u>("追い詰められる"))) {
        updateCorneredChild_(flag24, flag25, flag26);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x101316fcu>("気絶前振り向き"))) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(child))
            botw::abi::call<void>(0x027c212cu, this);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1013169cu>("気絶"))) {
        updateFaintChild_(flag25);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x101316acu>("起き上がる"))) {
        updateWakeUpChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x101316bcu>("立ち上がる"))) {
        updateStandUpChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x101316a4u>("お礼"))) {
        updateRewardChild_(global_target_pos);
    }
}

NPCRunaway* NPCRunaway::construct(NPCRunaway* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCRunaway*>(detail::allocObject(0x168u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101317b4u);

    for (s32 off = 0x20; off < 0x48; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0x48, 0x1eu);
    detail::writeField<u8>(self, 0x4c, 0u);
    detail::writeField<u8>(self, 0x4d, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x101314e0u);
    for (s32 off = 0x50; off < 0x98; off += 4)
        detail::writeField<u32>(self, off, f_val);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x98));
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0xa4), 0x78u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0xa4), 10u, 12u, 0x027c4180u);
    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0x11c));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x158));
    detail::writeField<u32>(self, 0x164, f_val);
    return self;
}

bool NPCRunaway::init_(sead::Heap* heap) {
    (void)heap;
    using NpcType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x10131544u>;
    mNpcActor = dynamicCast<NpcType>(rawPtr(mActor), 0xe8u);
    auto* actor = reinterpret_cast<const ActorView*>(rawPtr(mActor));
    auto* gparam_obj = static_cast<const NpcGParamObjView*>(
        getGParamListObj(rawPtr(actor->mParamHandler->mGParamList), 38u));
    mGParamValue = gparam_obj->mFieldBC;
    return true;
}

void NPCRunaway::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0);

    auto* actorView = reinterpret_cast<NpcRunawayActorView*>(rawPtr(mActor));
    auto* sub = rawPtr(actorView->mSub3B0);
    sub->mFlags0C = static_cast<u32>(sub->mFlags0C) | 0x40000u;

    botw::abi::call<void>(0x02b42d9cu, rawPtr(mActor), mField11C);
    botw::abi::call<void>(0x027c08b0u, this, mField98);

    if (botw::abi::call<s32>(0x03394870u, rawPtr(mActor), 0x207cbce1u) != 0)
        botw::abi::call<void>(0x0339a080u, rawPtr(mActor));

    u8 retFromDemo = 0u;
    std::memcpy(&retFromDemo, rawPtr(mIsReturnFromDemo_d), 1);
    if (retFromDemo != 0u) {
        botw::abi::call<void>(0x027c09bcu, this);
        return;
    }

    if ((static_cast<u32>(static_cast<s32>(*mTerrorLayer_d)) & 0x100u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10131588u));
        botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), key.ptr());
    }

    mFlag4D = 0u;
    if (auto* npc = reinterpret_cast<NpcActorStateView*>(rawPtr(mNpcActor))) {
        npc->mFieldB7C = 4;
        botw::abi::call<void>(0x02b41cd4u, rawPtr(mActor), 0x4u);
        auto* npc2 = reinterpret_cast<NpcActorStateView*>(rawPtr(mNpcActor));
        npc2->mFieldB6C = 0;
    }

    botw::abi::call<void>(0x027c0ab4u, this);
    botw::abi::call<void>(0x027c0b20u, this);
    botw::abi::call<void>(0x027c0e38u, this);
}

void NPCRunaway::loadParams_() {
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mCorneredDistance_s, "CorneredDistance");
    getStaticParam(&mStandRateTime_s, "StandRateTime");
    getStaticParam(&mStandingTime_s, "StandingTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

bool NPCRunaway::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ceacu, 0x1048cea8u, 0x10131504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101314f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101314e4u>>(type);
}

BOTW_EXPORT(0x027c0528, &NPCRunaway::construct);
BOTW_EXPORT(0x027c07f4, &NPCRunaway::init_);
BOTW_EXPORT(0x027c0e80, &NPCRunaway::enter_);
BOTW_EXPORT(0x027c22a0, &NPCRunaway::calc_);
BOTW_EXPORT(0x027c37f8, &NPCRunaway::loadParams_);

BOTW_EXPORT(0x027c49b4, &NPCRunaway::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
