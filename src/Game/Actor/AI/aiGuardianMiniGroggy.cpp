// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniGroggy.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionMath.h"
#include <cmath>

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct ActorAsView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> asCtrl{};
};
BOTW_CHECK_OFFSET(ActorAsView, asCtrl, 0x394);

bool safeStringsEqual(SafeStringView* lhs, SafeStringView* rhs, u8 terminator) {
    virtualCall<void>(lhs, 0x04u, 2);
    virtualCall<void>(lhs, 0x04u, 2);
    const char* lhsStr = rawPtr(lhs->cstr);
    virtualCall<void>(rhs, 0x04u, 2);
    const char* rhsStr = rawPtr(rhs->cstr);
    if (lhsStr == rhsStr)
        return true;
    const char* pL = rawPtr(lhs->cstr);
    const char* pR = rhsStr;
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 cL = static_cast<u8>(pL[i]);
        const u8 cR = static_cast<u8>(pR[i]);
        if (cL != cR)
            return false;
        if (cL == terminator)
            return true;
    }
    return false;
}

} // namespace

bool GuardianMiniGroggy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4b8u, 0x1048c4b4u, 0x1010a028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a008u>>(type);
}

void GuardianMiniGroggy::leave_() {
    auto* actor = reinterpret_cast<ActorAsView*>(rawPtr(mActor));
    auto* activeAs = botw::abi::call<SafeStringView*>(0x0370e458u, rawPtr(actor->asCtrl), 0, 1);

    botw::GuestLocal<SafeStringView> currentName;
    currentName->vtable = 0x10263910u;
    currentName->cstr = activeAs->cstr;

    auto* defaultAs = reinterpret_cast<SafeStringView*>(&mDefaultASName_s);
    auto* restartAs = reinterpret_cast<SafeStringView*>(&mRestartASName_s);

    const u8 terminator = botw::global_at<u8, 0x10263a00u>();
    if (!safeStringsEqual(currentName.ptr(), defaultAs, terminator) &&
        !safeStringsEqual(currentName.ptr(), restartAs, terminator)) {
        auto* curActor = reinterpret_cast<ActorAsView*>(rawPtr(mActor));
        virtualCall<void>(defaultAs, 0x04u, 2);
        botw::GuestLocal<SafeStringView> targetName;
        targetName->vtable = 0x10263910u;
        targetName->cstr = defaultAs->cstr;
        botw::abi::call<void>(0x0370dcfcu, rawPtr(curActor->asCtrl), targetName.ptr(), 0, 0, 1, 1);
    }

    botw::abi::call<void>(0x0268bd30u, this, 0);
}

void GuardianMiniGroggy::loadParams_() {
    getStaticParam(&mChanceTime_s, "ChanceTime");
    getStaticParam(&mRestartASName_s, "RestartASName");
    getStaticParam(&mDefaultASName_s, "DefaultASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0268c990, &GuardianMiniGroggy::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268ba18, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
void GuardianMiniGroggy::calc_() {
    constexpr f32 kTimerEpsilon = 1.1920929e-07f;
    constexpr f32 kLookAheadDist = 5.0f;

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if ((aiIsChildFinished(child) || aiIsChildFailed(child)) &&
        aiIsCurrentChildRaw(this, rodataStr<0x1010a0ccu>("終了"))) {
        aiSetFinished(this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010a0d4u>("チャンス"))) {
        auto* actor = rawPtr(mActor);
        if (static_cast<f32>(mChanceTimer) > kTimerEpsilon) {
            botw::GuestLocal<sead::Vector3f> pos{};
            pos->x = fieldAt<be<f32>>(actor, 0x204u);
            pos->y = fieldAt<be<f32>>(actor, 0x214u);
            pos->z = fieldAt<be<f32>>(actor, 0x224u);
            f32 fx = fieldAt<be<f32>>(actor, 0x200u);
            f32 fy = fieldAt<be<f32>>(actor, 0x210u);
            f32 fz = fieldAt<be<f32>>(actor, 0x220u);
            const f32 len_sq = std::fma(fz, fz, std::fma(fx, fx, fy * fy));
            if (len_sq > 0.0f) {
                const f32 inv = action::detail::invSqrt(len_sq);
                fx *= inv;
                fy *= inv;
                fz *= inv;
            }
            pos->x = static_cast<f32>(pos->x) + fx * kLookAheadDist;
            pos->y = static_cast<f32>(pos->y) + fy * kLookAheadDist;
            pos->z = static_cast<f32>(pos->z) + fz * kLookAheadDist;
            botw::abi::call<void>(0x029505e4u, actor, pos.ptr());
            botw::abi::call<void>(0x037924b4u, &mChanceTimer);
            if (!(static_cast<f32>(mChanceTimer) > kTimerEpsilon)) {
                mRestartASName_s.callAssureTermination();
                botw::GuestLocal<sead::SafeString> as_name(mRestartASName_s.cstr());
                void* as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
                botw::abi::call<void>(0x0370dcfcu, as_ctrl, as_name.ptr(), 0u, 0u, 1u, 1u);
            }
        } else {
            void* as_ctrl = rawPtr(fieldAt<gptr<void>>(actor, 0x394u));
            if (botw::abi::call<u32>(0x0370e3bcu, as_ctrl, 0u, 1u) != 0u)
                botw::abi::call<void>(0x0268bb54u, this);
        }
    }
    botw::abi::call<void>(0x0268bd30u, this, 0u);
}

BOTW_EXPORT(0x0268be60, &GuardianMiniGroggy::calc_);
BOTW_EXPORT(0x0268c17c, &GuardianMiniGroggy::leave_);
BOTW_EXPORT(0x0268c334, &GuardianMiniGroggy::loadParams_);

} // namespace uking::ai
