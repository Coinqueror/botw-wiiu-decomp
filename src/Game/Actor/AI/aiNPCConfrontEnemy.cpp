// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCConfrontEnemy.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct ActorSub3b0View {
    BOTW_PAD(0x0, 0x0c);
    be<u32> mFlagsC;
};
BOTW_CHECK_OFFSET(ActorSub3b0View, mFlagsC, 0x0c);

struct ConfrontActorView {
    BOTW_PAD(0x0, 0x200);
    be<f32> mFrontX;
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x08);
    be<f32> mFrontY;
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x08);
    be<f32> mFrontZ;
    be<f32> mPosZ;
    BOTW_PAD(0x228, 0x16c);
    gptr<void> mSub394;
    BOTW_PAD(0x398, 0x18);
    gptr<ActorSub3b0View> mSub3b0;
};
BOTW_CHECK_OFFSET(ConfrontActorView, mFrontX, 0x200);
BOTW_CHECK_OFFSET(ConfrontActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ConfrontActorView, mFrontY, 0x210);
BOTW_CHECK_OFFSET(ConfrontActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ConfrontActorView, mFrontZ, 0x220);
BOTW_CHECK_OFFSET(ConfrontActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(ConfrontActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ConfrontActorView, mSub3b0, 0x3b0);

struct NpcExtView {
    BOTW_PAD(0x0, 0xb6c);
    be<u32> mFieldB6c;
    BOTW_PAD(0xb70, 0x0c);
    be<u32> mFieldB7c;
};
BOTW_CHECK_OFFSET(NpcExtView, mFieldB6c, 0xb6c);
BOTW_CHECK_OFFSET(NpcExtView, mFieldB7c, 0xb7c);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

struct ConfrontLinkStorage {
    u8 mRaw[0x0c];
};

struct ConfrontAcquireHandle {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mPtr4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};

struct ConfrontTreeCallback {
    be<s16> mDelta{};
    be<s16> mIndex{};
    be<u32> mFunc{};
};

struct Matrix33fStorage {
    f32 m[3][3];
};

constexpr f32 kConfrontTimerEpsilon = 1.1920928955078125e-07f;
constexpr f32 kConfrontHalfPi = 1.5707963705062866f;

using ConfrontActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012e634u>;

void initHandle(ConfrontAcquireHandle* handle) {
    handle->mFlag0 = 0u;
    handle->mPtr4 = 0u;
    handle->mFlag8 = 0u;
}

void acquireHandleFromLink(const void* link, ConfrontAcquireHandle* handle) {
    initHandle(handle);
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
        void* cast_actor = dynamicCast<ConfrontActorTypeNode>(proc, 0xe8u);
        botw::abi::call<u32>(0x031f9dc0u, handle, cast_actor);
    }
    if (lock)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void releaseHandle(ConfrontAcquireHandle* handle) {
    botw::abi::call<void>(0x031f9d70u, handle, 2u);
}

void readHandlePosAndVel(ConfrontAcquireHandle* handle, sead::Vector3f& pos, sead::Vector3f& vel) {
    const auto* mtx = botw::abi::call<const u8*>(0x030e3a9cu, handle);
    pos.x = static_cast<f32>(fieldAt<be<f32>>(mtx, 0x0cu));
    pos.y = static_cast<f32>(fieldAt<be<f32>>(mtx, 0x1cu));
    pos.z = static_cast<f32>(fieldAt<be<f32>>(mtx, 0x2cu));

    const auto* v = botw::abi::call<const u8*>(0x030e3c50u, handle);
    vel.x = static_cast<f32>(fieldAt<be<f32>>(v, 0x00u));
    vel.y = static_cast<f32>(fieldAt<be<f32>>(v, 0x04u));
    vel.z = static_cast<f32>(fieldAt<be<f32>>(v, 0x08u));
}

sead::Vector3f readActorPos(const ConfrontActorView* actor) {
    sead::Vector3f pos;
    pos.x = static_cast<f32>(actor->mPosX);
    pos.y = static_cast<f32>(actor->mPosY);
    pos.z = static_cast<f32>(actor->mPosZ);
    return pos;
}

sead::Vector3f readActorFront(const ConfrontActorView* actor) {
    sead::Vector3f front;
    front.x = static_cast<f32>(actor->mFrontX);
    front.y = static_cast<f32>(actor->mFrontY);
    front.z = static_cast<f32>(actor->mFrontZ);
    return front;
}

void propagateTreeVar(ksys::act::ai::ActionBase* node, u32 single_fn, u32 recur_fn,
                      const void* value_ptr, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ConfrontTreeCallback> callback;
    callback->mDelta = 0;
    callback->mIndex = -1;
    callback->mFunc = single_fn;

    do {
        if ((fieldAt<u8>(node, 0x0bu) & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 29u, i);
                botw::GuestLocal<ConfrontTreeCallback> cb_copy(*callback);
                botw::abi::call<void>(recur_fn, sub, value_ptr, key.ptr(), cb_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(single_fn, static_cast<u8*>(static_cast<void*>(node)) + 4u, value_ptr,
                              key.ptr());
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 25u);
    } while (node != nullptr);
}

void propagateTargetPos(ksys::act::ai::ActionBase* root, const void* pos_ptr) {
    propagateTreeVar(root, 0x0279ee74u, 0x0279f71cu, pos_ptr, rodataStr<0x1012e834u>("TargetPos"));
}

} // namespace

void NPCConfrontEnemy::ConfrontTimer::tick() { botw::abi::call<void>(0x037924b4u, this); }

void NPCConfrontEnemy::ConfrontTimer::reset(f32 time) {
    mTime = time;
    mPrevTime = time;
    mRate = -1.0f;
}

bool NPCConfrontEnemy::ConfrontTimer::passed(f32 threshold) const {
    return botw::abi::call<u32>(0x0379253cu, this, threshold) != 0u;
}

void NPCConfrontEnemy::notifyRewardObj_() const {
    void* obj = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor));
    if (!obj || botw::abi::call<u32>(0x033a5e98u, obj) == 0u)
        return;

    botw::GuestLocal<sead::Vector3f> pos(
        readActorPos(reinterpret_cast<const ConfrontActorView*>(rawPtr(mActor))));
    const s32 neg_type = -static_cast<s32>(static_cast<s8>(fieldAt<u8>(obj, 82u)));
    botw::abi::call<void>(0x033aa248u, obj, pos.ptr(), neg_type);
}

