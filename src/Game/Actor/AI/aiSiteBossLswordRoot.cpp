// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSiteBossLswordRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using LswordEnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10156908u>;
using LswordBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10156918u>;
using LswordActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101568c8u>;

struct LswordSpawnPack {
    be<u32> header{};
    u8 inner[0xc4]{};
    gptr<const char> tailStr{};
};
BOTW_CHECK_SIZE(LswordSpawnPack, 0xcc);

struct LswordSpawnCtxView {
    BOTW_PAD(0x0, 0x10);
    gptr<void> param10{};
};
BOTW_CHECK_OFFSET(LswordSpawnCtxView, param10, 0x10);

struct LswordFixedStrView {
    be<u32> pad0{};
    gptr<char> buf{};
    be<u32> vtbl{};
    be<s32> capacity{};
};
BOTW_CHECK_OFFSET(LswordFixedStrView, buf, 0x04);
BOTW_CHECK_OFFSET(LswordFixedStrView, capacity, 0x0c);

constexpr f32 kWearScaleTime = 5.0f;
constexpr f32 kBaseScaleRange = 1.0f;
constexpr f32 kBigBallRange = 300.0f;
constexpr f32 kScaledAttackRatio = 0.8f;
constexpr f32 kFlameBallLifetime = 8.0f;
constexpr f32 kFlameBallRadius = 200.0f;
constexpr f32 kFlameBallSpread = 0.4f;
constexpr u32 kSpawnFlagMask = 0x2000u;

void initSpawnPack(LswordSpawnPack* pack) {
    pack->header = 0u;
    pack->tailStr = rodataStr<0x101568d8u>("");
    botw::abi::call<void>(0x031f9818u, pack->inner);
}

void setSpawnParamInt(LswordSpawnPack* pack, const char* key_str, s32 value) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<be<s32>> val(value);
    botw::abi::call<void>(0x031f9870u, pack->inner, val.ptr(), key.ptr(), 4u, 0u);
}

void setSpawnParamFloat(LswordSpawnPack* pack, const char* key_str, f32 value) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<be<f32>> val(value);
    botw::abi::call<void>(0x031f9870u, pack->inner, val.ptr(), key.ptr(), 4u, 2u);
}

void setSpawnParamVec3(LswordSpawnPack* pack, const char* key_str, const void* value) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::abi::call<void>(0x031f9870u, pack->inner, value, key.ptr(), 12u, 4u);
}

s32 attackStepMultiplier(const void* boss) {
    s32 mult = static_cast<s32>(botw::abi::call<u32>(0x02485dd8u));
    if (boss != nullptr) {
        const u32 mode = static_cast<u32>(fieldAt<be<s32>>(boss, 0xedcu));
        if (mode - 4u < 4u)
            mult = 3;
        else if (mode - 8u < 4u)
            mult = 4;
    }
    return mult;
}

