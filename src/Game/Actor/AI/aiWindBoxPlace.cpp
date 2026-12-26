#include "Game/Actor/AI/aiWindBoxPlace.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

namespace {

struct WindBoxPlaceActorView {
    BOTW_PAD(0x00, 0x278);
    be<f32> mRotY{};
};
BOTW_CHECK_OFFSET(WindBoxPlaceActorView, mRotY, 0x278);

struct PauseMgrView {
    BOTW_PAD(0x00, 0x530);
    be<u32> mState{};
};
BOTW_CHECK_OFFSET(PauseMgrView, mState, 0x530);

} // namespace

bool WindBoxPlace::init_(sead::Heap* heap) {
    void* actor = rawPtr(mActor);
    const f32 sx = static_cast<f32>(fieldAt<be<f32>>(actor, 0x274u));
    const f32 sy = static_cast<f32>(fieldAt<be<f32>>(actor, 0x278u));
    const f32 sz = static_cast<f32>(fieldAt<be<f32>>(actor, 0x27cu));

    botw::GuestLocal<sead::Vector3f> size;
    size->x = sx * 2.0f;
    size->y = sy * 2.0f;
    size->z = sz + sz;

    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x0379864cu, actor, pos.ptr());

    botw::GuestLocal<props::Matrix34f> mtx;
    botw::abi::call<void>(0x037985e0u, actor, mtx.ptr());

    const f32 yaw = botw::abi::call<f32>(0x04210e90u, static_cast<f32>(mtx->m[0][2]),
                                         static_cast<f32>(mtx->m[2][2]));
    botw::GuestLocal<sead::Vector3f> rot;
    rot->x = 0.0f;
    rot->y = yaw;
    rot->z = 0.0f;

    pos->y = static_cast<f32>(pos->y) + sy;
    botw::abi::call<void>(0x0366ffc0u, mSubobject, pos.ptr(), size.ptr(), rot.ptr(), heap, 0u);
    botw::abi::call<void>(0x0366ff48u, mSubobject, static_cast<f32>(*rawPtr(mWindPower_m)));

    static constexpr f32 kDirs[8][3] = {
        {0.0f, 0.0f, 1.0f},  {-1.0f, 0.0f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {-1.0f, 0.0f, -1.0f},
        {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f, -1.0f}, {1.0f, 0.0f, 0.0f},  {1.0f, 0.0f, 1.0f},
    };
    botw::GuestLocal<sead::Vector3f> dir;
    const u32 dir_idx = static_cast<u32>(*rawPtr(mWindDir_m));
    if (dir_idx <= 7u) {
        dir->x = kDirs[dir_idx][0];
        dir->y = kDirs[dir_idx][1];
        dir->z = kDirs[dir_idx][2];
    }
    botw::abi::call<void>(0x0366ff70u, mSubobject, dir.ptr());
    return true;
}

void WindBoxPlace::calc_() {
    virtualCall<void>(rawPtr(mActor), 0xe8u, 106u);
    auto* pause_mgr = rawPtr(botw::global_at<gptr<PauseMgrView>, 0x1047be88u>());
    if (static_cast<u32>(pause_mgr->mState) == 1u)
        return;

    botw::GuestLocal<LocalStorage<0x30>> mtx;
    botw::GuestLocal<LocalStorage<0x30>> rot;
    auto* actor = reinterpret_cast<const WindBoxPlaceActorView*>(rawPtr(mActor));
    const f32 angle = static_cast<f32>(actor->mRotY);
    botw::abi::call<void>(0x037985e0u, rawPtr(mActor), mtx.ptr());
    botw::abi::call<void>(0x03c7006cu, rot.ptr(), 0.0f, angle, 0.0f);
    botw::abi::call<void>(0x03c6fe90u, mtx.ptr(), rot.ptr(), mtx.ptr());
    botw::abi::call<void>(0x03670444u, mSubobject, mtx.ptr());
}

bool WindBoxPlace::updateForPreDelete() { return callSubobject<0x30u, 0x036703fcu, bool>(this); }

bool WindBoxPlace::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2c8u, 0x1048e2ccu, 0x10172e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172df4u>>(type);
}

BOTW_EXPORT(0x0297b558, &WindBoxPlace::init_);
BOTW_EXPORT(0x0297b784, &WindBoxPlace::calc_);
BOTW_EXPORT(0x0297b980, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297b9bc, &aiPostLeave);
BOTW_EXPORT(0x0297b9c8, &WindBoxPlace::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0297ba84, &WindBoxPlace::updateForPreDelete);

} // namespace uking::ai
