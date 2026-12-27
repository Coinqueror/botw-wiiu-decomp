#include "Game/Actor/AI/aiPriestBossIronBallRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

constexpr f32 kIronBallEps = 1.1920928955078125e-07f;
constexpr f32 kIronBallDampBase = 0.949999988079071f;
constexpr u16 kStateFlagSpawned = 0x0001u;
constexpr u16 kStateFlagGrabbed = 0x0002u;
constexpr u16 kStateFlagTimerInit = 0x0004u;
constexpr u16 kStateFlagTimerArmed = 0x0008u;
constexpr u16 kStateFlagClearOnFail = 0x0010u;
constexpr u16 kStateFlagActive = 0x0020u;
constexpr u16 kStateFlagUpdateMode = 0x0040u;
constexpr u16 kStateFlagEnabled = 0x0100u;
constexpr u16 kStateFlagAltMode = 0x0200u;

struct ActorSub3b0View {
    BOTW_PAD(0x00, 0x26);
    be<u16> flags{};
};
BOTW_CHECK_OFFSET(ActorSub3b0View, flags, 0x26);

struct IronBallActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> physBody{};
    BOTW_PAD(0xf8, 0x10c);
    be<f32> posX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> posY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> posZ{};
    BOTW_PAD(0x228, 0x13c);
    be<u32> flags364{};
    BOTW_PAD(0x368, 0x48);
    gptr<ActorSub3b0View> sub3b0{};
};
BOTW_CHECK_OFFSET(IronBallActorView, physBody, 0xf4);
BOTW_CHECK_OFFSET(IronBallActorView, posX, 0x204);
BOTW_CHECK_OFFSET(IronBallActorView, posY, 0x214);
BOTW_CHECK_OFFSET(IronBallActorView, posZ, 0x224);
BOTW_CHECK_OFFSET(IronBallActorView, flags364, 0x364);
BOTW_CHECK_OFFSET(IronBallActorView, sub3b0, 0x3b0);

struct OwnerView {
    BOTW_PAD(0x00, 0x2ec);
    u8 flag2ec{};
};
BOTW_CHECK_OFFSET(OwnerView, flag2ec, 0x2ec);

struct GlobalCtxView {
    BOTW_PAD(0x00, 0x10);
    gptr<void> field10{};
};
BOTW_CHECK_OFFSET(GlobalCtxView, field10, 0x10);

struct IronBallInitActorView {
    BOTW_PAD(0x00, 0x70c);
    gptr<void> field70c{};
};
BOTW_CHECK_OFFSET(IronBallInitActorView, field70c, 0x70c);

struct SpawnParamPack {
    be<u32> header0{};
    u8 body[0xc4]{};
    be<u32> tailC8{};
};
BOTW_CHECK_SIZE(SpawnParamPack, 0xcc);

using SpawnedTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864c8u, 0x104864ccu, 0x1013fb00u>;
using IronBallActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x1013fa78u>;
using LinkActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1013fa68u>;

struct IronBallActorRefLocal {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(IronBallActorRefLocal, 0x0c);

struct IronBallActorLinkView {
    gptr<void> mgr{};
    be<s32> id{};
    u8 flag{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(IronBallActorLinkView, 0x0c);

struct IronBallDeltaMgrView {
    BOTW_PAD(0x00, 0xc0);
    gptr<const be<f32>> deltaTimes[3]{};
};
BOTW_CHECK_OFFSET(IronBallDeltaMgrView, deltaTimes, 0xc0);

struct IronBallPtrArrayView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> count{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> buf{};
};
BOTW_CHECK_OFFSET(IronBallPtrArrayView, count, 0x0c);
BOTW_CHECK_OFFSET(IronBallPtrArrayView, buf, 0x14);

f32 getIronBallDeltaTime() {
    auto* mgr =
        reinterpret_cast<IronBallDeltaMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x1047c258u>()));
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    return static_cast<f32>(*rawPtr(mgr->deltaTimes[idx]));
}

sead::Vector3f stepIronBallToward(const sead::Vector3f& cur_pos, const sead::Vector3f& target_pos) {
    const f32 damp_dt = getIronBallDeltaTime();
    const f32 damp = 1.0f - botw::abi::call<f32>(0x0421067cu, kIronBallDampBase, damp_dt);
    const f32 max_speed = getIronBallDeltaTime();
    const f32 min_dist = getIronBallDeltaTime() * 0.0f;

    sead::Vector3f diff;
    diff.x = target_pos.x - cur_pos.x;
    diff.y = target_pos.y - cur_pos.y;
    diff.z = target_pos.z - cur_pos.z;

    botw::GuestLocal<sead::Vector3f> diff_local(diff);
    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff_local.ptr());
    if (!(dist > min_dist))
        return target_pos;

