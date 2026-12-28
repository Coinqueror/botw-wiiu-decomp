// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAttack.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NpcActorView {
    BOTW_PAD(0x0, 0x53c);
    gptr<void> mSub53c;
    BOTW_PAD(0x540, 0x148);
    gptr<char> mStrBuf688;
    BOTW_PAD(0x68c, 0x04);
    be<s32> mStrBufSize690;
    BOTW_PAD(0x694, 0x4a0);
    be<u32> mFlagsB34;
};
BOTW_CHECK_OFFSET(NpcActorView, mSub53c, 0x53c);
BOTW_CHECK_OFFSET(NpcActorView, mStrBuf688, 0x688);
BOTW_CHECK_OFFSET(NpcActorView, mStrBufSize690, 0x690);
BOTW_CHECK_OFFSET(NpcActorView, mFlagsB34, 0xb34);

struct ParamSlotView {
    BOTW_PAD(0x0, 0xcc);
    be<u32> mValueCc;
    BOTW_PAD(0xd0, 0x0c);
    be<u32> mValueDc;
};
BOTW_CHECK_OFFSET(ParamSlotView, mValueCc, 0xcc);
BOTW_CHECK_OFFSET(ParamSlotView, mValueDc, 0xdc);

struct ParamArrayView {
    BOTW_PAD(0x0, 0x240);
    be<u32> mCount;
    gptr<gptr<ParamSlotView>> mEntries;
};
BOTW_CHECK_OFFSET(ParamArrayView, mCount, 0x240);
BOTW_CHECK_OFFSET(ParamArrayView, mEntries, 0x244);

struct ActorParamHolderView {
    BOTW_PAD(0x0, 0x78);
    gptr<ParamArrayView> mParams;
};
BOTW_CHECK_OFFSET(ActorParamHolderView, mParams, 0x78);

struct ActorRootView {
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
    BOTW_PAD(0x398, 0x04);
    gptr<ActorParamHolderView> mHolder;
};
BOTW_CHECK_OFFSET(ActorRootView, mFrontX, 0x200);
BOTW_CHECK_OFFSET(ActorRootView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorRootView, mFrontY, 0x210);
BOTW_CHECK_OFFSET(ActorRootView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorRootView, mFrontZ, 0x220);
BOTW_CHECK_OFFSET(ActorRootView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(ActorRootView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ActorRootView, mHolder, 0x39c);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

struct ActorAcquireHandle {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mPtr4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};

struct TargetPosCallback {
    be<s16> mDelta{};
    be<s16> mIndex{};
    be<u32> mFunc{};
};

constexpr f32 kTimerEpsilon = 1.1920928955078125e-07f;
constexpr u32 kNpcFlagAttacking = 0x1000u;

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012d278u>;

f32 signedToFloat(u32 bits) { return static_cast<f32>(static_cast<s32>(bits)); }

sead::Vector3f actorNegFront(const ActorRootView* actor) {
    sead::Vector3f neg;
    neg.x = -static_cast<f32>(actor->mFrontX);
    neg.y = -static_cast<f32>(actor->mFrontY);
    neg.z = -static_cast<f32>(actor->mFrontZ);
    return neg;
}

f32 actorDistToTarget(const ActorRootView* actor, const void* target_pos) {
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = static_cast<f32>(actor->mPosX);
    pos->y = static_cast<f32>(actor->mPosY);
    pos->z = static_cast<f32>(actor->mPosZ);
    return botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), target_pos);
}

ParamSlotView* actorGParamSlot38(const ActorRootView* actor) {
    auto* arr = rawPtr(rawPtr(actor->mHolder)->mParams);
    gptr<ParamSlotView>* entry = rawPtr(arr->mEntries);
    if (static_cast<u32>(arr->mCount) > 38u)
        entry += 38;
    return rawPtr(*entry);
}

void clearNpcAttackFlag(void* npc_ptr) {
    auto* npc = reinterpret_cast<NpcActorView*>(npc_ptr);
    npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~kNpcFlagAttacking;
}