void NPCConfrontEnemy::tryHandleEnemySeen_() {
    botw::GuestLocal<ConfrontLinkStorage> link;
    botw::abi::call<void>(0x0378dca0u, link.ptr());

    botw::GuestLocal<ConfrontAcquireHandle> handle;
    initHandle(handle.ptr());

    if (botw::abi::call<u32>(0x0279a828u, this, handle.ptr()) != 0u &&
        botw::abi::call<u32>(0x030e005cu, handle.ptr(), link.ptr()) != 0u &&
        botw::abi::call<u32>(0x02b41c78u, rawPtr(mActor), link.ptr()) == 0u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1012e874u>("アラート")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x1012e7dcu>("抜刀")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x1012e7e4u>("戦闘"))) {
            mFlag4e = 1u;
            if ((static_cast<u32>(static_cast<s32>(*rawPtr(mTerrorLayer_d))) & 4u) == 0u)
                aiCallWithName<void>(0x02b3fb5cu, rawPtr(mActor),
                                     rodataStr<0x1012e81cu>("TerrorEnemy"));
        }
    }

    releaseHandle(handle.ptr());
    botw::abi::call<void>(0x0378da14u, link.ptr());
}

void NPCConfrontEnemy::updateDrawWeaponChild_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;

    if (botw::abi::call<u32>(0x0279af78u, this, 0u) != 0u)
        botw::abi::call<void>(0x0279b250u, this);
    else
        botw::abi::call<void>(0x0279aa38u, this, 1u);
}

void NPCConfrontEnemy::updateSheatheWeaponChild_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;

    if (mFlag4c == 0u && mFlag4d == 0u)
        botw::abi::call<void>(0x0279b948u, this);
    else
        aiSetFinished(this);
}