    const f32 scaled = botw::abi::call<f32>(0x03c6fcf0u, diff_local.ptr()) * damp;
    if (scaled > max_speed) {
        const f32 sq_len = std::fma(diff.z, diff.z, std::fma(diff.x, diff.x, diff.y * diff.y));
        if (sq_len > 0.0f) {
            const f32 inv_len = invSqrt(sq_len) * max_speed;
            diff.x = diff.x * inv_len;
            diff.y = diff.y * inv_len;
            diff.z = diff.z * inv_len;
        }
    } else if (scaled < min_dist) {
        const f32 sq_len = std::fma(diff.z, diff.z, std::fma(diff.x, diff.x, diff.y * diff.y));
        if (sq_len > 0.0f) {
            const f32 inv_len = invSqrt(sq_len) * min_dist;
            diff.x = diff.x * inv_len;
            diff.y = diff.y * inv_len;
            diff.z = diff.z * inv_len;
        }
    } else {
        diff.x = diff.x * damp;
        diff.y = diff.y * damp;
        diff.z = diff.z * damp;
    }

    sead::Vector3f next_pos;
    next_pos.x = cur_pos.x + diff.x;
    next_pos.y = cur_pos.y + diff.y;
    next_pos.z = cur_pos.z + diff.z;
    return next_pos;
}

#if BOTW_GUEST_LAYOUT
void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initLinkSlot(void* base, u32 offset, u32 derived_vtable) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x1013fa88u;
    botw::abi::call<void>(0x0378dca0u, slot);
    fieldAt<be<u32>>(slot, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x14u) = 0u;
    fieldAt<be<u32>>(slot, 0x18u) = 0u;
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = derived_vtable;
}
#endif

} // namespace

PriestBossIronBallRoot* PriestBossIronBallRoot::construct(PriestBossIronBallRoot* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossIronBallRoot*>(kOperatorNew, 0x1c8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1013fca4u);

    for (u32 off = 0x24u; off <= 0x30u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263910u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x3cu);
    fieldAt<be<u16>>(self, 0x48u) = 0u;
    initVec3(self, 0x4cu, 0.0f, 0.0f, 0.0f);

    initLinkSlot(self, 0x58u, 0x101ad830u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x7cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x88u);
    fieldAt<sead::Vector3f>(self, 0x94u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    for (u32 off = 0xb8u; off <= 0xc4u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    initLinkSlot(self, 0xc8u, 0x101acf60u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xecu);
    fieldAt<be<u32>>(self, 0xf8u) = 0u;

    initLinkSlot(self, 0xfcu, 0x101ad4f0u);
    fieldAt<be<u32>>(self, 0x120u) = 0u;
    fieldAt<be<u32>>(self, 0x130u) = 0u;
    fieldAt<be<u32>>(self, 0x134u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x138u);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x144u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x148u) = 0x080000dau;
    fieldAt<u8>(self, 0x14cu) = 0u;
    fieldAt<be<u32>>(self, 0x150u) = 0x1013fac0u;
    fieldAt<be<u32>>(self, 0x154u) = 0u;
    fieldAt<be<u32>>(self, 0x164u) = 0u;
    fieldAt<be<u32>>(self, 0x168u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x16cu);

    fieldAt<be<u32>>(self, 0x178u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x17cu) = 0x080000deu;
    fieldAt<u8>(self, 0x180u) = 0u;
    fieldAt<be<u32>>(self, 0x184u) = 0x1013fad8u;
    fieldAt<be<u32>>(self, 0x188u) = 0u;
    fieldAt<be<u32>>(self, 0x18cu) = 1u;
    fieldAt<be<u32>>(self, 0x190u) = 0xffffffffu;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x194u);

    fieldAt<be<u32>>(self, 0x1a0u) = 0x1013fb28u;
    fieldAt<gptr<void>>(self, 0x1a4u) = self;
    fieldAt<be<u32>>(self, 0x1a8u) = 0x0000ffffu;
    fieldAt<be<u32>>(self, 0x1acu) = 0x0282a2acu;

    fieldAt<be<f32>>(self, 0x1b0u) = -1.0f;
    initVec3(self, 0x1b8u, 0.0f, 0.0f, 0.0f);
    fieldAt<be<u32>>(self, 0x1c4u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PriestBossIronBallRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x027fea28u, this, heap) == 0u)
        return false;

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        botw::GuestLocal<SpawnParamPack> pack{};
        pack.ptr()->header0 = 0u;
        pack.ptr()->tailC8 = 0x1013fa58u;
        botw::abi::call<void>(0x031f9818u, pack.ptr()->body);

        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam24));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb60u>("Param0"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }
        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam28));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb78u>("Param1"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }
        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam2c));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb6cu>("Param2"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }

        virtualCall<void>(&mActorName34, 0x4u, 2);
        auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* ctx =
            reinterpret_cast<GlobalCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, mgr, mActorName34.cstr(),
                                               rawPtr(ctx->field10), pack.ptr(), 1u, 0u);
        if (spawned != nullptr) {
            botw::abi::call<void>(0x0378dce8u, &mSub3c, spawned, 0u);
            if (void* iron_ball = dynamicCast<SpawnedTypeNode>(spawned, 0xe8u)) {
                botw::abi::call<void>(0x020050fcu, iron_ball, rawPtr(mActor));
            }
        }
    }

    auto* actor = reinterpret_cast<IronBallInitActorView*>(
        dynamicCast<IronBallActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (!actor)
        return false;

    actor->field70c = &mSub1a0;
    return true;
}

void PriestBossIronBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    botw::abi::call<void>(0x02c1a75cu, rawPtr(mActor));

    auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
    mFlag1b4 = 0;
    mStateFlags = 0;
    if (auto* sub = rawPtr(actor->sub3b0))
        sub->flags = static_cast<u16>(static_cast<u16>(sub->flags) & ~1u);
    botw::abi::call<void>(0x02b63234u, actor, 0, 0);

    void* physBody = rawPtr(reinterpret_cast<IronBallActorView*>(rawPtr(mActor))->physBody);
    if (physBody != nullptr)
        botw::abi::call<void>(0x03489294u, physBody, 0);

    vcallSelf<void, 0x124u>(this);

    if (physBody != nullptr && !(static_cast<f32>(mField1b0) > 0.0f))
        mField1b0 = botw::abi::call<f32>(0x0348cd20u, physBody);

    mLinkC8.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mLinkC8);
    virtualCall<void>(&mLinkC8, 0x20u, 2);

    mPendingLink.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mPendingLink);
    virtualCall<void>(&mPendingLink, 0x20u, 2);

    vcallSelf<void, 0x154u>(this);

    if (void* body = botw::abi::call<void*>(0x03798e3cu, rawPtr(mActor))) {
        constexpr f32 kEps = 1.1920928955078125e-07f;
        void* axis = botw::global_ptr_at<u8, 0x10549dd0u>();
        botw::abi::call<void>(0x03489708u, body, axis, kEps);
        botw::abi::call<void>(0x03489868u, body, axis, kEps);
    }

    botw::abi::call<void>(0x02828118u, this);
    botw::abi::call<void>(0x02b665f8u, rawPtr(mActor), 1.0f);
    botw::abi::call<void>(0x0282818cu, this);
    botw::abi::call<void>(0x037ad824u, actor, 4);
    actor->flags364 = static_cast<u32>(actor->flags364) & ~0x00010000u;

    auto* owner = botw::abi::call<OwnerView*>(0x027fe888u, this);
    if (owner != nullptr && owner->flag2ec != 0) {
        auto* curActor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = curActor->posX;
        pos->y = curActor->posY;
        pos->z = curActor->posZ;
        vcallSelf<void, 0x15cu>(this, 0, pos.ptr(), 0);
    }
}

void PriestBossIronBallRoot::clearPendingLink_() {
    mPendingLink.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mPendingLink);
    virtualCall<void>(&mPendingLink, 0x20u, 2u);
}