bool acquireEnemyHandle(const void* enemy_link, ActorAcquireHandle* handle, bool& flag21,
                        bool& flag23, bool& flag27) {
    handle->mFlag0 = 0u;
    handle->mPtr4 = 0u;
    handle->mFlag8 = 0u;
    if (!enemy_link)
        return false;

    const s32 id = static_cast<s32>(fieldAt<be<s32>>(enemy_link, 0x04u));
    if (id == -1) {
        botw::abi::call<u32>(0x031f9dc0u, handle, nullptr);
        return false;
    }

    void* mgr = rawPtr(fieldAt<gptr<void>>(enemy_link, 0x00u));
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
    const u8 flag = fieldAt<u8>(enemy_link, 0x08u);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, id, flag);
    u32 acquired = 0u;
    if (proc) {
        void* cast_actor = dynamicCast<ActorTypeNode>(proc, 0xe8u);
        acquired = botw::abi::call<u32>(0x031f9dc0u, handle, cast_actor);
    }
    if (lock)
        botw::abi::call<void>(0x030bb69cu, lock);
    if (!acquired)
        return false;

    flag21 = botw::abi::call<u32>(0x02aff0a0u, handle) != 0u;
    flag27 = flag21 || botw::abi::call<u32>(0x02aff16cu, handle) != 0u;
    flag23 = botw::abi::call<u32>(0x02aff238u, handle) != 0u;
    return true;
}

void releaseEnemyHandle(ActorAcquireHandle* handle) {
    botw::abi::call<void>(0x031f9d70u, handle, 2u);
}

void copySafeStringToNpc(NpcActorView* npc, const char* src_top) {
    botw::GuestLocal<sead::SafeString> src(src_top);
    char* dst = rawPtr(npc->mStrBuf688);
    src->callAssureTermination();
    const char* cur = rawPtr(src->mStringTop);
    if (dst == cur)
        return;

    src->callAssureTermination();
    const char null_char = *rodataStr<0x10263a00u>("");
    const char* s = rawPtr(src->mStringTop);
    s32 len = 0;
    while (static_cast<u8>(s[len]) != static_cast<u8>(null_char)) {
        ++len;
        if (len >= sead::SafeString::kMaxLength) {
            len = 0;
            break;
        }
    }
    const s32 buf_size = static_cast<s32>(npc->mStrBufSize690);
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(0x04004fd0u, dst, cur, static_cast<u32>(len), 0u);
    dst[len] = null_char;
}

} // namespace

void NPCAttack::ActionTimer::tick() { botw::abi::call<void>(0x037924b4u, this); }

void NPCAttack::ActionTimer::reset(f32 time) {
    mTime = time;
    mPrevTime = time;
    mRate = -1.0f;
}

void NPCAttack::propagateTargetPos_() const {
    auto* node = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    void* target_pos = rawPtr(mTargetPos_d);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d37cu>("TargetPos"));
    botw::GuestLocal<TargetPosCallback> callback;
    callback->mDelta = 0;
    callback->mIndex = -1;
    callback->mFunc = 0x0278f20cu;

    do {
        const u8 flags = fieldAt<u8>(node, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 29u, i);
                botw::GuestLocal<TargetPosCallback> cb_copy(*callback);
                botw::abi::call<void>(0x0278fa0cu, sub, target_pos, key.ptr(), cb_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x0278f20cu, static_cast<u8*>(static_cast<void*>(node)) + 4u,
                              target_pos, key.ptr());
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 25u);
    } while (node != nullptr);
}

void NPCAttack::resetActionTimer_() {
    const u32 r1 = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const s32 sign = static_cast<s32>(r1 & 2u) - 1;
    const u32 play = static_cast<u32>(static_cast<s32>(*rawPtr(mActionTimePlay_s)));
    const u32 r2 = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const u32 delta = static_cast<u32>((static_cast<u64>(r2) * static_cast<u64>(play)) >> 32);
    const s32 base = static_cast<s32>(*rawPtr(mActionBaseTime_s));
    const f32 time = signedToFloat(static_cast<u32>(base + sign * static_cast<s32>(delta)));
    reinterpret_cast<ActionTimer*>(&mActionTimer0)->reset(time);
}