void NPCConfrontEnemy::updateAlertChild_(bool flag24, bool flag25) {
    botw::GuestLocal<sead::Vector3f> target_pos(*rawPtr(mTargetPos_d));
    botw::GuestLocal<sead::Vector3f> target_vel(*rawPtr(mTargetPos_d));

    botw::GuestLocal<ConfrontAcquireHandle> handle;
    initHandle(handle.ptr());
    if (botw::abi::call<u32>(0x0279a828u, this, handle.ptr()) != 0u)
        readHandlePosAndVel(handle.ptr(), *target_pos, *target_vel);

    if (botw::abi::call<u32>(0x0279ba40u, this) != 0u) {
        botw::abi::call<void>(0x02b42140u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x0279bc90u, this);
    } else if (botw::abi::call<u32>(0x0279af78u, this, 0u) != 0u) {
        botw::abi::call<void>(0x0279b250u, this);
    } else if (!flag24 && !flag25) {
        if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) != 3)
            mReleaseTimer.tick();

        if (!(static_cast<f32>(mReleaseTimer.mTime) > kConfrontTimerEpsilon)) {
            mFlag4d = 1u;
            notifyRewardObj_();
            botw::abi::call<void>(0x0279bc90u, this);
        }

        mAlertTimer.tick();
        if (!(static_cast<f32>(mAlertTimer.mTime) > kConfrontTimerEpsilon) &&
            static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3) {
            const f32 rand_sec = std::fma(randomF32(globalRandom()), 5.0f, 10.0f);
            mAlertTimer.reset(rand_sec * 30.0f);
            botw::abi::call<void>(0x0279bd94u, this);
        }
    } else {
        if (flag24)
            mFlag4c = 0u;
        mReleaseTimer.reset(3600.0f);

        if (flag24 && static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3) {
            botw::GuestLocal<sead::Vector3f> pos(
                readActorPos(reinterpret_cast<const ConfrontActorView*>(rawPtr(mActor))));
            const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), target_pos.ptr());
            if (dist < static_cast<f32>(*rawPtr(mTerrorDistAfterPlayerRescue_s)))
                botw::abi::call<void>(0x0279bd94u, this);
        }
    }

    botw::abi::call<void>(0x02b41a80u, rawPtr(mActor), target_vel.ptr());
    propagateTargetPos(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u), target_pos.ptr());
    releaseHandle(handle.ptr());
}

void NPCConfrontEnemy::updateBattleChild_(bool, bool) {
    botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);
    botw::GuestLocal<sead::Vector3f> target_pos(*rawPtr(mTargetPos_d));
    botw::GuestLocal<sead::Vector3f> target_vel(*rawPtr(mTargetPos_d));

    botw::GuestLocal<ConfrontLinkStorage> link;
    botw::abi::call<void>(0x0378dca0u, link.ptr());
    botw::abi::call<u32>(0x0279af78u, this, link.ptr());

    if (botw::abi::call<u32>(0x0378da88u, link.ptr()) != 0u) {
        botw::GuestLocal<ConfrontAcquireHandle> handle;
        acquireHandleFromLink(link.ptr(), handle.ptr());
        readHandlePosAndVel(handle.ptr(), *target_pos, *target_vel);
        releaseHandle(handle.ptr());
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFailed(child)) {
        botw::GuestLocal<sead::Vector3f> dir;
        if (botw::abi::call<u32>(0x0279c624u, this, dir.ptr()) != 0u) {
            const auto* actor = reinterpret_cast<const ConfrontActorView*>(rawPtr(mActor));
            const sead::Vector3f front = readActorFront(actor);
            botw::GuestLocal<sead::Vector3f> pos(readActorPos(actor));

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
            angles->y = kConfrontHalfPi * sign;
            angles->z = 0.0f;
            botw::GuestLocal<Matrix33fStorage> mtx;
            botw::abi::call<void>(0x020225b4u, mtx.ptr(), angles.ptr());
            botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), dir.ptr(), dir.ptr());

            pos->x += dir->x;
            pos->y += dir->y;
            pos->z += dir->z;
            botw::abi::call<void>(0x0279c9f0u, this, pos.ptr());
        } else {
            botw::abi::call<void>(0x0279cafcu, this);
        }
    } else {
        auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(cur)) {
            if (mFlag4f == 0u) {
                mFlag4c = 1u;
                if (mFlag50 == 0u)
                    botw::abi::call<void>(0x0279bc90u, this);
                else
                    botw::abi::call<void>(0x0279aa38u, this, 1u);
            } else {
                botw::abi::call<void>(0x0279aa38u, this, 1u);
            }
        } else {
            auto* cur2 = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
            if (aiIsChildChangeable(cur2) && botw::abi::call<u32>(0x0279af78u, this, 0u) == 0u)
                botw::abi::call<void>(0x0279aa38u, this, 1u);
        }
    }

    botw::abi::call<void>(0x02b41a80u, rawPtr(mActor), target_vel.ptr());

    propagateTargetPos(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u),
                       rawPtr(mTargetPos_d));

    botw::GuestLocal<be<f32>> terror_f32;
    *terror_f32 = static_cast<f32>(static_cast<s32>(*rawPtr(mTerrorLevel_d)));
    propagateTreeVar(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u), 0x0279ee20u,
                     0x0279f5d0u, terror_f32.ptr(), rodataStr<0x1012e828u>("TerrorLevel"));

    botw::GuestLocal<u8> is_battle_start(static_cast<u8>(mFlag4e));
    propagateTreeVar(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u), 0x0279eedcu,
                     0x0279f868u, is_battle_start.ptr(), rodataStr<0x1012e840u>("IsBattleStart"));

    propagateTreeVar(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u), 0x030ec3d8u,
                     0x0279f9b4u, link.ptr(), rodataStr<0x1012e850u>("EnemyLink"));

    botw::abi::call<void>(0x0378da14u, link.ptr());
}

