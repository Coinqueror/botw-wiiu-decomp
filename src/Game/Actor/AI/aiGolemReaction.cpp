// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiGolemReaction.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

void checkAndUpdateGolemArmBreak(GolemReaction* self, u8 flag_l, u8 flag_r) {
    if (flag_r != 0u) {
        botw::GuestLocal<sead::SafeString> key_r(sead::SafeString::fromGuestAddr(0x10102ec0u));
        botw::abi::call<void>(
            0x0265ea68u, self, reinterpret_cast<u8*>(self) + 0x44u,
            reinterpret_cast<u8*>(self) + 0x4cu, key_r.ptr(), reinterpret_cast<u8*>(self) + 0x34u,
            reinterpret_cast<u8*>(self) + 0x54u, reinterpret_cast<u8*>(self) + 0x5cu,
            reinterpret_cast<u8*>(self) + 0x3cu);
    }
    if (flag_l != 0u) {
        botw::GuestLocal<sead::SafeString> key_l(sead::SafeString::fromGuestAddr(0x10102ec1u));
        botw::abi::call<void>(
            0x0265ea68u, self, reinterpret_cast<u8*>(self) + 0x6cu,
            reinterpret_cast<u8*>(self) + 0x74u, key_l.ptr(), reinterpret_cast<u8*>(self) + 0x2cu,
            reinterpret_cast<u8*>(self) + 0x7cu, reinterpret_cast<u8*>(self) + 0x84u,
            reinterpret_cast<u8*>(self) + 0x64u);
    }
}

void checkGolemDead(GolemReaction* self) {
    void* state = virtualCall<void*>(rawPtr(self->mActor), 0xe8u, 86u);
    if (state != nullptr && fieldAt<be<s32>>(state, 0x0u) <= 0 &&
        !aiIsCurrentChildRaw(self, rodataStr<0x10102ffcu>("死亡"))) {
        botw::abi::call<void>(0x0265e848u, self);
    }
}

bool isArmHit(GolemReaction* self) { return botw::abi::call<u32>(0x0265e880u, self) != 0u; }

void breakHitArms(GolemReaction* self) {
    if (!isArmHit(self))
        return;
    botw::GuestLocal<u8> flag_l(0u);
    botw::GuestLocal<u8> flag_r(0u);
    botw::abi::call<void>(0x0265e8e8u, self, flag_l.ptr(), flag_r.ptr());
    checkAndUpdateGolemArmBreak(self, *flag_l, *flag_r);
}

void reactToArmHit(GolemReaction* self, bool blow_away) {
    if (botw::abi::call<u32>(0x0265ede0u, self) == 0u)
        return;
    botw::GuestLocal<u8> flag_l(0u);
    botw::GuestLocal<u8> flag_r(0u);
    botw::abi::call<void>(0x0265e8e8u, self, flag_l.ptr(), flag_r.ptr());
    if (*flag_l != 0u)
        botw::abi::call<void>(0x0265ee88u, self);
    else if (*flag_r != 0u)
        botw::abi::call<void>(0x0265ef3cu, self);
    else if (blow_away)
        botw::abi::call<void>(0x0265f1ccu, self);
}