void NPCAttack::resetGuardTimer_() {
    const u32 raw_time = (mFlag4c != 0u)
                             ? static_cast<u32>(static_cast<s32>(*rawPtr(mGuardModeTime_s)))
                             : static_cast<u32>(static_cast<s32>(*rawPtr(mAttackModeTime_s)));
    reinterpret_cast<ActionTimer*>(&mGuardTimer0)->reset(signedToFloat(raw_time));
}

void NPCAttack::resetChanceTimer_() {
    const u32 raw_time = static_cast<u32>(static_cast<s32>(*rawPtr(mEnemyChanceTime_s)));
    reinterpret_cast<ActionTimer*>(&mChanceTimer0)->reset(signedToFloat(raw_time));
}

void NPCAttack::changeChildToWait_() {
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0278f274u);
    pack->mCount = 0;

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d37cu>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d36cu>("TerrorOccurring"));
        botw::abi::call<void>(0x030ec860u, pack.ptr(), 1u, key.ptr(), -1);
    }
    aiChangeChildRaw(this, rodataStr<0x1012d33cu>("待機"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0278f310u, 0u, 0u);
}

void NPCAttack::tryTriggerFlag4d_() {
    const u32 roll = randomU32(globalRandom(), 100u);
    const auto* slot = actorGParamSlot38(reinterpret_cast<const ActorRootView*>(rawPtr(mActor)));
    const f32 rate = (mFlag4c != 0u) ? 0.5f : 1.0f;
    const f32 threshold = signedToFloat(static_cast<u32>(slot->mValueDc)) * rate;
    if (signedToFloat(roll) < threshold)
        mFlag4d = 1u;
}

void NPCAttack::changeChildToGuard_() {
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0278f274u);
    pack->mCount = 0;

    botw::GuestLocal<sead::Vector3f> neg_front(
        actorNegFront(reinterpret_cast<const ActorRootView*>(rawPtr(mActor))));
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d334u>("MoveDir"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), neg_front.ptr(), key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x1012d388u>("ガード"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0278f310u, 0u, 0u);
}

void NPCAttack::handleRetreatOrFail_() {
    if (*reinterpret_cast<const u8*>(rawPtr(mIsBattleStart_d)) == 0u) {
        changeChildToGuard_();
        return;
    }
    const s32 next = static_cast<s32>(mActionParam50) - 1;
    mActionParam50 = static_cast<u32>(next);
    if (next <= 0) {
        aiSetFailed(this);
        return;
    }
    tryTriggerFlag4d_();
    changeChildToGuard_();
}

void NPCAttack::changeChildToMoveDir_() {
    auto* actor = reinterpret_cast<ActorRootView*>(rawPtr(mActor));
    f32 angle = 0.0f;
    if (mFlag4c != 0u) {
        if (actorDistToTarget(actor, rawPtr(mTargetPos_d)) < 4.0f)
            angle = 180.0f;
        else if (static_cast<s32>(randomU32(globalRandom(), 100u)) < 75)
            angle = 180.0f;
    } else {
        if (actorDistToTarget(actor, rawPtr(mTargetPos_d)) < 2.0f)
            return;
        if (static_cast<s32>(randomU32(globalRandom(), 100u)) < 25)
            angle = 180.0f;
    }

    botw::abi::call<u32>(0x03713060u, rawPtr(actor->mSub394), 9u, 0u, angle);
    aiChangeChildRaw(this, rodataStr<0x1012d344u>("移動"), nullptr);
}

