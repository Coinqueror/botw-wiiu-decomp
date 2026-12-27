// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormJumpTackle.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

SandwormJumpTackle* SandwormJumpTackle::construct(SandwormJumpTackle* self, const InitArg* arg) {
    if (self == nullptr) {
        self = static_cast<SandwormJumpTackle*>(detail::allocObject(0xd0u));
        if (self == nullptr)
            return nullptr;
    }
    botw::abi::call<void>(0x022beffcu, self, arg);
    detail::setVtable(self, 0x0cu, 0x10097bbcu);
    self->mPosReduceRate_s = nullptr;
    self->mGravityScale_s = nullptr;
    detail::writeGuestPtr(&self->mAtkColName_s, 0x00, horse_detail::kNullCharAddr);
    detail::writeGuestPtr(&self->mAtkColName_s, 0x04, horse_detail::kSafeStringVtblAddr);
    self->mTargetActor_d = nullptr;

    self->mMoveActor = detail::ptrOf(self->mActor);
    detail::writeField<u32>(self->mMoveBuffer, 0x00, 0u);
    detail::writeField<u32>(self->mMoveBuffer, 0x04, 0u);
    detail::writeField<u32>(self->mMoveBuffer, 0x08, 0u);
    botw::abi::call<void>(0x0308ea24u, self->mMoveBuffer, 2,
                          detail::fieldPtr(self->mMoveBuffer, 0x0c));

    self->mSavedPos.x = 0.0f;
    self->mSavedPos.y = 0.0f;
    self->mSavedPos.z = 0.0f;
    self->mPhase = 0u;
    self->mDidHitGround = 0u;
    self->mFlag94 = 0u;
    botw::abi::call<void>(0x039886b4u, &self->mBoneModelIdx);
    for (u32 i = 0; i < 4u; ++i) {
        self->mTailData[i] = 0u;
    }
    return self;
}

void SandwormJumpTackle::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* as_ctrl = detail::readPtr(actor, 0x394);
    const u32 phase = static_cast<u32>(mPhase);

    if (phase == 0u) {
        if (detail::readField<f32>(actor, 0x260) > 0.0f) {
            mPhase = 1u;
        }
        botw::abi::call<void>(0x02394c98u, this);
    } else if (phase == 1u) {
        botw::abi::call<void>(0x02394c98u, this);
        if (detail::readField<f32>(actor, 0x260) < 0.0f) {
            if (void* ctrl = botw::abi::call<void*>(0x037966a8u, actor)) {
                botw::GuestLocal<sead::Vector3f> scaled;
                scaled->x = detail::readField<f32>(ctrl, 0x40) * 0.800000012f;
                scaled->y = detail::readField<f32>(ctrl, 0x44) * 0.800000012f;
                scaled->z = detail::readField<f32>(ctrl, 0x48) * 0.800000012f;
                botw::abi::call<void>(0x0344a2fcu, ctrl, scaled.ptr());
            }
            botw::abi::call<void>(0x02b541acu, actor, 0u, 8u);
            mPhase = 2u;
        }
    } else if (phase == 2u) {
        if (static_cast<u8>(mDidHitGround) == 0u) {
            const s16 model_idx = static_cast<s16>(mBoneModelIdx);
            const s16 bone_idx = static_cast<s16>(mBoneIdx);
            if (model_idx != -1 && bone_idx != -1) {
                void* model_list = detail::readPtr(actor, 0x330);
                if (model_list != nullptr) {
                    const u32 count = detail::readField<u32>(model_list, 0x1c);
                    void* unit = nullptr;
                    if (static_cast<u32>(model_idx) < count) {
                        void* arr = detail::readPtr(model_list, 0x24);
                        unit = detail::readPtr(arr, static_cast<s32>(model_idx) * 4);
                    }
                    void* model = detail::readPtr(unit, 0x00);
                    botw::GuestLocal<detail::LocalStorage<48>> mtx;
                    detail::vcallAt<void>(model, 0x74, 0x74, mtx.ptr());
                    const f32 bone_y = detail::readField<f32>(mtx.ptr(), 0x1c);

                    botw::GuestLocal<sead::Vector3f> actor_pos;
                    actor_pos->x = detail::readField<f32>(actor, 0x204);
                    actor_pos->y = detail::readField<f32>(actor, 0x214);
                    actor_pos->z = detail::readField<f32>(actor, 0x224);

                    botw::GuestLocal<sead::Vector3f> ground_pos;
                    if (botw::abi::call<u32>(0x02b636b4u, ground_pos.ptr(), actor_pos.ptr()) !=
                        0u) {
                        if (bone_y - static_cast<f32>(ground_pos->x) < 6.0f) {
                            mDidHitGround = 1u;
                            if (detail::readGlobal<u32>(0x10488d50u) == 0u) {
                                detail::writeGlobal<u32>(0x10488d50u, 1u);
                                detail::writeGuestPtr(detail::globalPtr(0x1048a3b0u), 0x00,
                                                      0x10097b30u);
                            }
                            if (detail::vcallAt<u32>(actor, 0xe8, 0x0c,
                                                     detail::globalPtr(0x1048a3b0u)) != 0u &&
                                actor != nullptr) {
                                detail::writeField<u32>(actor, 0xf94, 2u);
                            }
                        }
                    }
                }
            }
        }
    }

    if (as_ctrl != nullptr && botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u) {
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x03716640u;
        if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 47u, 0u, 0u, 0u, pmf.ptr(), 1u) != 0u) {
            botw::GuestLocal<sead::Vector3f> tmp;
            botw::abi::call<void>(0x02b6659cu, tmp.ptr(), actor);
            if (void* ctrl = botw::abi::call<void*>(0x037966a8u, actor)) {
                botw::abi::call<void>(0x02b73a54u, ctrl,
                                      static_cast<f32>(*detail::ptrOf(mPosReduceRate_s)));
            }
        }
    }

    botw::abi::call<void>(0x022bf578u, this);
}

void SandwormJumpTackle::loadParams_() {
    botw::abi::call<void>(0x022bf6d8u, this); // uking::action::JumpTackle::loadParams_
    getStaticParam(&mPosReduceRate_s, "PosReduceRate");
    getStaticParam(&mGravityScale_s, "GravityScale");
    getStaticParam(&mAtkColName_s, "AtkColName");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool SandwormJumpTackle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3ccu, 0x1048a3d0u, 0x10097b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10097ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097a98u>>(type);
}

bool SandwormJumpTackle::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x022bf118u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = botw::abi::call<u32>(0x02b534e4u, detail::fieldPtr(this, 0x70), heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

BOTW_EXPORT(0x023947c8, &SandwormJumpTackle::construct);
BOTW_EXPORT(0x02394a14, &SandwormJumpTackle::init_);
BOTW_EXPORT(0x02394da4, &SandwormJumpTackle::calc_);
BOTW_EXPORT(0x0239517c, &SandwormJumpTackle::loadParams_);

BOTW_EXPORT(0x02395a0c, &SandwormJumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
