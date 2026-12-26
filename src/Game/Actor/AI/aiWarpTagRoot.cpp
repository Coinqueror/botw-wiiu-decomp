#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"
#include "Game/Actor/AI/aiWarpTagRoot.h"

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

void WarpTagRoot::calc_() {
    void* actor = rawPtr(mActor);
    virtualCall<void>(actor, 0xe8u, 106u);

    bool trigger_fog = false;
    bool allow_update = true;
    constexpr f32 kRate = 0.010999999940395355f;

    if (mWarpTriggered != 0u) {
        void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
        botw::GuestLocal<sead::Vector3f> cur_pos;
        cur_pos->x = fieldAt<be<f32>>(mgr, 0x518u);
        cur_pos->y = fieldAt<be<f32>>(mgr, 0x51cu);
        cur_pos->z = fieldAt<be<f32>>(mgr, 0x520u);
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, &mSavedPos, cur_pos.ptr());
        if (dist < 10.0f) {
            botw::GuestLocal<be<f32>> one;
            *one.ptr() = 1.0f;
            botw::abi::call<void>(0x037945e8u, &mFogLevel, one.ptr(), kRate);
            botw::abi::call<void>(0x0339a080u, actor);
            mCountdown = 60.0f;
            getWarpData()[kWarpStateOffset + 0x8eu] = 1u;
            botw::abi::call<void>(0x03793fccu, &mFogLevel);
        } else {
            botw::abi::call<void>(0x0339a0c4u, actor);
            allow_update = false;
            botw::abi::call<void>(0x03793fccu, &mFogLevel);
        }
    } else {
        botw::abi::call<void>(0x0339a0c4u, actor);
        if (botw::abi::call<u32>(0x0339a0d0u, actor) != 0u) {
            const f32 threshold =
                static_cast<f32>(fieldAt<be<f32>>(getWarpData(), kWarpStateOffset));
            if (static_cast<f32>(mFogLevel) < threshold) {
                trigger_fog = true;
                botw::abi::call<void>(0x03793fccu, &mFogLevel);
            } else {
                botw::GuestLocal<be<f32>> one;
                *one.ptr() = 1.0f;
                botw::abi::call<void>(0x037945e8u, &mFogLevel, one.ptr(), kRate);
                if (static_cast<f32>(mFogLevel) >= 1.0f) {
                    if (getWarpData()[kWarpStateOffset + 0x8eu] == 0u) {
                        mWarpTriggered = 1u;
                        void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
                        mSavedPos.x = static_cast<f32>(fieldAt<be<f32>>(mgr, 0x518u));
                        mSavedPos.y = static_cast<f32>(fieldAt<be<f32>>(mgr, 0x51cu));
                        mSavedPos.z = static_cast<f32>(fieldAt<be<f32>>(mgr, 0x520u));
                    }
                }
                if (getWarpData()[kWarpStateOffset + 0x8eu] == 0u)
                    getWarpData()[kWarpStateOffset + 0x8fu] = 1u;
                botw::abi::call<void>(0x03793fccu, &mFogLevel);
            }
        } else {
            botw::GuestLocal<be<f32>> zero;
            *zero.ptr() = 0.0f;
            botw::abi::call<void>(0x037945e8u, &mFogLevel, zero.ptr(), 0.019999999552965164f);
            botw::abi::call<void>(0x03793fccu, &mFogLevel);
        }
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
                                          rodataStr<0x10170008u>("MayoiReturnFog"), 2u,
                                          mEffectHandle);
                    if (botw::abi::call<void*>(0x03519b38u) != nullptr) {
                        void* ctrl = botw::abi::call<void*>(0x03519b38u);
                        botw::abi::call<void>(0x03539620u, ctrl, 1u);
                    }
                }
                ++mFogState;
            }
        } else if (mFogState == 1u) {
            if (botw::abi::call<u32>(0x0339a0d0u, actor) == 0u) {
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
                    if (static_cast<f32>(mCountdown) != 0.0f) {
                        getWarpData()[kWarpStateOffset + 0x8eu] = 0u;
                        mCountdown = 0.0f;
                    }
                }
            }
        }
    }

    const f32 countdown = static_cast<f32>(mCountdown);
    if ((mFogState == 0u || !allow_update) && countdown == 0.0f)
        return;

    const f32 level = (countdown != 0.0f || static_cast<f32>(mFogLevel) > 1.0f)
                          ? 1.0f
                          : static_cast<f32>(mFogLevel);
    botw::abi::call<void>(0x0364c380u, getWarpData(), level);
    if (static_cast<f32>(mCountdown) != 0.0f)
        mCountdown = static_cast<f32>(mCountdown) - 1.0f;
}

void WarpTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct WorldPosView {
        BOTW_PAD(0x00, 0x518);
        be<f32> mX{};
        be<f32> mY{};
        be<f32> mZ{};
    };
    BOTW_CHECK_OFFSET(WorldPosView, mX, 0x518);

    mWarpTriggered = 0u;
    mField24 = 0.0f;
    mFogState = 0u;
    mFogLevel = 0.0f;
    auto* world = rawPtr(botw::global_at<gptr<const WorldPosView>, 0x1047be88u>());
    mSavedPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(world->mY)));
    mSavedPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(world->mZ)));
    mSavedPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(world->mX)));
    virtualCall<void>(rawPtr(mActor), 0xe8u, 106u);
}

bool WarpTagRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1f4u, 0x1048e1f8u, 0x1016ffdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ffccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ffbcu>>(type);
}

BOTW_EXPORT(0x0296a85c, &WarpTagRoot::enter_);
BOTW_EXPORT(0x0296a8e4, &WarpTagRoot::calc_);
BOTW_EXPORT(0x0296b06c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296b0a8, &aiPostLeave);
BOTW_EXPORT(0x0296b0b4, &WarpTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0296b170, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
