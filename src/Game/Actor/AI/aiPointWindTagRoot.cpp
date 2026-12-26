#include "Game/Actor/AI/aiPointWindTagRoot.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

using PointWindTagTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486e40u, 0x1048766cu, 0x10137374u>;
using WindTargetTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485e9cu, 0x10486518u, 0x10137344u>;

} // namespace

void PointWindTagRoot::calc_() {
    void* raw_actor = rawPtr(mActor);
    void* tag_actor = dynamicCast<PointWindTagTypeNode>(raw_actor, 0xe8u);

    const bool flip_dir = botw::abi::call<u32>(0x0339a0d0u, raw_actor) != 0u;
    bool applied = false;

    if (tag_actor != nullptr) {
        botw::GuestLocal<props::ActorHandle> ref;
        ref->flag0 = 0u;
        ref->actor = nullptr;
        ref->flag8 = 0u;
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), tag_actor);
        void* owner = botw::abi::call<void*>(0x03284d44u, ref.ptr());
        virtualCall<void>(tag_actor, 0xe8u, 106u);

        if (owner != nullptr && static_cast<s32>(fieldAt<be<s32>>(owner, 0x58u)) != 0) {
            u8* list_lock = static_cast<u8*>(owner) + 0x08u;
            const s32 count = static_cast<s32>(fieldAt<be<s32>>(owner, 0x58u));
            const u8* head = rawPtr(fieldAt<gptr<u8>>(owner, 0x54u));
            const s32 node_off = static_cast<s32>(fieldAt<be<s32>>(owner, 0x5cu));
            const u8* node = (count > 0 && head != nullptr) ? (head - node_off) : nullptr;
            botw::abi::call<void>(0x030bb7f0u, list_lock);

            const u8* list_base = static_cast<const u8*>(owner) + 0x50u;
            while (node != nullptr) {
                if (const u8* body = rawPtr(fieldAt<gptr<u8>>(node, 0x04u))) {
                    void* target = dynamicCast<WindTargetTypeNode>(
                        rawPtr(fieldAt<gptr<void>>(body, 0x60u)), 0x0u);
                    if (target != nullptr) {
                        botw::GuestLocal<props::ActorHandle> tmp;
                        tmp->flag0 = 0u;
                        tmp->actor = nullptr;
                        tmp->flag8 = 0u;
                        botw::abi::call<void>(0x0312a6e4u, target, tmp.ptr());
                        const u32 is_player = botw::abi::call<u32>(0x03393850u, tmp.ptr());
                        botw::abi::call<void>(0x031f9d70u, tmp.ptr(), 2u);
                        if (is_player != 0u) {
                            s32 dir = static_cast<s32>(*rawPtr(mWindDir_m));
                            const f32 power = static_cast<f32>(*rawPtr(mWindPower_m));
                            if (flip_dir) {
                                dir += 4;
                                if (dir >= 8)
                                    dir -= 8;
                            }
                            void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
                            botw::abi::call<void>(0x036792d4u, mgr, dir, 1u, power);
                            applied = true;
                        }
                    }
                }
                const u8* next_link = rawPtr(fieldAt<gptr<u8>>(node + node_off, 0x04u));
                node = (next_link == list_base) ? nullptr : (next_link - node_off);
            }
            botw::abi::call<void>(0x030bb7f8u, list_lock);
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        if (applied)
            return;
    }

    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
    botw::abi::call<void>(0x03679320u, mgr);
}

bool PointWindTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d038u, 0x1048d03cu, 0x10137334u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137314u>>(type);
}

BOTW_EXPORT(0x027e9ad8, &PointWindTagRoot::calc_);
BOTW_EXPORT(0x027e9e78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e9eb4, &aiPostLeave);
BOTW_EXPORT(0x027e9ec0, &PointWindTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e9f7c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