void PriestBossIronBallRoot::updateSpawnedLinkAndGrab_() {
    if (!hasStateFlag_(kStateFlagSpawned) || botw::abi::call<u32>(0x0378da88u, &mSub3c) == 0u)
        return;

    botw::GuestLocal<IronBallActorRefLocal> ref;
    ref->flag0 = 0u;
    ref->ptr4 = 0u;
    ref->flag8 = 0u;
    const auto* link = reinterpret_cast<const IronBallActorLinkView*>(&mSub3c);
    if (static_cast<s32>(link->id) == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* obj = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                           static_cast<s32>(link->id), link->flag);
        if (obj != nullptr) {
            void* cast_actor = dynamicCast<LinkActorTypeNode>(obj, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), cast_actor);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (botw::abi::call<u32>(0x030e0f04u, ref.ptr()) != 0u)
        botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);

    if (!hasStateFlag_(kStateFlagGrabbed) &&
        botw::abi::call<u32>(0x0378af4cu, rawPtr(mActor)) == 0u) {
        void* tag = rawPtr(botw::global_at<gptr<void>, 0x1046330cu>());
        botw::abi::call<void>(0x0383e968u, rawPtr(mActor), tag, 2u, 0u);
        mStateFlags = static_cast<u16>(static_cast<u16>(mStateFlags) | kStateFlagGrabbed);
        auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
        botw::abi::call<void>(0x02b62e68u, actor, 0u, 0u, 0u);
        if (auto* sub = rawPtr(actor->sub3b0))
            sub->flags = static_cast<u16>(static_cast<u16>(sub->flags) | 1u);
        if (void* phys = rawPtr(reinterpret_cast<IronBallActorView*>(rawPtr(mActor))->physBody))
            botw::abi::call<void>(0x03489294u, phys, 1u);
        virtualCall<void>(this, 0x0cu, 34u);
        virtualCall<void>(this, 0x0cu, 36u);
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void PriestBossIronBallRoot::handleSubState_() {
    botw::abi::call<void>(0x02828690u, this);
    void* sub = virtualCall<void*>(this, 0x0cu, 25u);
    if (virtualCall<u32>(sub, 0x0cu, 4u) != 0u || virtualCall<u32>(sub, 0x0cu, 3u) != 0u) {
        virtualCall<void>(this, 0x0cu, 41u);
        return;
    }

    if (virtualCall<u32>(sub, 0x0cu, 5u) == 0u)
        return;

    if (aiIsCurrentChildRaw(this, rodataStr<0x1013fbb4u>("\345\276\205\346\251\237"))) {
        if (hasStateFlag_(kStateFlagClearOnFail))
            clearPendingLink_();
        if (hasStateFlag_(kStateFlagActive))
            clearPendingLink_();
        if (mPendingLink.mFlag != 0u) {
            botw::abi::call<void>(0x0378dc60u, mActiveLink194, mSourceLink88);
            virtualCall<void>(this, 0x0cu, 42u, static_cast<u32>(mMoveModeBc), &mTargetOffset94,
                              static_cast<u32>(mFieldB8));
            clearPendingLink_();
        }
        return;
    }

    if (mLinkC8.mFlag != 0u || botw::abi::call<u32>(0x0378da88u, mActiveLink194) == 0u) {
        botw::abi::call<void>(0x028284fcu, this);
        virtualCall<void>(this, 0x0cu, 41u);
    }
}

void PriestBossIronBallRoot::updateTargetMotion_() {
    const sead::Vector3f target_pos = mTargetPosAc;
    auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
    sead::Vector3f cur_pos;
    cur_pos.x = actor->posX;
    cur_pos.y = actor->posY;
    cur_pos.z = actor->posZ;
    botw::GuestLocal<sead::Vector3f> next_pos(stepIronBallToward(cur_pos, target_pos));
    if (void* phys = rawPtr(reinterpret_cast<IronBallActorView*>(rawPtr(mActor))->physBody))
        botw::abi::call<void>(0x0348a4bcu, phys, next_pos.ptr(), 1u, kIronBallEps);
    clearPendingLink_();
}

void PriestBossIronBallRoot::updateGrabbedLinks_() {
    if (hasStateFlag_(kStateFlagGrabbed))
        return;

    void* tag_obj = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(tag_obj, 0x04u, 2u);
    const u32 key = static_cast<u32>(fieldAt<be<u32>>(tag_obj, 0x0u));
    auto* arr = botw::abi::call<IronBallPtrArrayView*>(0x037a7ef0u, rawPtr(mActor), key);
    if (arr == nullptr)
        return;

    const s32 count = static_cast<s32>(arr->count);
    for (s32 i = 0; i < count; ++i) {
        void* elem = (static_cast<u32>(i) < static_cast<u32>(arr->count))
                         ? rawPtr(rawPtr(arr->buf)[i])
                         : nullptr;
        if (elem != nullptr) {
            botw::abi::call<void>(0x03489a80u, elem, reinterpret_cast<u8*>(rawPtr(mActor)) + 0x1f8u,
                                  kIronBallEps);
        }
    }
}

void PriestBossIronBallRoot::calc_() {
    const char* wait_name = rodataStr<0x1013fbb4u>("\345\276\205\346\251\237");
    const char* recv_name = rodataStr<0x1013fbbcu>("\345\277\265\345\217\227\344\277\241");

    botw::abi::call<void>(0x027fea34u, this);
    if (hasStateFlag_(kStateFlagUpdateMode)) {
        if (hasStateFlag_(kStateFlagAltMode))
            virtualCall<void>(this, 0x0cu, 39u);
        else
            virtualCall<void>(this, 0x0cu, 38u);
    }

    if (hasStateFlag_(kStateFlagEnabled))
        return;

    updateSpawnedLinkAndGrab_();

    bool active = false;
    if (void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 127u))
        active = virtualCall<bool>(sub, 0x0u, 2u);

    if (active) {
        if (!hasStateFlag_(kStateFlagActive))
            botw::abi::call<void>(0x028284fcu, this);
        mStateFlags = static_cast<u16>(static_cast<u16>(mStateFlags) | kStateFlagActive);
        if (!aiIsCurrentChildRaw(this, wait_name)) {
            clearPendingLink_();
            virtualCall<void>(this, 0x0cu, 41u);
            return;
        }
    }

    const bool should_restore_gravity =
        hasStateFlag_(kStateFlagActive) && aiIsCurrentChildRaw(this, wait_name) && !active;
    if (should_restore_gravity &&
        botw::abi::call<f32>(0x02b665a4u, rawPtr(mActor)) < 0.10000000149011612f) {
        botw::abi::call<void>(0x02b665f8u, rawPtr(mActor), 1.0f);
    }

    if (active && hasStateFlag_(kStateFlagTimerArmed)) {
        const f32 param_f = static_cast<f32>(static_cast<s32>(*rawPtr(mParam30)));
        if (param_f > 0.0f) {
            if (!hasStateFlag_(kStateFlagTimerInit)) {
                mStateFlags = static_cast<u16>(static_cast<u16>(mStateFlags) | kStateFlagTimerInit);
                const f32 t = static_cast<f32>(static_cast<s32>(*rawPtr(mParam30)));
                mStateFlags =
                    static_cast<u16>(static_cast<u16>(mStateFlags) | kStateFlagTimerArmed);
                mTimer4c.x = t;
                mTimer4c.y = t;
                mTimer4c.z = -1.0f;
            } else if (hasStateFlag_(kStateFlagSpawned)) {
                mTimer4c.x = param_f;
                mTimer4c.y = param_f;
                mTimer4c.z = -1.0f;
                mStateFlags =
                    static_cast<u16>(static_cast<u16>(mStateFlags) | kStateFlagTimerArmed);
            }
        }
    }

    const bool was_active = active;
    handleSubState_();
    active =
        !was_active && aiIsCurrentChildRaw(this, recv_name) && !hasStateFlag_(kStateFlagSpawned);

    if (active && mPendingLink.mFlag != 0u && static_cast<u32>(mMoveModeBc) == 0u)
        updateTargetMotion_();

    updateGrabbedLinks_();
    if (mPendingLink.mFlag != 0u)
        clearPendingLink_();
}

bool PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d408u, 0x1048d404u, 0x1013faf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013fa48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013fa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013fa28u>>(type);
}

BOTW_EXPORT(0x028275f8, &PriestBossIronBallRoot::construct);
BOTW_EXPORT(0x02827edc, &PriestBossIronBallRoot::init_);
BOTW_EXPORT(0x028282c8, &PriestBossIronBallRoot::enter_);
BOTW_EXPORT(0x02828844, &PriestBossIronBallRoot::calc_);
BOTW_EXPORT(0x0282ad20, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282ad5c, &aiPostLeave);
BOTW_EXPORT(0x0282ad7c, &PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
