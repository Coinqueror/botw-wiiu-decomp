#include "Game/Actor/AI/aiStopTimerObserver.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

struct ContactIter {
    gptr<gptr<props::ContactBodyView>> cur{};
    BOTW_PAD(0x04, 0x04);
    gptr<gptr<props::ContactBodyView>> end{};
    BOTW_PAD(0x0c, 0x08);
};
BOTW_CHECK_SIZE(ContactIter, 0x14);

} // namespace

void StopTimerObserver::calc_() {
    bool has_stasis = false;
    void* phys = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u));
    if (phys != nullptr) {
        u8* body = nullptr;
        if (static_cast<s32>(fieldAt<be<s32>>(phys, 0x3cu)) != 0)
            body = static_cast<u8*>(props::readPtrArrayEntry(phys, 0x44u, 0u));
        if (body != nullptr) {
            if (void* list = rawPtr(fieldAt<gptr<void>>(body, 0x08u))) {
                botw::GuestLocal<ContactIter> check;
                botw::abi::call<void>(0x034cefacu, check.ptr(), body + 0x34u, list);
                if (rawPtr(check->cur) != rawPtr(check->end)) {
                    botw::GuestLocal<ContactIter> it;
                    botw::GuestLocal<ContactIter> end;
                    botw::abi::call<void>(0x034cefacu, it.ptr(), body + 0x34u, list);
                    botw::abi::call<void>(0x034cf0b4u, end.ptr(), body + 0x34u, list, 1u);
                    while (rawPtr(it->cur) != rawPtr(end->cur)) {
                        const auto* entry = rawPtr(*rawPtr(it->cur));
                        botw::GuestLocal<props::ActorHandle> ref;
                        ref->flag0 = 0u;
                        ref->actor = nullptr;
                        ref->flag8 = 0u;
                        botw::abi::call<void>(0x0339e4d4u, ref.ptr(), rawPtr(entry->link));
                        if (rawPtr(ref->actor) != nullptr &&
                            botw::abi::call<u32>(0x030e46b0u, ref.ptr()) != 0u) {
                            has_stasis = true;
                            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                            break;
                        }
                        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                        auto cur = rawPtr(it->cur);
                        auto finish = rawPtr(it->end);
                        do {
                            ++cur;
                        } while (cur != finish && (rawPtr(*cur)->active & 1u) != 0u);
#if BOTW_GUEST_LAYOUT
                        it->cur =
                            gptr<gptr<props::ContactBodyView>>::from_raw(botw::host_to_guest(cur));
#else
                        it->cur = cur;
#endif
                    }
                }
            }
        }
    }

    const char* none_str = rodataStr<0x10160080u>("ビタロックオブジェクトなし");
    const char* found_str = rodataStr<0x101600a8u>("ビタロックオブジェクトあり");
    if (props::isCurrentChild(this, none_str) && has_stasis) {
        props::changeChild(this, found_str);
    } else if (props::isCurrentChild(this, found_str) && !has_stasis) {
        props::changeChild(this, none_str);
    }
}

bool StopTimerObserver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcd4u, 0x1048dcd8u, 0x10160048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160028u>>(type);
}

BOTW_EXPORT(0x029037b0, (&constructAiZero<StopTimerObserver, kAiCtor, 0x101600d8u>));
BOTW_EXPORT(0x02903814, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029038d4, &StopTimerObserver::calc_);
BOTW_EXPORT(0x02903b64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02903ba0, &aiPostLeave);
BOTW_EXPORT(0x02903bac, &StopTimerObserver::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