void NPCConfrontEnemy::updateFaintChild_(bool flag24) {
    botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);
    mStandUpTimer.tick();
    if (static_cast<f32>(mStandUpTimer.mTime) > kConfrontTimerEpsilon)
        return;

    if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3 || flag24)
        mStandUpTimer.reset(300.0f);
    else
        aiChangeChildRaw(this, rodataStr<0x1012e80cu>("立ち上がる"), nullptr);
}

void NPCConfrontEnemy::updateStandUpChild_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;

    botw::abi::call<void>(0x0294c7ecu, rawPtr(mActor), 0u);
    if (botw::abi::call<u32>(0x0279ba40u, this) != 0u) {
        botw::abi::call<void>(0x02b42140u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x0279b948u, this);
        return;
    }

    mFlag4d = 1u;
    notifyRewardObj_();
    botw::abi::call<void>(0x0279bc90u, this);
}

void NPCConfrontEnemy::updateRewardChild_(const void* global_target_pos) {
    bool is_state3 = false;
    if (botw::abi::call<u32>(0x0378da88u, mSub90) != 0u) {
        botw::GuestLocal<ConfrontAcquireHandle> handle;
        acquireHandleFromLink(mSub90, handle.ptr());
        is_state3 = botw::abi::call<u32>(0x0202d630u, handle.ptr()) != 0u;
        releaseHandle(handle.ptr());
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child) || is_state3) {
        aiSetFinished(this);
        return;
    }

    mFaintTimer.tick();
    if (mFaintTimer.passed(0.0f))
        aiCallWithName<void>(0x02b3fb5cu, rawPtr(mActor),
                             rodataStr<0x1012e894u>("ClearTerrorEnemy"));

    if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3) {
        botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0279ef78u);
        pack->mCount = 0;

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e834u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x1012e7dcu>("抜刀"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0279f014u, 0u, 0u);
    }

    const void* arg = botw::abi::call<const void*>(0x02b62ba8u);
    botw::abi::call<void>(0x02b41b24u, rawPtr(mActor), arg);
    propagateTargetPos(virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u),
                       global_target_pos);
}

void NPCConfrontEnemy::calc_() {
    if (rawPtr(mNpcActor48) == nullptr) {
        aiSetFailed(this);
        return;
    }

    const bool flag24 = botw::abi::call<u32>(0x0279b5f8u, this) != 0u;
    const bool flag25 = botw::abi::call<u32>(0x0279b798u, this) != 0u;
    mFlag4f = (mFlag4f != 0u || flag24) ? 1u : 0u;
    mFlag50 = (mFlag50 != 0u || flag25) ? 1u : 0u;

    const void* global_target_pos = botw::abi::call<const void*>(0x02b62a40u);
    botw::abi::call<void>(0x0279ac74u, this);
    const s32 terror_arg = (static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 3) ? 3 : 0;
    botw::abi::call<void>(0x02b41e74u, rawPtr(mActor), terror_arg);

    if (mFlag4e == 0u)
        tryHandleEnemySeen_();

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012e7dcu>("抜刀"))) {
        updateDrawWeaponChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e7ecu>("納刀"))) {
        updateSheatheWeaponChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e874u>("アラート"))) {
        updateAlertChild_(flag24, flag25);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e7e4u>("戦闘"))) {
        updateBattleChild_(flag24, flag25);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e7f4u>("退く"))) {
        auto* actor = reinterpret_cast<ConfrontActorView*>(rawPtr(mActor));
        botw::abi::call<u32>(0x03713060u, rawPtr(actor->mSub394), 9u, 0u, 180.0f);
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(child))
            botw::abi::call<void>(0x0279aa38u, this, 0u);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e884u>("一時待機"))) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(child))
            botw::abi::call<void>(0x0279aa38u, this, 0u);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e85cu>("気絶前振り向き"))) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(child))
            botw::abi::call<void>(0x0279cafcu, this);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e7fcu>("気絶"))) {
        updateFaintChild_(flag24);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e80cu>("立ち上がる"))) {
        updateStandUpChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e804u>("お礼"))) {
        updateRewardChild_(global_target_pos);
    }
}