void copySafeStringToFixed(void* fixed_str_obj, const char* src_str) {
    botw::GuestLocal<sead::SafeString> src(src_str);
    auto* dst = reinterpret_cast<LswordFixedStrView*>(fixed_str_obj);
    char* dst_buf = rawPtr(dst->buf);
    virtualCall<void>(src.ptr(), 0x04u, 2u);
    const char* src_cstr = src->cstr();
    if (dst_buf == src_cstr)
        return;

    virtualCall<void>(src.ptr(), 0x04u, 2u);
    const char* scan = src->cstr();
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    s32 len = 0;
    while (static_cast<u8>(scan[len]) != nul) {
        ++len;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
    const s32 cap = static_cast<s32>(dst->capacity);
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(0x04004fd0u, dst_buf, src_cstr, len, 0u);
    dst_buf[len] = static_cast<char>(nul);
}

struct LswordLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(LswordLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(LswordLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(LswordLinkData, mFlag8, 0x8);

struct LswordLinkEntry {
    BOTW_PAD(0x0, 0x10);
    LswordLinkData mLink{};
};
BOTW_CHECK_OFFSET(LswordLinkEntry, mLink, 0x10);

struct LswordListNode {
    gptr<LswordListNode> mPrev{};
    gptr<LswordListNode> mNext{};
    gptr<LswordLinkEntry> mEntry{};
};
BOTW_CHECK_OFFSET(LswordListNode, mNext, 0x4);
BOTW_CHECK_OFFSET(LswordListNode, mEntry, 0x8);

struct LswordEnemyView {
    BOTW_PAD(0x0, 0xbf0);
    LswordListNode mHead{};
};
BOTW_CHECK_OFFSET(LswordEnemyView, mHead, 0xbf0);

struct LswordActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(LswordActorRefLocal, 0xc);

void releasePartActor(void* parts_mgr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key_check(sead::SafeString::fromGuestAddr(key_addr));
    void* link_check = botw::abi::call<void*>(0x031271f0u, parts_mgr, key_check.ptr());
    if (!botw::abi::call<bool>(0x0378da88u, link_check))
        return;

    botw::GuestLocal<LswordActorRefLocal> ref;
    ref->mFlag8 = 0u;
    ref->mVal4 = 0u;
    ref->mFlag0 = 0u;

    botw::GuestLocal<sead::SafeString> key_lookup(sead::SafeString::fromGuestAddr(key_addr));
    auto* link = botw::abi::call<LswordLinkData*>(0x031271f0u, parts_mgr, key_lookup.ptr());
    if (static_cast<s32>(link->mIndex) != -1) {
        void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
        void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                              static_cast<s32>(link->mIndex), link->mFlag8);
        if (target != nullptr) {
            target = dynamicCast<LswordActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (mgr != nullptr)
            botw::abi::call<void>(0x030bb69cu, mgr);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }
    botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void removePartLink(void* parts_mgr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x03126cb0u, parts_mgr, key.ptr());
}

} // namespace

void SiteBossLswordRoot::destroy(SiteBossLswordRoot* self, u32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10156c28u);
#endif

    auto* enemy = reinterpret_cast<LswordEnemyView*>(
        dynamicCast<LswordEnemyTypeNode>(rawPtr(self->mActor), 0xe8u));
    if (enemy != nullptr) {
        void* parts_mgr = &enemy->mHead;
        releasePartActor(parts_mgr, 0x10156928u);
        releasePartActor(parts_mgr, 0x10156964u);
        releasePartActor(parts_mgr, 0x10156934u);
        releasePartActor(parts_mgr, 0x1015694cu);
        removePartLink(parts_mgr, 0x10156928u);
        removePartLink(parts_mgr, 0x10156964u);
        removePartLink(parts_mgr, 0x10156934u);
        removePartLink(parts_mgr, 0x1015694cu);
    }

    botw::abi::call<void>(0x028c5388u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void SiteBossLswordRoot::spawnFlameActor_(void* parts_mgr, const char* reg_key,
                                          const char* actor_name, void* spawn_pack,
                                          sead::Heap* heap) {
    (void)heap;
    void* spawn_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
    auto* spawn_ctx =
        reinterpret_cast<LswordSpawnCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
    void* spawned = botw::abi::call<void*>(0x037b5cb8u, spawn_mgr, actor_name,
                                           rawPtr(spawn_ctx->param10), spawn_pack, 1u, 0u);
    if (spawned == nullptr)
        return;

    botw::GuestLocal<sead::SafeString> reg(reg_key);
    botw::abi::call<void>(0x03126e5cu, parts_mgr, reg.ptr(), spawned);
    fieldAt<be<u32>>(spawned, 0x364u) =
        static_cast<u32>(fieldAt<be<u32>>(spawned, 0x364u)) | kSpawnFlagMask;
}

void SiteBossLswordRoot::initFlameBallInfo_(void* boss, s32 base_step) {
    const s32 total = static_cast<s32>(*mBigFireBallAttackPower_s) + base_step;
    const s32 scaled = static_cast<s32>(static_cast<f32>(total) * kScaledAttackRatio);
    botw::abi::call<void>(0x02b57a7cu, static_cast<u8*>(boss) + 0x1918u, 1u, total, scaled);

    u8* info = static_cast<u8*>(boss) + 0xf04u;
    if (info == nullptr)
        return;

    fieldAt<be<f32>>(info, 0x08u) = kFlameBallLifetime;
    fieldAt<be<f32>>(info, 0x0cu) = 0.0f;
    fieldAt<u8>(info, 0x04u) = 1u;
    copySafeStringToFixed(info + 0x0cu, rodataStr<0x10156a68u>("SiteBossFlameBall"));

    const s32 fb_mult = attackStepMultiplier(boss);
    const s32 fb_step = static_cast<s32>(*fieldAt<gptr<const be<s32>>>(this, 0x24u)) * fb_mult;
    u8* param_base = info + 0x04u;
    fieldAt<be<s32>>(param_base, 0x58u) = static_cast<s32>(*mFireBallAttackPower_s) + fb_step;
    fieldAt<be<f32>>(param_base, 0x5cu) = 1.0f;
    fieldAt<be<f32>>(param_base, 0x60u) = kFlameBallRadius;
    fieldAt<be<f32>>(param_base, 0x64u) = kFlameBallSpread;
    fieldAt<be<f32>>(param_base, 0x68u) = kFlameBallSpread;
    fieldAt<be<s32>>(param_base, 0x6cu) = static_cast<s32>(*mFireBallMinDamage_s) + fb_step;
    fieldAt<be<f32>>(param_base, 0x70u) = 0.0f;
    fieldAt<be<f32>>(param_base, 0x74u) = 1.0f;
    fieldAt<be<f32>>(param_base, 0x78u) = 0.0f;
    fieldAt<be<s32>>(param_base, 0x7cu) = 0;
}

bool SiteBossLswordRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x028c5430u, this, heap))
        return false;
    if (botw::abi::call<bool>(0x0294ba8cu))
        return true;

    auto* enemy =
        reinterpret_cast<LswordEnemyView*>(dynamicCast<LswordEnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy == nullptr)
        return true;

    void* boss = dynamicCast<LswordBossTypeNode>(rawPtr(mActor), 0xe8u);
    if (boss != nullptr) {
        if (botw::abi::call<bool>(0x03394870u, rawPtr(mActor), 0xd459613au)) {
            fieldAt<be<s32>>(boss, 0xedcu) = 9;
            fieldAt<u8>(boss, 0xf89u) = 0u;
        } else {
            const s32 mode =
                static_cast<u8>(*fieldAt<gptr<const be<u8>>>(this, 0x44u)) != 0u ? 1 : 5;
            fieldAt<be<s32>>(boss, 0xedcu) = mode;
            fieldAt<u8>(boss, 0xf89u) = static_cast<u32>(mode - 4) < 4u ? 1u : 0u;
        }
    }

    const s32 wear_atk_base = static_cast<s32>(*mWearFlameAttackPower_s);
    const s32 mult = attackStepMultiplier(boss);
    const s32 base_step = static_cast<s32>(*fieldAt<gptr<const be<s32>>>(this, 0x24u)) * mult;
    const s32 wear_atk = wear_atk_base + base_step;
    const s32 wear_min = static_cast<s32>(*mWearFlameMinDamage_s);
    void* parts_mgr = &enemy->mHead;

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101569f4u>("WearFlame"));
        botw::abi::call<void>(0x03126af4u, parts_mgr, key.ptr(), heap);
        botw::GuestLocal<LswordSpawnPack> pack;
        initSpawnPack(pack.ptr());
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569b4u>("AttackPower"), wear_atk);
        setSpawnParamFloat(pack.ptr(), rodataStr<0x10156a00u>("ScaleTime"), kWearScaleTime);
        botw::abi::call<void>(0x037b55a4u, pack.ptr(), kBaseScaleRange);
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569c0u>("AtMinDamage"), wear_min);
        spawnFlameActor_(parts_mgr, rodataStr<0x101569f4u>("WearFlame"),
                         rodataStr<0x10156a0cu>("SiteBossWearFlame"), pack.ptr(), heap);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10156a7cu>("DrawingFlame"));
        botw::abi::call<void>(0x03126af4u, parts_mgr, key.ptr(), heap);
        botw::GuestLocal<LswordSpawnPack> pack;
        initSpawnPack(pack.ptr());
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569b4u>("AttackPower"), wear_atk);
        setSpawnParamFloat(pack.ptr(), rodataStr<0x10156a00u>("ScaleTime"), kWearScaleTime);
        botw::abi::call<void>(0x037b55a4u, pack.ptr(), kBaseScaleRange);
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569c0u>("AtMinDamage"), wear_min);
        spawnFlameActor_(parts_mgr, rodataStr<0x10156a7cu>("DrawingFlame"),
                         rodataStr<0x101569ccu>("SiteBossDrawingFlameTornado"), pack.ptr(), heap);
    }

    const s32 big_atk = static_cast<s32>(*mBigFireBallAttackPower_s) + base_step;
    const s32 big_min = static_cast<s32>(*mBigFireBallMinDamage_s);
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10156a20u>("SiteBossBigFlameBall0"));
        botw::abi::call<void>(0x03126af4u, parts_mgr, key.ptr(), heap);
        botw::GuestLocal<LswordSpawnPack> pack;
        initSpawnPack(pack.ptr());
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569b4u>("AttackPower"), big_atk);
        setSpawnParamFloat(pack.ptr(), rodataStr<0x10156a00u>("ScaleTime"),
                           static_cast<f32>(*mBigFireBallScaleTime0_s));
        setSpawnParamFloat(pack.ptr(), rodataStr<0x1015699cu>("Range"), kBigBallRange);
        botw::abi::call<void>(0x037b55a4u, pack.ptr(), kBaseScaleRange);
        setSpawnParamFloat(pack.ptr(), rodataStr<0x10156a8cu>("AtkRadiusMax"),
                           static_cast<f32>(*mBigFireBallScaleMax_s));
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569c0u>("AtMinDamage"), big_min);
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569a4u>("Count"), 0);
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569e8u>("AddAtkPower"), base_step);
        setSpawnParamVec3(pack.ptr(), rodataStr<0x10156a38u>("PosOffset"),
                          rawPtr(mBigFireBallPosOffset_s));
        setSpawnParamVec3(pack.ptr(), rodataStr<0x10156a44u>("RotOffset"),
                          rawPtr(mBigFireBallRotOffset_s));
        setSpawnParamFloat(pack.ptr(), rodataStr<0x101569acu>("Speed"),
                           static_cast<f32>(*mBigFireBallMoveSpeed0_s));
        spawnFlameActor_(parts_mgr, rodataStr<0x10156a20u>("SiteBossBigFlameBall0"),
                         rodataStr<0x10156a9cu>("SiteBossBigFlameBall"), pack.ptr(), heap);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10156a50u>("SiteBossBigFlameBall1"));
        botw::abi::call<void>(0x03126af4u, parts_mgr, key.ptr(), heap);
        botw::GuestLocal<LswordSpawnPack> pack;
        initSpawnPack(pack.ptr());
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569b4u>("AttackPower"), big_atk);
        setSpawnParamFloat(pack.ptr(), rodataStr<0x10156a00u>("ScaleTime"),
                           static_cast<f32>(*mBigFireBallScaleTime1_s));
        setSpawnParamFloat(pack.ptr(), rodataStr<0x1015699cu>("Range"), kBigBallRange);
        botw::abi::call<void>(0x037b55a4u, pack.ptr(), kBaseScaleRange);
        setSpawnParamFloat(pack.ptr(), rodataStr<0x10156a8cu>("AtkRadiusMax"),
                           static_cast<f32>(*mBigFireBallScaleMax_s));
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569c0u>("AtMinDamage"), big_min);
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569a4u>("Count"), 1);
        setSpawnParamInt(pack.ptr(), rodataStr<0x101569e8u>("AddAtkPower"), base_step);
        setSpawnParamVec3(pack.ptr(), rodataStr<0x10156a38u>("PosOffset"),
                          rawPtr(mBigFireBallPosOffset_s));
        setSpawnParamVec3(pack.ptr(), rodataStr<0x10156a44u>("RotOffset"),
                          rawPtr(mBigFireBallRotOffset_s));
        setSpawnParamFloat(pack.ptr(), rodataStr<0x101569acu>("Speed"),
                           static_cast<f32>(*mBigFireBallMoveSpeed1_s));
        spawnFlameActor_(parts_mgr, rodataStr<0x10156a50u>("SiteBossBigFlameBall1"),
                         rodataStr<0x10156a9cu>("SiteBossBigFlameBall"), pack.ptr(), heap);
    }

    if (boss != nullptr)
        initFlameBallInfo_(boss, base_step);

    return true;
}

void SiteBossLswordRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mFireBallAttackPower_s, "FireBallAttackPower");
    getStaticParam(&mFireBallMinDamage_s, "FireBallMinDamage");
    getStaticParam(&mBigFireBallAttackPower_s, "BigFireBallAttackPower");
    getStaticParam(&mBigFireBallMinDamage_s, "BigFireBallMinDamage");
    getStaticParam(&mWearFlameAttackPower_s, "WearFlameAttackPower");
    getStaticParam(&mWearFlameMinDamage_s, "WearFlameMinDamage");
    getStaticParam(&mBigFireBallScaleTime0_s, "BigFireBallScaleTime0");
    getStaticParam(&mBigFireBallScaleMax_s, "BigFireBallScaleMax");
    getStaticParam(&mBigFireBallScaleTime1_s, "BigFireBallScaleTime1");
    getStaticParam(&mBigFireBallMoveSpeed0_s, "BigFireBallMoveSpeed0");
    getStaticParam(&mBigFireBallMoveSpeed1_s, "BigFireBallMoveSpeed1");
    getStaticParam(&mBigFireBallPosOffset_s, "BigFireBallPosOffset");
    getStaticParam(&mBigFireBallRotOffset_s, "BigFireBallRotOffset");
}

void SiteBossLswordRoot::leave_() {
    botw::abi::call<void>(0x028c63c0u, this);
    if (!botw::abi::call<bool>(0x030ea31cu, this))
        return;

    auto* enemy =
        reinterpret_cast<LswordEnemyView*>(dynamicCast<LswordEnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy == nullptr)
        return;

    auto* head = &enemy->mHead;
    for (auto* node = rawPtr(head->mNext); node != head; node = rawPtr(node->mNext)) {
        auto* link = &rawPtr(node->mEntry)->mLink;
        if (!botw::abi::call<bool>(0x0378db34u, link))
            continue;
        botw::GuestLocal<LswordActorRefLocal> ref;
        ref->mFlag8 = 0u;
        ref->mVal4 = 0u;
        ref->mFlag0 = 0u;
        if (static_cast<s32>(link->mIndex) != -1) {
            void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                  static_cast<s32>(link->mIndex), link->mFlag8);
            if (target != nullptr) {
                target = dynamicCast<LswordActorTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (mgr != nullptr)
                botw::abi::call<void>(0x030bb69cu, mgr);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }
        if (botw::abi::call<bool>(0x030e0790u, ref.ptr(), 0u))
            botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
}

bool SiteBossLswordRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db18u, 0x1048db1cu, 0x101568b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x101568a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156888u>>(type);
}

BOTW_EXPORT(0x028baf48, &SiteBossLswordRoot::destroy);
BOTW_EXPORT(0x028bb4bc, &SiteBossLswordRoot::init_);
BOTW_EXPORT(0x028bc1f8, &SiteBossLswordRoot::leave_);
BOTW_EXPORT(0x028bc3bc, &SiteBossLswordRoot::loadParams_);

BOTW_EXPORT(0x028bc924, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028bc974, &SiteBossLswordRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
