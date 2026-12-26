// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRoamCheckWater.h"
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AnimalRoamCheckWater::loadParams_() {
    botw::abi::call<void>(0x024db87cu, this); // uking::ai::AnimalRoam::loadParams_
    getStaticParam(&mWaterLevelLimitLower_s, "WaterLevelLimitLower");
    getStaticParam(&mWaterLevelLimitUpper_s, "WaterLevelLimitUpper");
}

bool AnimalRoamCheckWater::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024db518u, this, heap);
}

void AnimalRoamCheckWater::calc_() {
    constexpr f32 kPosTolerance = 0.01f;
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (mHasBlockedPos != 0u) {
        const f32 nx = fieldAt<be<f32>>(nav, 0x15cu);
        const f32 ny = fieldAt<be<f32>>(nav, 0x160u);
        const f32 nz = fieldAt<be<f32>>(nav, 0x164u);
        if (nx == nx && ny == ny && nz == nz) {
            const f32 dx = nx - static_cast<f32>(mBlockedPos.x);
            const f32 dy = ny - static_cast<f32>(mBlockedPos.y);
            const f32 dz = nz - static_cast<f32>(mBlockedPos.z);
            if ((dx < -kPosTolerance || dx > kPosTolerance) ||
                (dy < -kPosTolerance || dy > kPosTolerance) ||
                (dz < -kPosTolerance || dz > kPosTolerance)) {
                mHasBlockedPos = 0u;
                animal::resetNavMeshCharacter(virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u));
                animal::clearNavMeshPositions(virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u));
            }
        }
    }
    botw::abi::call<void>(0x024db730u, this);
}

void AnimalRoamCheckWater::leave_() { botw::abi::call<void>(0x024db878u, this); }

BOTW_EXPORT(0x024dceb8, &AnimalRoamCheckWater::loadParams_);

BOTW_EXPORT(0x024dcbd0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024db4c4u>);
BOTW_EXPORT(0x024dcc24, &AnimalRoamCheckWater::init_);
BOTW_EXPORT(0x024dcc5c, &AnimalRoamCheckWater::calc_);
BOTW_EXPORT(0x024dceb4, &AnimalRoamCheckWater::leave_);
BOTW_EXPORT(0x024dd5f4, &aiHandlePendingChildChange);

} // namespace uking::ai