NPCConfrontEnemy* NPCConfrontEnemy::construct(NPCConfrontEnemy* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCConfrontEnemy*>(detail::allocObject(0x160u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1012e948u);

    for (s32 off = 0x20; off < 0x4c; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x4c; off <= 0x50; ++off)
        detail::writeField<u8>(self, off, 0u);

    const u32 f_600 = detail::readGlobal<u32>(0x1012e600u);
    for (s32 off = 0x54; off <= 0x84; off += 12) {
        detail::writeField<u32>(self, off, f_600);
        detail::writeField<u32>(self, off + 4, f_600);
        detail::writeField<u32>(self, off + 8, f_600);
    }

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x90));
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x9c), 0x78u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x9c), 10u, 0x0cu, 0x0279ef30u);
    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0x114));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x150));
    detail::writeField<u32>(self, 0x15c, f_600);
    return self;
}

void NPCConfrontEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (rawPtr(mNpcActor48) == nullptr) {
        aiSetFailed(this);
        return;
    }

    auto* actor = reinterpret_cast<ConfrontActorView*>(rawPtr(mActor));
    auto* sub3b0 = rawPtr(actor->mSub3b0);
    sub3b0->mFlagsC = static_cast<u32>(sub3b0->mFlagsC) | 0x00040000u;

    actor = reinterpret_cast<ConfrontActorView*>(rawPtr(mActor));
    {
        botw::GuestLocal<sead::SafeString> empty(rodataStr<0x1012e6f4u>(""));
        botw::abi::call<void>(0x0370ee34u, rawPtr(actor->mSub394), 59u, empty.ptr(), 0u);
    }
    botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
    botw::abi::call<void>(0x02b42d9cu, rawPtr(mActor), mSub114);
    botw::abi::call<void>(0x0279a71cu, this, mSub90);

    if (botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0x207cbce1u) != 0u)
        botw::abi::call<void>(0x0339a080u, rawPtr(mActor));

    if (*reinterpret_cast<const u8*>(rawPtr(mIsReturnFromDemo_d)) != 0u) {
        botw::abi::call<void>(0x0279aa38u, this, 1u);
        return;
    }

    if ((static_cast<u32>(static_cast<s32>(*rawPtr(mTerrorLayer_d))) & 0x100u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e70cu>("TerrorAnimal"));
        botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), key.ptr());
    }

    mFlag50 = 0u;
    mFlag4c = 0u;
    mFlag4d = 0u;
    mFlag4f = 0u;
    mFlag4e = 0u;
    reinterpret_cast<NpcExtView*>(rawPtr(mNpcActor48))->mFieldB7c = 4u;
    botw::abi::call<void>(0x02b41cd4u, rawPtr(mActor), 0x4u);
    reinterpret_cast<NpcExtView*>(rawPtr(mNpcActor48))->mFieldB6c = 0u;
    botw::abi::call<void>(0x0279ac0cu, this);
    botw::abi::call<void>(0x0279ac74u, this);

    if (botw::abi::call<u32>(0x02950df8u, rawPtr(mActor), 0u) != 0u) {
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0279ef78u);
        pack->mCount = 0;

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e700u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x1012e6f8u>("抜刀"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0279f014u, 0u, 0u);
    } else if (botw::abi::call<u32>(0x0279af78u, this, 0u) != 0u) {
        botw::abi::call<void>(0x0279b250u, this);
    } else {
        botw::abi::call<void>(0x0279aa38u, this, 1u);
    }
}

bool NPCConfrontEnemy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce3cu, 0x1048ce38u, 0x1012e624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012e614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012e604u>>(type);
}

void NPCConfrontEnemy::loadParams_() {
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mRewardDistance_s, "RewardDistance");
    getStaticParam(&mTerrorDistAfterPlayerRescue_s, "TerrorDistAfterPlayerRescue");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

BOTW_EXPORT(0x0279a3dc, &NPCConfrontEnemy::construct);
BOTW_EXPORT(0x0279b3a0, &NPCConfrontEnemy::enter_);
BOTW_EXPORT(0x0279cb88, &NPCConfrontEnemy::calc_);
BOTW_EXPORT(0x0279fb48, &NPCConfrontEnemy::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0279e4e0, &NPCConfrontEnemy::loadParams_);

} // namespace uking::ai
