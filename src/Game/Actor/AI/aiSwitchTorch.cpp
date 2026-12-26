// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwitchTorch.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct SwitchTorchChemSubView {
    BOTW_PAD(0x00, 0x19c);
    be<u32> mFlags19C{};
};
BOTW_CHECK_OFFSET(SwitchTorchChemSubView, mFlags19C, 0x19c);

struct SwitchTorchChemView {
    BOTW_PAD(0x00, 0x14);
    gptr<const SwitchTorchChemSubView> mSub14{};
};
BOTW_CHECK_OFFSET(SwitchTorchChemView, mSub14, 0x14);

} // namespace

bool SwitchTorch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddccu, 0x1048ddd0u, 0x10163d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163d68u>>(type);
}

bool SwitchTorch::init_(sead::Heap* heap) { return true; }

void SwitchTorch::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* chem = virtualCall<SwitchTorchChemView*>(rawPtr(mActor), 0xe8u, 96u);
    if (static_cast<s32>(*mSwitchTorchSpType_m) == 1) {
        if (chem) {
            botw::abi::call<void>(0x031968e4u, chem);
            botw::abi::call<void>(0x02916424u, this);
        }
        return;
    }
    if (!botw::abi::call<bool>(0x0339a0d8u, rawPtr(mActor)) &&
        !botw::abi::call<bool>(0x0379a9acu, rawPtr(mActor))) {
        botw::abi::call<void>(0x02916424u, this);
        return;
    }
    if (chem) {
        const u32 bit = (static_cast<u32>(chem->mSub14->mFlags19C) >> 21u) & 1u;
        botw::abi::call<void>(0x031979fcu, chem, bit, 2u, 0u, 1u, 0u);
    }
    botw::abi::call<void>(0x02916434u, this);
}

void SwitchTorch::calc_() {
    auto* child = static_cast<ksys::act::ai::ActionBase*>(props::getCurrentChild(this));
    void* actor = rawPtr(mActor);
    u8* chem = virtualCall<u8*>(actor, 0xe8u, 96u);
    bool lit = false;

    if (chem != nullptr) {
        const auto* sub = rawPtr(fieldAt<gptr<const u8>>(chem, 0x14u));
        const u32 sub_flags = static_cast<u32>(fieldAt<be<u32>>(sub, 0x19cu));
        const u32 bit_lit = (sub_flags >> 21u) & 1u;
        const u8 state = fieldAt<u8>(chem, 0x88u);
        if (bit_lit != 0u) {
            lit = state == 2u &&
                  ((static_cast<u32>(fieldAt<be<u32>>(chem, 0x08u)) >> 20u) & 1u) != 0u;
        } else {
            lit = state == 2u;
        }

        const s32 sp_type = static_cast<s32>(*rawPtr(mSwitchTorchSpType_m));
        if (sp_type == 2) {
            if (!lit) {
                botw::abi::call<void>(0x031979fcu, chem, bit_lit, 2u, 0u, 1u, 0u);
                if (static_cast<s32>(*rawPtr(mSwitchTorchSpType_m)) == 3) {
                    const bool flag22 =
                        ((static_cast<u32>(fieldAt<be<u32>>(chem, 0x08u)) >> 22u) & 1u) != 0u;
                    if (!flag22) {
                        if (botw::abi::call<u32>(0x0339a270u, actor) != 0u)
                            botw::abi::call<void>(0x0339a25cu, actor);
                    } else if (botw::abi::call<u32>(0x0339a270u, actor) == 0u) {
                        botw::abi::call<void>(0x0339a250u, actor);
                    }
                }
            }
        } else if (sp_type == 3) {
            const bool flag22 =
                ((static_cast<u32>(fieldAt<be<u32>>(chem, 0x08u)) >> 22u) & 1u) != 0u;
            if (!flag22) {
                if (botw::abi::call<u32>(0x0339a270u, actor) != 0u)
                    botw::abi::call<void>(0x0339a25cu, actor);
            } else {
                if (botw::abi::call<u32>(0x0339a270u, actor) == 0u)
                    botw::abi::call<void>(0x0339a250u, actor);
            }
        }
    }

    if (props::isCurrentChildRodata<0x10163dd8u>(this, "オフ待機")) {
        if (aiIsChildChangeable(child) && lit) {
            botw::abi::call<void>(0x02916434u, this);
            return;
        }
    }
    if (props::isCurrentChildRodata<0x10163de8u>(this, "オン待機")) {
        if (aiIsChildChangeable(child) && !lit) {
            botw::abi::call<void>(0x02916424u, this);
            return;
        }
    }
    if (props::isCurrentChildRodata<0x10163dc8u>(this, "オフ")) {
        if (aiIsChildFinished(child)) {
            botw::abi::call<void>(0x0291653cu, this);
            return;
        }
    }
    if (props::isCurrentChildRodata<0x10163dd0u>(this, "オン")) {
        if (aiIsChildFinished(child)) {
            botw::abi::call<void>(0x0291654cu, this);
            return;
        }
    }
}

void SwitchTorch::leave_() {}

void SwitchTorch::loadParams_() { getMapUnitParam(&mSwitchTorchSpType_m, "SwitchTorchSpType"); }

BOTW_EXPORT(0x02916990, &SwitchTorch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029163c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291641c, &SwitchTorch::init_);
BOTW_EXPORT(0x02916444, &SwitchTorch::enter_);
BOTW_EXPORT(0x0291655c, &SwitchTorch::calc_);
BOTW_EXPORT(0x02916878, &SwitchTorch::leave_);
BOTW_EXPORT(0x0291687c, &SwitchTorch::loadParams_);

BOTW_EXPORT(0x0291635c, (&constructAiZero<SwitchTorch, kAiCtor, 0x10163e14u>));

} // namespace uking::ai