void reactToDamage(GolemReaction* self) {
    const bool is_shake = aiIsCurrentChildRaw(self, rodataStr<0x10103014u>("振り落し"));
    const bool is_blow_hit = botw::abi::call<u32>(0x0265f154u, self) != 0u;
    if (is_shake) {
        const bool is_arm_hit = isArmHit(self);
        const bool is_big_hit = botw::abi::call<u32>(0x0265f254u, self) != 0u;
        const bool is_small_hit = botw::abi::call<u32>(0x0265f0acu, self) != 0u;
        if (is_arm_hit)
            reactToArmHit(self, true);
        else if (is_blow_hit || (!is_small_hit && is_big_hit))
            botw::abi::call<void>(0x0265f1ccu, self);
        return;
    }

    const bool is_big_hit = botw::abi::call<u32>(0x0265f254u, self) != 0u;
    const bool is_arm_hit = isArmHit(self);
    const bool is_small_hit = botw::abi::call<u32>(0x0265f0acu, self) != 0u;
    if (is_arm_hit) {
        reactToArmHit(self, is_big_hit);
    } else if (is_small_hit && aiIsCurrentChildRaw(self, rodataStr<0x10103004u>("小ダメージ"))) {
        const f32 elapsed = static_cast<f32>(*rawPtr(fieldAt<gptr<const be<s32>>>(self, 0x20u)));
        if (elapsed > static_cast<f32>(*rawPtr(fieldAt<gptr<const be<f32>>>(self, 0x8cu))))
            botw::abi::call<void>(0x0265f144u, self);
        else
            botw::abi::call<void>(0x0265f62cu, self);
    } else if (is_blow_hit ||
               (is_big_hit && !aiIsCurrentChildRaw(self, rodataStr<0x10103024u>("ふっとび")))) {
        botw::abi::call<void>(0x0265f1ccu, self);
    }
}

} // namespace

GolemReaction* GolemReaction::construct(GolemReaction* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GolemReaction*>(kOperatorNew, 0xb4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10103178u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    fieldAt<be<u32>>(self, 0x28u) = 0u;
    for (u32 off = 0x2cu; off <= 0x84u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<u8>(self, 0x94u) = 1u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;

    const u32 val_2f7c = static_cast<u32>(botw::global_at<be<u32>, 0x10102f7cu>());
    fieldAt<be<u32>>(self, 0x98u) = actor_raw;
    fieldAt<be<u32>>(self, 0x9cu) = val_2f7c;
    fieldAt<be<u32>>(self, 0xa0u) = val_2f7c;
    fieldAt<be<u32>>(self, 0xa4u) = val_2f7c;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa8u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool GolemReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c290u, 0x1048c294u, 0x10102ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102ec4u>>(type);
}

bool GolemReaction::init_(sead::Heap* heap) { return true; }

void GolemReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<u8>(this, 0x94u) = 1u;
    fieldAt<be<f32>>(this, 0x9cu) = 0.0f;
    fieldAt<be<f32>>(this, 0xa0u) = 0.0f;
    fieldAt<be<f32>>(this, 0xa4u) = -1.0f;
    auto& flags = fieldAt<be<u32>>(rawPtr(mActor), 0x364u);
    flags = static_cast<u32>(flags) | 0x80000000u;

    f32 climbed_time = static_cast<f32>(*rawPtr(mGolemClimbedTime_a));
    if (climbed_time > 0.0f) {
        const s32 rest_limit = static_cast<s32>(*rawPtr(mClimbLimitTime_s)) -
                               static_cast<s32>(*rawPtr(mClampRestClimbTime_s));
        const f32 rest_f = static_cast<f32>(rest_limit);
        if (climbed_time < rest_f)
            climbed_time = rest_f;
        *rawPtr(mGolemClimbedTime_a) = climbed_time;
    }

    void* state = virtualCall<void*>(rawPtr(mActor), 0xe8u, 86u);
    if (state != nullptr && fieldAt<be<s32>>(state, 0x0u) <= 0) {
        botw::abi::call<void>(0x0265e848u, this);
        return;
    }

    if (botw::abi::call<u32>(0x0265e868u, this) != 0u) {
        if (botw::abi::call<u32>(0x0265e880u, this) != 0u) {
            botw::GuestLocal<u8> flag_l(0u);
            botw::GuestLocal<u8> flag_r(0u);
            botw::abi::call<void>(0x0265e8e8u, this, flag_l.ptr(), flag_r.ptr());
            checkAndUpdateGolemArmBreak(this, *flag_l, *flag_r);
        }
        botw::abi::call<void>(0x0265ed34u, this);
        return;
    }

    void* dmg_raw = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    using DmgType = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x10102f24u>;
    void* dmg = dynamicCast<DmgType>(dmg_raw, 0x1cu);
    if (dmg != nullptr) {
        if (botw::abi::call<u32>(0x0265eff0u, this) != 0u)
            return;
        if (botw::abi::call<u32>(0x0265f0acu, this) != 0u ||
            (botw::abi::call<u32>(0x0265f154u, this) == 0u &&
             botw::abi::call<u32>(0x0265f254u, this) == 0u)) {
            botw::abi::call<void>(0x0265f144u, this);
            return;
        }
    }
    botw::abi::call<void>(0x0265f1ccu, this);
}

void GolemReaction::calc_() {
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x9cu)) > animal::kTimerEpsilon)
        botw::abi::call<void>(0x03125264u, reinterpret_cast<u8*>(this) + 0x98u);

    auto* child = vcallGetCurrentChild();
    const bool child_ended = aiIsChildFinished(child) || aiIsChildFailed(child);
    if (!child_ended) {
        if (fieldAt<u8>(this, 0x94u) != 0u) {
            fieldAt<u8>(this, 0x94u) = 0u;
            checkGolemDead(this);
            return;
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x10102ffcu>("死亡"))) {
        botw::abi::call<void>(0x0294ba9cu, rawPtr(mActor), 0u);
        return;
    } else {
        const f32 elapsed = static_cast<f32>(*rawPtr(fieldAt<gptr<const be<s32>>>(this, 0x20u)));
        if (elapsed > static_cast<f32>(*rawPtr(mGolemClimbedTime_a))) {
            botw::abi::call<void>(0x030e9a40u, this, 0u);
            aiSetFinished(this);
            return;
        }
        botw::abi::call<void>(0x0265f62cu, this);
        if (fieldAt<u8>(this, 0x94u) != 0u) {
            fieldAt<u8>(this, 0x94u) = 0u;
            checkGolemDead(this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x0265f63cu, this) != 0u &&
        !aiIsCurrentChildRaw(this, rodataStr<0x10102ffcu>("死亡"))) {
        if (botw::abi::call<u32>(0x0265e868u, this) != 0u)
            breakHitArms(this);
        else
            reactToDamage(this);
    }
    checkGolemDead(this);
}

