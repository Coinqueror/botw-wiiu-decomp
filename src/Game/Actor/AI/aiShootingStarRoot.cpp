#include "Game/Actor/AI/aiShootingStarRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

struct ShootingStarMgrView {
    BOTW_PAD(0x0, 0x45c);
    be<u32> mCount;
    BOTW_PAD(0x460, 0x4);
    gptr<gptr<void>> mEntries;
};
BOTW_CHECK_OFFSET(ShootingStarMgrView, mCount, 0x45c);
BOTW_CHECK_OFFSET(ShootingStarMgrView, mEntries, 0x464);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void ShootingStarRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* mgr = rawPtr(botw::global_at<gptr<ShootingStarMgrView>, 0x1047be88u>());
    if (mgr == nullptr)
        return;

    void* entry = nullptr;
    if (static_cast<u32>(mgr->mCount) > 2u)
        entry = rawPtr(rawPtr(mgr->mEntries)[2]);
    if (entry == nullptr)
        return;

    if (botw::abi::call<u32>(0x0364f02cu, entry) != 0u) {
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x028a0768u);
        pack->mCount = 0;

        const auto& gvec = botw::global_at<sead::Vector3f, 0x10549de8u>();
        botw::GuestLocal<sead::Vector3f> neg_vec;
        neg_vec->x = -static_cast<f32>(gvec.x);
        neg_vec->y = -static_cast<f32>(gvec.y);
        neg_vec->z = -static_cast<f32>(gvec.z);

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10152b90u>("HitGroundAngle"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), neg_vec.ptr(), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x10152ba0u>("光の柱を出す"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x028a0804u, 0u, 0u);
    } else {
        aiChangeChildRaw(this, rodataStr<0x10152b80u>("飛んでいく"), nullptr);
    }
}

void ShootingStarRoot::calc_() {
    if (aiIsChildFinished(this) || aiIsChildFailed(this))
        return;

    void* actor = rawPtr(mActor);
    const sead::Vector3f pos = props::readActorPos(actor);
    const f32 x = static_cast<f32>(pos.x);
    const f32 z = static_cast<f32>(pos.z);
    if (x < -4000.0f || x > 4000.0f || z < -3000.0f || z > 3000.0f) {
        botw::abi::call<void>(0x0378a374u, actor, 0u);
        aiSetFailed(this);
    }

    auto* child = static_cast<ksys::act::ai::ActionBase*>(props::getCurrentChild(this));
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        virtualCall<void>(child, 0x0cu, 5u);
        return;
    }

    if (props::isCurrentChildRodata<0x10152bc8u>(this, "飛んでいく")) {
        if (!aiIsChildFinished(child)) {
            botw::abi::call<void>(0x0378a374u, actor, 0u);
            aiSetFinished(this);
            return;
        }

        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x028a0768u);
        pack->mCount = 0;

        const f32 nx = static_cast<f32>(fieldAt<be<f32>>(actor, 0x25cu));
        const f32 ny = static_cast<f32>(fieldAt<be<f32>>(actor, 0x260u));
        const f32 nz = static_cast<f32>(fieldAt<be<f32>>(actor, 0x264u));
        botw::GuestLocal<sead::Vector3f> normal;
        if (nx == 0.0f && ny == 0.0f && nz == 0.0f) {
            const sead::Vector3f up = sead::Vector3f::ey();
            normal->x = -static_cast<f32>(up.x);
            normal->y = -static_cast<f32>(up.y);
            normal->z = -static_cast<f32>(up.z);
        } else {
            normal->x = nx;
            normal->y = ny;
            normal->z = nz;
        }

        botw::GuestLocal<props::SafeStringView> key;
        props::storeRodataStringView<0x10152bd8u>(*key.ptr(), "HitGroundAngle");
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), normal.ptr(), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x10152be8u>("光の柱を出す"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x028a0804u, 0u, 0u);
    } else if (props::isCurrentChildRodata<0x10152be8u>(this, "光の柱を出す")) {
        botw::abi::call<void>(0x0378a374u, actor, 0u);
        aiSetFinished(this);
    }
}

bool ShootingStarRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da40u, 0x1048da44u, 0x10152b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152b50u>>(type);
}

BOTW_EXPORT(0x028a01a4, (&constructAiZero<ShootingStarRoot, kAiCtor, 0x10152c04u>));
BOTW_EXPORT(0x028a0208, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a0264, &ShootingStarRoot::enter_);
BOTW_EXPORT(0x028a03b0, &ShootingStarRoot::calc_);
BOTW_EXPORT(0x028a08c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a08fc, &aiPostLeave);
BOTW_EXPORT(0x028a0908, &ShootingStarRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
