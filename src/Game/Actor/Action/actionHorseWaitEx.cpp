// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseWaitEx.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

namespace {

struct HorseWaitCompView {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[4]{};
};
BOTW_CHECK_OFFSET(HorseWaitCompView, mSub08, 0x08);

} // namespace

void HorseWaitEx::leave_() {
    botw::abi::call<void>(0x032d44a4u, this);
    auto* comp = detail::vcallAt<HorseWaitCompView*>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (comp == nullptr)
        return;
    botw::abi::call<void>(0x0330008cu, comp->mSub08);
    auto* name = detail::globalPtr<sead::SafeString>(0x1054d678u);
    detail::vcallAt<void>(name, 0x04, 0x1c);
    botw::abi::call<void>(0x0229fa70u, comp, name->cstr(), 0u);
}

bool HorseWaitEx::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895c0u, 0x104895c4u, 0x1006fea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x1006fe90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fe80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fe70u>>(type);
}

bool HorseWaitEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d3658u, this, heap);
}

void HorseWaitEx::loadParams_() {
    botw::abi::call<void>(0x032d44e0u, this); // uking::action::HorseWaitAction::loadParams_
    getStaticParam(&mKeepFrame_s, "KeepFrame");
}

void HorseWaitEx::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x032d3660u, this);
    detail::writeField<f32>(this, 0x38, 0.0f);
    detail::writeField<u32>(this, 0x3c, static_cast<u32>(0u));
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
    detail::writeField<f32>(this, 0x40, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
    detail::writeField<f32>(this, 0x44, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
    detail::writeField<f32>(this, 0x48, fval_3);
}

void HorseWaitEx::calc_() {
    botw::abi::call<void>(0x032d39d8u, this);
    void* actor = detail::ptrOf(mActor);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x41c);
    if (!comp)
        return;

    void* as_list = detail::readPtr(actor, 0x394);
    const bool changeable = botw::abi::call<u32>(0x0330ca28u, as_list) == 0u;
    if (changeable)
        mFlags.set(Flag_Changeable);
    else
        mFlags.reset(Flag_Changeable);

    if (detail::readField<u32>(comp, 0x104) == 1u) {
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
        auto* wait_as = detail::globalPtr<const sead::SafeString>(0x1054d5e8u);
        if (!horse_detail::safeStringEqual(*cur_as, *wait_as)) {
            mTurnState = 0;
            return;
        }
        if (botw::abi::call<u32>(0x0330ca28u, as_list) != 0u) {
            mTurnState = 0;
            return;
        }

        botw::GuestLocal<sead::Vector3f> dir;
        const s32 state = botw::abi::call<s32>(0x0229f0d0u, this, dir.ptr());
        const bool keep_turn = (state == 2 && (static_cast<s32>(mTurnState) == 1 ||
                                               detail::vcallAt<f32>(comp, 0xfc, 0xfc) < 1.0f));
        if (state == 0 || keep_turn) {
            botw::abi::call<void>(0x0379241cu, &mTurnTimer, 1.0f);
            if (static_cast<f32>(mTurnTimer) > static_cast<f32>(*detail::ptrOf(mKeepFrame_s))) {
                mTurnState = 0;
                return;
            }
            if (static_cast<s32>(mTurnState) == 0)
                return;
            botw::abi::call<void>(0x03713120u, as_list, 66u, 3u, 0u);
            const u32 bit12 = (static_cast<s32>(mTurnState) == 2) ? 1u : 0u;
            botw::abi::call<void>(0x03713120u, as_list, 66u, 12u, bit12);
            botw::abi::call<void>(0x032e1774u, comp, &mTurnDir, 0u, 0u);
            return;
        }

        mTurnDir = *dir;
        mTurnTimer = 0.0f;
        mTurnState = state;
        botw::abi::call<void>(0x03713120u, as_list, 66u, 3u, 0u);
        botw::abi::call<void>(0x03713120u, as_list, 66u, 12u, (state == 2) ? 1u : 0u);
        botw::abi::call<void>(0x032e1774u, comp, dir.ptr(), 0u, 0u);
        return;
    }

    if (detail::readField<u8>(comp, 0x0f) != 0u || detail::readField<u8>(comp, 0x0d) != 0u) {
        mTurnState = 0;
        return;
    }

    const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
    auto* target_as = detail::globalPtr<const sead::SafeString>(0x1054d678u);
    if (!horse_detail::safeStringEqual(*cur_as, *target_as) &&
        botw::abi::call<u32>(0x0330ca28u, as_list) == 0u) {
        const u32 raw = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
        const u32 bits = (raw >> 9) | 0x3f800000u;
        f32 unit_f = 0.0f;
        std::memcpy(&unit_f, &bits, sizeof(unit_f));
        const f32 r = unit_f - 1.0f;

        void* world_param = detail::readGlobalPtr(0x1047c258u);
        const u32 idx = botw::abi::call<u32>(0x020077c4u);
        const u32 mode = detail::readGlobal<u32>(0x1054aba0u + idx * 4u);
        const u32 offset = (mode < 3u) ? (0xc0u + mode * 4u) : 0xc0u;
        const f32 scale = *detail::readPtr<be<f32>>(world_param, static_cast<s32>(offset));
        const f32 dt = detail::vcallAt<f32>(comp, 0xfc, 0xd4);
        if (r < dt * scale) {
            botw::abi::call<void>(0x032fe034u, detail::fieldPtr(comp, 0x08), target_as, 0u);
            mTurnState = 0;
            return;
        }
    }
    mTurnState = 0;
}

BOTW_EXPORT(0x0229f074, &HorseWaitEx::enter_);
BOTW_EXPORT(0x0229f41c, &HorseWaitEx::calc_);
BOTW_EXPORT(0x0229f8bc, &HorseWaitEx::leave_);
BOTW_EXPORT(0x0229fafc, &HorseWaitEx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0229f01c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d3604u>);
BOTW_EXPORT(0x0229f070, &HorseWaitEx::init_);
BOTW_EXPORT(0x0229f948, &HorseWaitEx::loadParams_);

} // namespace uking::action