void GolemReaction::loadParams_() {
    getStaticParam(&mClimbLimitTime_s, "ClimbLimitTime");
    getStaticParam(&mClampRestClimbTime_s, "ClampRestClimbTime");
    getStaticParam(&mIgnoreBombTime_s, "IgnoreBombTime");
    getStaticParam(&mRightArmTgtBodyName_s, "RightArmTgtBodyName");
    getStaticParam(&mLeftArmTgtBodyName_s, "LeftArmTgtBodyName");
    getStaticParam(&mBreakArmLXLinkKey_s, "BreakArmLXLinkKey");
    getStaticParam(&mBodyArmLName1_s, "BodyArmLName1");
    getStaticParam(&mBodyArmLName2_s, "BodyArmLName2");
    getStaticParam(&mChmArmLName_s, "ChmArmLName");
    getStaticParam(&mArmLMaterialName_s, "ArmLMaterialName");
    getStaticParam(&mBreakArmRXLinkKey_s, "BreakArmRXLinkKey");
    getStaticParam(&mBodyArmRName1_s, "BodyArmRName1");
    getStaticParam(&mBodyArmRName2_s, "BodyArmRName2");
    getStaticParam(&mChmArmRName_s, "ChmArmRName");
    getStaticParam(&mArmRMaterialName_s, "ArmRMaterialName");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

BOTW_EXPORT(0x0265e570, &GolemReaction::construct);
BOTW_EXPORT(0x026601b8, &GolemReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265e840, &GolemReaction::init_);
BOTW_EXPORT(0x0265f368, &GolemReaction::enter_);
BOTW_EXPORT(0x0265f6a4, &GolemReaction::calc_);
BOTW_EXPORT(0x0265fc90, &GolemReaction::loadParams_);

} // namespace uking::ai
