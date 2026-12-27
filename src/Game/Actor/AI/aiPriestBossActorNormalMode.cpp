// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorNormalMode.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

constexpr u32 kAiInit = 0x027fea28u;
constexpr u32 kAllocHeap = 0x0308e5c8u;
constexpr u32 kActionChoicePoolCtor = 0x02b61c18u;
constexpr u32 kActionChoicePoolAlloc = 0x02b61d8cu;
constexpr u32 kActionChoicePoolPushFront = 0x0308e7e8u;
constexpr u32 kPriestBossAllocTag = 0x1013ad10u;
constexpr u32 kActionChoicePoolSize = 0x20u;
constexpr ActionChoiceVtbls kNormalModeVtbls{0x1013ae34u, 0x1013ae1cu, 0x1013ae4cu};
constexpr s32 kActionChoiceCapacity = 13;
constexpr s32 kActionChoiceCount = 12;
constexpr u16 kFirstRateVtableSlot = 35;
constexpr s32 kPriestBossVtableOffset = 12;
constexpr u32 kDefaultActionWeight = 150;

struct PoolCapacityArg {
    be<s32> baseIndex{};
    be<s32> capacity{};
};
BOTW_CHECK_SIZE(PoolCapacityArg, 0x08);

} // namespace

[[gnu::noinline]] ActionChoiceNode* addActionChoiceNode(ActionChoicePool* pool, u32 default_vtbl) {
    if (static_cast<s32>(pool->count) >= static_cast<s32>(pool->capacity))
        return nullptr;

    ActionChoiceNode* node = rawPtr(pool->freeHead);
    if (node == nullptr)
        return nullptr;

    pool->freeHead = reinterpret_cast<ActionChoiceNode*>(rawPtr(node->inner.payloadPtr));
    for (auto& word : node->inner.payload.words)
        word = 0u;
    node->inner.payloadPtr = &node->inner.payload;
    node->inner.weight = kDefaultActionWeight;
    node->inner.field08 = 0u;
    node->inner.field0c = 0u;
    node->delegate.vtbl = ptrFromGuest<const void>(default_vtbl);
    node->delegate.obj = ptrFromGuest<void>(1u);
    node->scoreA = -1.0f;
    node->scoreB = -1.0f;
    node->field27c = -1;
    node->actionId = -1;
    node->nextLink = nullptr;
    node->prevLink = nullptr;
    botw::abi::call<void>(kActionChoicePoolPushFront, pool, &node->nextLink);
    pool->count = static_cast<s32>(pool->count) + 1;
    return node;
}

void registerActionChoiceNode(ActionChoicePool* pool, void* self, s32 action_id, u16 vtable_slot,
                              const ActionChoiceVtbls& vtbls) {
    ActionChoiceNode* node = addActionChoiceNode(pool, vtbls.defaultVtbl);
    // The game doesn't check for a full pool here.
    node->inner.field08 = 0u;
    node->inner.field0c = 0u;
    node->actionId = action_id;
    node->field27c = 0;
    node->scoreA = 0.0f;
    node->scoreB = 0.0f;
    node->delegate.vtbl = ptrFromGuest<const void>(vtbls.tempVtbl);
    node->delegate.obj = self;
    node->delegate.thisAdj = 0;
    node->delegate.vtableSlot = vtable_slot;
    node->delegate.vtableOffset = kPriestBossVtableOffset;
    node->delegate.vtbl = ptrFromGuest<const void>(vtbls.finalVtbl);
}

bool PriestBossActorNormalMode::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(kAiInit, this, heap) == 0u)
        return false;

    void* pool_mem =
        botw::abi::call<void*>(kAllocHeap, kActionChoicePoolSize, heap, kPriestBossAllocTag);
    ActionChoicePool* pool =
        pool_mem != nullptr ? botw::abi::call<ActionChoicePool*>(kActionChoicePoolCtor, pool_mem)
                            : nullptr;
    mActionChoices = pool;
    if (pool == nullptr)
        return false;

    botw::GuestLocal<PoolCapacityArg> cap;
    cap->baseIndex = 0;
    cap->capacity = kActionChoiceCapacity;
    if (botw::abi::call<u32>(kActionChoicePoolAlloc, pool, cap.ptr(), heap) == 0u)
        return false;

    for (s32 action_id = 0; action_id < kActionChoiceCount; ++action_id) {
        registerActionChoiceNode(rawPtr(mActionChoices), this, action_id,
                                 static_cast<u16>(kFirstRateVtableSlot + action_id),
                                 kNormalModeVtbls);
    }
    return true;
}

void PriestBossActorNormalMode::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mApproachWarpRate_s, "ApproachWarpRate");
    getStaticParam(&mApproachStartDistance_s, "ApproachStartDistance");
    getStaticParam(&mLeaveStartDistance_s, "LeaveStartDistance");
    getStaticParam(&mLeaveStartTime_s, "LeaveStartTime");
    getStaticParam(&mWaitMinTime_s, "WaitMinTime");
    getStaticParam(&mWaitMaxTime_s, "WaitMaxTime");
    getStaticParam(&mSecondHalfLifePercent_s, "SecondHalfLifePercent");
    getStaticParam(&mFramesRestrictEarthRelease_s, "FramesRestrictEarthRelease");
    getStaticParam(&mWarpPosDistFromPlayer_s, "WarpPosDistFromPlayer");
    getStaticParam(&mStageMarginRateForEarthRelease_s, "StageMarginRateForEarthRelease");
    getStaticParam(&mIsManagedBtlMgr_s, "IsManagedBtlMgr");
    getDynamicParam(&mFromSyncMode_d, "FromSyncMode");
    getAITreeVariable(&mEquipWeaponBufIndex_a, "EquipWeaponBufIndex");
    getAITreeVariable(&mReturnFromBananaMode_a, "ReturnFromBananaMode");
}

bool PriestBossActorNormalMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d1d0u, 0x1048d1ccu, 0x1013ad54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013ad44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013ad34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ad24u>>(type);
}

BOTW_EXPORT(0x02807bf4, &PriestBossActorNormalMode::init_);
BOTW_EXPORT(0x02809e4c, &PriestBossActorNormalMode::loadParams_);

BOTW_EXPORT(0x0280aaa4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280aaec, &PriestBossActorNormalMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