void NPCAttack::updateWaitChild_(bool flag21, bool flag23, bool flag27) {
    propagateTargetPos_();

    auto* action_timer = reinterpret_cast<ActionTimer*>(&mActionTimer0);
    action_timer->tick();
    bool timer_expired = false;
    if (!(static_cast<f32>(action_timer->mTime) > kTimerEpsilon)) {
        timer_expired = true;
        resetActionTimer_();
    }

    auto* guard_timer = reinterpret_cast<ActionTimer*>(&mGuardTimer0);
    guard_timer->tick();
    if (!(static_cast<f32>(guard_timer->mTime) > kTimerEpsilon)) {
        mFlag4c = static_cast<u8>(static_cast<u8>(mFlag4c) ^ 1u);
        resetGuardTimer_();
    }

    if (botw::abi::call<u32>(0x0278cb5cu, this) != 0u) {
        resetActionTimer_();
        resetChanceTimer_();
        handleRetreatOrFail_();
        return;
    }

    if (!timer_expired)
        return;
    if (static_cast<s32>(randomU32(globalRandom(), 100u)) >=
        static_cast<s32>(*rawPtr(mActionRate_s)))
        return;

    if (flag21) {
        botw::abi::call<void>(0x0278cc44u, this);
        return;
    }

    if (*reinterpret_cast<const u8*>(rawPtr(mIsBattleStart_d)) != 0u && mFlag4c == 0u &&
        (flag23 || (!flag27 && static_cast<s32>(randomU32(globalRandom(), 100u)) <
                                   static_cast<s32>(*rawPtr(mAttackRate_s))))) {
        botw::abi::call<void>(0x0278cc9cu, this);
        return;
    }

    changeChildToMoveDir_();
}

void NPCAttack::updateMoveChild_() {
    if (botw::abi::call<u32>(0x0278cb5cu, this) != 0u) {
        handleRetreatOrFail_();
        return;
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(child))
        changeChildToWait_();
}

void NPCAttack::updateApproachChild_() {
    propagateTargetPos_();
    if (botw::abi::call<u32>(0x0278cd70u, this) != 0u)
        botw::abi::call<void>(0x0278ce30u, this);
}

void NPCAttack::updateRetreatChild_() {
    if (botw::abi::call<u32>(0x0278cb5cu, this) != 0u) {
        handleRetreatOrFail_();
        return;
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;
    clearNpcAttackFlag(rawPtr(mNpcActor54));
    changeChildToWait_();
}

void NPCAttack::updateAttackChild_() {
    if (auto* link = rawPtr(mEnemyLink_d)) {
        if (botw::abi::call<u32>(0x0378da88u, link) != 0u)
            mFlag4e = static_cast<u8>(botw::abi::call<u32>(0x0278ce58u, this));
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;

    clearNpcAttackFlag(rawPtr(mNpcActor54));
    if (mFlag4e != 0u) {
        const s32 terror = toS32(static_cast<f32>(*rawPtr(mTerrorLevel_d)));
        if (terror < 3) {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
            aiChangeChildRaw(this, rodataStr<0x1012d364u>("勝利"), nullptr);
            return;
        }
        aiSetFinished(this);
    }
    changeChildToWait_();
}

void NPCAttack::updateGuardChild_(bool flag23) {
    if (botw::abi::call<u32>(0x0278cb5cu, this) != 0u) {
        handleRetreatOrFail_();
        return;
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;
    if (mFlag4d != 0u) {
        mFlag4d = 0u;
        resetChanceTimer_();
        if (flag23)
            botw::abi::call<void>(0x0278ce30u, this);
        return;
    }
    if (flag23) {
        auto* actor = reinterpret_cast<ActorRootView*>(rawPtr(mActor));
        botw::abi::call<u32>(0x03713060u, rawPtr(actor->mSub394), 9u, 0u, 0.0f);
        aiChangeChildRaw(this, rodataStr<0x1012d344u>("移動"), nullptr);
        return;
    }
    changeChildToWait_();
}

void NPCAttack::updateVictoryChild_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (!aiIsChildFinished(child))
        return;

    if (auto* npc = reinterpret_cast<NpcActorView*>(rawPtr(mNpcActor54))) {
        if (void* sub53c = rawPtr(npc->mSub53c)) {
            if (botw::abi::call<u32>(0x033a5e98u, sub53c) != 0u) {
                const char* name =
                    botw::abi::call<const char*>(0x033aad54u, sub53c, rawPtr(mActor));
                copySafeStringToNpc(npc, name);
            }
        }
    }
    aiSetFinished(this);
}

void NPCAttack::calc_() {
    if (rawPtr(mNpcActor54) == nullptr) {
        aiSetFailed(this);
        return;
    }

    botw::GuestLocal<ActorAcquireHandle> handle;
    bool flag21 = false;
    bool flag23 = false;
    bool flag27 = false;
    acquireEnemyHandle(rawPtr(mEnemyLink_d), handle.ptr(), flag21, flag23, flag27);

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012d33cu>("待機"))) {
        updateWaitChild_(flag21, flag23, flag27);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d344u>("移動"))) {
        updateMoveChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d34cu>("接近")) ||
               aiIsCurrentChildRaw(this, rodataStr<0x1012d354u>("後退"))) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1012d34cu>("接近")))
            updateApproachChild_();
        else
            updateRetreatChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d35cu>("攻撃"))) {
        updateAttackChild_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d388u>("ガード"))) {
        updateGuardChild_(flag23);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d364u>("勝利"))) {
        updateVictoryChild_();
    }

    releaseEnemyHandle(handle.ptr());
}

void NPCAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (auto* npc = reinterpret_cast<NpcActorView*>(rawPtr(mNpcActor54)))
        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x800u;

    mFlag4c = 1u;
    mFlag4d = 0u;

    const u32 r1 = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const s32 sign = static_cast<s32>(r1 & 2u) - 1;
    const u32 play = static_cast<u32>(static_cast<s32>(*rawPtr(mActionTimePlay_s)));
    const u32 r2 = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const u32 delta = static_cast<u32>((static_cast<u64>(r2) * static_cast<u64>(play)) >> 32);
    const s32 base = static_cast<s32>(*rawPtr(mActionBaseTime_s));
    const f32 action_time =
        static_cast<f32>(static_cast<s32>(base + sign * static_cast<s32>(delta)));
    mActionTimer0 = action_time;
    mActionTimer1 = action_time;
    mActionTimer2 = -1.0f;

    const f32 chance_time = static_cast<f32>(static_cast<s32>(*rawPtr(mEnemyChanceTime_s)));
    mChanceTimer0 = chance_time;
    mChanceTimer1 = chance_time;
    mChanceTimer2 = -1.0f;

    const f32 guard_time = static_cast<f32>(static_cast<s32>(*rawPtr(mGuardModeTime_s)));
    mGuardTimer0 = guard_time;
    mGuardTimer1 = guard_time;
    mGuardTimer2 = -1.0f;

    auto* actor = reinterpret_cast<ActorRootView*>(rawPtr(mActor));
    auto* arr = rawPtr(rawPtr(actor->mHolder)->mParams);
    gptr<ParamSlotView>* entry = rawPtr(arr->mEntries);
    if (static_cast<u32>(arr->mCount) > 38u)
        entry += 38;
    mActionParam50 = static_cast<u32>(rawPtr(*entry)->mValueCc);

    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0278f274u);
    pack->mCount = 0;

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d2e4u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d2d4u>("TerrorOccurring"));
        botw::abi::call<void>(0x030ec860u, pack.ptr(), 1u, key.ptr(), -1);
    }
    aiChangeChildRaw(this, rodataStr<0x1012d2ccu>("待機"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0278f310u, 0u, 0u);
}

bool NPCAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce04u, 0x1048ce08u, 0x1012d268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d248u>>(type);
}

void NPCAttack::loadParams_() {
    getStaticParam(&mActionBaseTime_s, "ActionBaseTime");
    getStaticParam(&mActionTimePlay_s, "ActionTimePlay");
    getStaticParam(&mActionRate_s, "ActionRate");
    getStaticParam(&mAttackRate_s, "AttackRate");
    getStaticParam(&mAttackModeTime_s, "AttackModeTime");
    getStaticParam(&mGuardModeTime_s, "GuardModeTime");
    getStaticParam(&mEnemyChanceTime_s, "EnemyChanceTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsBattleStart_d, "IsBattleStart");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mEnemyLink_d, "EnemyLink");
}

BOTW_EXPORT(0x0278c968, &NPCAttack::enter_);
BOTW_EXPORT(0x0278cfc8, &NPCAttack::calc_);
BOTW_EXPORT(0x0278fba0, &NPCAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0278c884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0278e954, &NPCAttack::loadParams_);

} // namespace uking::ai
