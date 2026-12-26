#include "Game/Actor/AI/aiWarpSafeTagRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

constexpr u32 kWarpStateOffset = 0x3ce8cu;

u8* getWarpData() {
    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
    const u32 count = static_cast<u32>(fieldAt<be<u32>>(mgr, 0x45cu));
    if (count > 6u) {
        auto* entries = rawPtr(fieldAt<gptr<gptr<u8>>>(mgr, 0x464u));
        return rawPtr(entries[6]);
    }
    return nullptr;
}

} // namespace

void WarpSafeTagRoot::calc_() {
    void* actor = rawPtr(mActor);
    virtualCall<void>(actor, 0xe8u, 106u);

    bool trigger_fog = false;
    void* player =
        botw::abi::call<void*>(0x02d497c4u, rawPtr(botw::global_at<gptr<void>, 0x10463f38u>()));
    if (player != nullptr && virtualCall<u32>(player, 0xe8u, 187u) != 0u &&
        botw::abi::call<u32>(0x02d379e4u, player, -1.0f) == 2u) {
        trigger_fog = true;
        botw::abi::call<void>(0x03793fccu, &mFogLevel);
    } else if (mWarpTriggered != 0u) {
        botw::GuestLocal<be<f32>> one;
        *one.ptr() = 1.0f;
        botw::abi::call<void>(0x037945e8u, &mFogLevel, one.ptr(), 0.010999999940395355f);
        botw::abi::call<void>(0x0339a080u, actor);
        u8* data = getWarpData();
        data[kWarpStateOffset + 0x8eu] = 1u;
        botw::abi::call<void>(0x03793fccu, &mFogLevel);
    } else {
        botw::abi::call<void>(0x0339a0c4u, actor);
        if (botw::abi::call<u32>(0x0339a0d0u, actor) != 0u &&
            (getWarpData()[kWarpStateOffset + 0x90u] == 0u || mClaimedWarp != 0u)) {
            mClaimedWarp = 1u;
            getWarpData()[kWarpStateOffset + 0x90u] = 1u;
            u8* threshold_data = getWarpData();
            const f32 threshold =
                static_cast<f32>(fieldAt<be<f32>>(threshold_data, kWarpStateOffset));
            botw::GuestLocal<be<f32>> target;
            *target.ptr() = threshold;
            if (static_cast<f32>(mFogLevel) < threshold)
                botw::abi::call<void>(0x037945e8u, &mFogLevel, target.ptr(), 1.0f);
            botw::GuestLocal<be<f32>> one;
            *one.ptr() = 1.0f;
            botw::abi::call<void>(0x037945e8u, &mFogLevel, one.ptr(), 0.010999999940395355f);
            if (static_cast<f32>(mFogLevel) >= 1.0f) {
                u8* check_data = getWarpData();
                if (check_data[kWarpStateOffset + 0x8eu] == 0u &&
                    check_data[kWarpStateOffset + 0x8fu] == 0u) {
                    mWarpTriggered = 1u;
                }
            }
        } else {
            if (!(static_cast<f32>(mFogLevel) > 0.0f) && mClaimedWarp != 0u) {
                getWarpData()[kWarpStateOffset + 0x90u] = 0u;
                mClaimedWarp = 0u;
            }
            botw::GuestLocal<be<f32>> zero;
            *zero.ptr() = 0.0f;
            botw::abi::call<void>(0x037945e8u, &mFogLevel, zero.ptr(), 0.019999999552965164f);
        }
        botw::abi::call<void>(0x03793fccu, &mFogLevel);
    }

    const u8 skip_flag = fieldAt<u8>(rawPtr(botw::global_at<gptr<void>, 0x1047b3fcu>()), 0x314u);
    if (skip_flag == 0u) {
        void* fog_actor =
            rawPtr(fieldAt<gptr<void>>(rawPtr(botw::global_at<gptr<void>, 0x1046cd00u>()), 0x90u));
        if (mFogState == 0u) {
            if (botw::abi::call<u32>(0x0339a0d0u, actor) != 0u && !trigger_fog) {
                if (fog_actor != nullptr) {
                    void* link = virtualCall<void*>(fog_actor, 0x0u, 82u);
                    botw::abi::call<void>(0x0383e968u, link,
                                          rodataStr<0x1016fe90u>("MayoiReturnFog"), 2u,
                                          mEffectHandle);
                    if (botw::abi::call<void*>(0x03519b38u) != nullptr) {
                        void* ctrl = botw::abi::call<void*>(0x03519b38u);
                        botw::abi::call<void>(0x03539620u, ctrl, 1u);
                    }
                }
                ++mFogState;
            }
        } else if (mFogState == 1u) {
            if (botw::abi::call<u32>(0x0339a0d0u, actor) == 0u || trigger_fog) {
                mFogLevel = 0.0f;
                mField24 = 0.0f;
                mFogState = 0u;
                if (mWarpTriggered == 0u) {
                    botw::abi::call<void>(0x0383f67cu, mEffectHandle);
                    if (botw::abi::call<void*>(0x03519b38u) != nullptr) {
                        void* ctrl = botw::abi::call<void*>(0x03519b38u);
                        botw::abi::call<void>(0x03539620u, ctrl, 0u);
                    }
                } else {
                    void* link = virtualCall<void*>(fog_actor, 0x0u, 82u);
                    botw::abi::call<void>(0x0383eb7cu, link, 2u);
                    mWarpTriggered = 0u;
                }
            }
        }
    }

    if (mFogState != 0u) {
        u8* data = getWarpData();
        if (data[kWarpStateOffset + 0x8fu] == 0u && mClaimedWarp != 0u) {
            const f32 level =
                (static_cast<f32>(mFogLevel) > 1.0f) ? 1.0f : static_cast<f32>(mFogLevel);
            botw::abi::call<void>(0x0364c380u, data, level);
        }
    }
}

void WarpSafeTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFogState = 0;
    mFogLevel = 0.0f;
    mWarpTriggered = 0;
    mField24 = 0.0f;
    mClaimedWarp = 0;
    virtualCall<void>(rawPtr(mActor), 0x0e8u, 106u);
}

bool WarpSafeTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1e0u, 0x1048e1e4u, 0x1016fe6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016fe5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016fe4cu>>(type);
}

BOTW_EXPORT(0x02969e54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02969eb8, &WarpSafeTagRoot::enter_);
BOTW_EXPORT(0x02969ef0, &WarpSafeTagRoot::calc_);
BOTW_EXPORT(0x0296a664, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296a6a0, &aiPostLeave);
BOTW_EXPORT(0x0296a6ac, &WarpSafeTagRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
