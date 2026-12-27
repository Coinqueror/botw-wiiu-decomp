// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
namespace uking::action {

bool action_helper_02171d44(void* self, void* heap) {
    return botw::abi::call<bool>(0x02175f90u, self, heap);
}
BOTW_EXPORT(0x02171d44, &action_helper_02171d44);

ksys::act::ai::ActionBase* action_helper_02171d48(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02176838u, param_p0);
    u8 flag_2 = detail::readField<u8>(param_p0, 0xb);
    u32 val_3 = (static_cast<u32>(flag_2) | 0x4u);
    detail::writeField<u8>(param_p0, 0xb, static_cast<u8>(val_3));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x02171d48, &action_helper_02171d48);

void action_helper_02171dc0(void* self) { botw::abi::call<void>(0x02176c28u, self); }
BOTW_EXPORT(0x02171dc0, &action_helper_02171dc0);

ksys::act::ai::ActionBase* action_helper_02171ebc(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10488058u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10488058u, 0x1u);
        detail::writeGuest<u32>(0x1048805cu, 0x10035584u);
    }
    if (!((param_u1 == 0x1048805cu))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487eb8u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487eb8u, 0x1u);
            detail::writeGuest<u32>(0x10487ebcu, 0x10035574u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10487ebcu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x10035564u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10030000u + 0x5554u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02171ebc, &action_helper_02171ebc);

ksys::act::ai::ActionBase* action_helper_021721cc(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a506cu, 0x0u);
    detail::writeGuest<f32>(0x104a50a4u, 0.5f);
    detail::writeGuest<f32>(0x104a50acu, 0.5f);
    u32 val_1 = (0x104a0000u + 0x50acu);
    detail::writeGuest<f32>(0x104a50a0u, 0.5f);
    detail::writeGuest<f32>(0x104a5074u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a50e0u, 0.0f);
    detail::writeGuest<f32>(0x104a50dcu, 1.0f);
    detail::writeGuest<f32>(0x104a50e4u, 0.0f);
    detail::writeGuest<f32>(0x104a5098u, 0.5f);
    detail::writeGuest<f32>(0x104a509cu, 0.5f);
    detail::writeGuest<f32>(0x104a50a8u, 1.0f);
    detail::writeGuest<f32>(0x104a5094u, 0.0f);
    detail::writeGuest<f32>(0x104a508cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5084u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a5090u, 0.0f);
    detail::writeGuest<f32>(0x104a50d8u, 0.5f);
    detail::writeGuest<f32>(0x104a5070u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a507cu, 0.0f);
    detail::writeGuest<f32>(0x104a50d4u, 1.0f);
    detail::writeGuest<f32>(0x104a50d0u, 1.0f);
    detail::writeGuest<f32>(0x104a5080u, 0.0f);
    detail::writeGuest<f32>(0x104a50c8u, 1.0f);
    detail::writeGuest<f32>(0x104a50ecu, 1.0f);
    u32 val_2 = (0x104a0000u + 0x50ecu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5088u, 1.0f);
    detail::writeGuest<u32>(0x104a5078u, 0x8004efu);
    detail::writeGuest<f32>(0x104a50bcu, 1.0f);
    detail::writeGuest<f32>(0x104a50fcu, 0.0f);
    u32 val_3 = (0x104a0000u + 0x50fcu);
    detail::writeGuest<f32>(0x104a50ccu, 1.0f);
    detail::writeGuest<f32>(0x104a50c4u, 1.0f);
    detail::writeGuest<f32>(0x104a50c0u, 1.0f);
    detail::writeGuest<f32>(0x104a50e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a5170u, 0.0f);
    detail::writeGuest<f32>(0x104a516cu, 1.0f);
    detail::writeGuest<f32>(0x104a5128u, 1.0f);
    detail::writeGuest<f32>(0x104a5124u, 1.0f);
    detail::writeGuest<f32>(0x104a5120u, 0.0f);
    detail::writeGuest<f32>(0x104a5158u, 0.5f);
    detail::writeGuest<f32>(0x104a511cu, 0.0f);
    detail::writeGuest<f32>(0x104a5138u, 0.5f);
    detail::writeGuest<f32>(0x104a510cu, 0.0f);
    u32 val_4 = (0x104a0000u + 0x510cu);
    detail::writeGuest<f32>(0x104a515cu, 1.0f);
    u32 val_5 = (0x104a0000u + 0x515cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a512cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a514cu, 1.0f);
    detail::writeGuest<f32>(0x104a5150u, 1.0f);
    detail::writeGuest<f32>(0x104a5154u, 0.0f);
    detail::writeGuest<f32>(0x104a517cu, 0.0f);
    u32 val_6 = (0x104a0000u + 0x517cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a5130u, 0.0f);
    detail::writeGuest<f32>(0x104a5134u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a5174u, 1.0f);
    detail::writeGuest<f32>(0x104a519cu, 0.0f);
    u32 val_7 = (0x104a0000u + 0x519cu);
    detail::writeGuest<f32>(0x104a51b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a51b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a51acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5148u, 1.0f);
    detail::writeGuest<f32>(0x104a5140u, 1.0f);
    detail::writeGuest<f32>(0x104a5144u, 0.0f);
    detail::writeGuest<f32>(0x104a513cu, 1.0f);
    detail::writeGuest<f32>(0x104a518cu, 0.0f);
    u32 val_8 = (0x104a0000u + 0x518cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5178u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021721cc, &action_helper_021721cc);

ksys::act::ai::ActionBase* action_helper_02174218(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x80);
    u32 val_2 = detail::readField<u32>(param_p0, 0xa0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    f32 fval_4 = detail::readField<f32>(param_p0, 0x48);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    if (!((static_cast<s32>(val_3) == 0))) {
        f32 fmv_6 = fval_5;
        if (!(!((static_cast<f64>(fval_4) > static_cast<f64>(fval_5))))) {
            u32 val_7 = detail::readField<u32>(param_p0, 0x9c);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
            if (static_cast<f64>(fval_4) < static_cast<f64>(fval_8)) {
                return static_cast<ksys::act::ai::ActionBase*>(param_p0);
            }
            fmv_6 = fval_8;
        }
        detail::writeField<f32>(param_p0, 0x48, fmv_6);
        detail::writeField<f32>(param_p0, 0x4c, 0.0f);
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    } else {
        if (!((static_cast<f64>(fval_4) < static_cast<f64>(fval_5)))) {
            detail::writeField<f32>(param_p0, 0x48, fval_5);
            detail::writeField<f32>(param_p0, 0x4c, 0.0f);
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        } else {
            u32 val_9 = detail::readField<u32>(param_p0, 0x9c);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
            f32 fval_11 = (-(fval_10));
            if (static_cast<f64>(fval_4) > static_cast<f64>(fval_11)) {
                return static_cast<ksys::act::ai::ActionBase*>(param_p0);
            }
            detail::writeField<f32>(param_p0, 0x48, fval_11);
            detail::writeField<f32>(param_p0, 0x4c, 0.0f);
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        }
    }
}
BOTW_EXPORT(0x02174218, &action_helper_02174218);

void action_helper_021743f8(void* self) { botw::abi::call<void>(0x02176c28u, self); }
BOTW_EXPORT(0x021743f8, &action_helper_021743f8);

ksys::act::ai::ActionBase* action_helper_02174710(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a5338u, 0x0u);
    detail::writeGuest<f32>(0x104a5370u, 0.5f);
    detail::writeGuest<f32>(0x104a5378u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x5378u);
    detail::writeGuest<f32>(0x104a536cu, 0.5f);
    detail::writeGuest<f32>(0x104a5340u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a53acu, 0.0f);
    detail::writeGuest<f32>(0x104a53a8u, 1.0f);
    detail::writeGuest<f32>(0x104a53b0u, 0.0f);
    detail::writeGuest<f32>(0x104a5364u, 0.5f);
    detail::writeGuest<f32>(0x104a5368u, 0.5f);
    detail::writeGuest<f32>(0x104a5374u, 1.0f);
    detail::writeGuest<f32>(0x104a5360u, 0.0f);
    detail::writeGuest<f32>(0x104a5358u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5350u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a535cu, 0.0f);
    detail::writeGuest<f32>(0x104a53a4u, 0.5f);
    detail::writeGuest<f32>(0x104a533cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a5348u, 0.0f);
    detail::writeGuest<f32>(0x104a53a0u, 1.0f);
    detail::writeGuest<f32>(0x104a539cu, 1.0f);
    detail::writeGuest<f32>(0x104a534cu, 0.0f);
    detail::writeGuest<f32>(0x104a5394u, 1.0f);
    detail::writeGuest<f32>(0x104a53b8u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x53b8u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5354u, 1.0f);
    detail::writeGuest<u32>(0x104a5344u, 0x8004efu);
    detail::writeGuest<f32>(0x104a5388u, 1.0f);
    detail::writeGuest<f32>(0x104a53c8u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x53c8u);
    detail::writeGuest<f32>(0x104a5398u, 1.0f);
    detail::writeGuest<f32>(0x104a5390u, 1.0f);
    detail::writeGuest<f32>(0x104a538cu, 1.0f);
    detail::writeGuest<f32>(0x104a53b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a543cu, 0.0f);
    detail::writeGuest<f32>(0x104a5438u, 1.0f);
    detail::writeGuest<f32>(0x104a53f4u, 1.0f);
    detail::writeGuest<f32>(0x104a53f0u, 1.0f);
    detail::writeGuest<f32>(0x104a53ecu, 0.0f);
    detail::writeGuest<f32>(0x104a5424u, 0.5f);
    detail::writeGuest<f32>(0x104a53e8u, 0.0f);
    detail::writeGuest<f32>(0x104a5404u, 0.5f);
    detail::writeGuest<f32>(0x104a53d8u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x53d8u);
    detail::writeGuest<f32>(0x104a5428u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x5428u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a53f8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5418u, 1.0f);
    detail::writeGuest<f32>(0x104a541cu, 1.0f);
    detail::writeGuest<f32>(0x104a5420u, 0.0f);
    detail::writeGuest<f32>(0x104a5448u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x5448u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a53fcu, 0.0f);
    detail::writeGuest<f32>(0x104a5400u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a5440u, 1.0f);
    detail::writeGuest<f32>(0x104a5468u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x5468u);
    detail::writeGuest<f32>(0x104a5480u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a547cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5478u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5414u, 1.0f);
    detail::writeGuest<f32>(0x104a540cu, 1.0f);
    detail::writeGuest<f32>(0x104a5410u, 0.0f);
    detail::writeGuest<f32>(0x104a5408u, 1.0f);
    detail::writeGuest<f32>(0x104a5458u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x5458u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5444u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02174710, &action_helper_02174710);

ksys::act::ai::ActionBase* action_helper_021749c4(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10488078u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10488078u, 0x1u);
        detail::writeGuest<u32>(0x1048807cu, 0x10035c4cu);
    }
    if (!((param_u1 == 0x1048807cu))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487eb8u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487eb8u, 0x1u);
            detail::writeGuest<u32>(0x10487ebcu, 0x10035c3cu);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10487ebcu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x10035c2cu);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10030000u + 0x5c1cu);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021749c4, &action_helper_021749c4);

bool action_helper_021754d0(void* self, void* heap) {
    return botw::abi::call<bool>(0x02175f90u, self, heap);
}
BOTW_EXPORT(0x021754d0, &action_helper_021754d0);

void action_helper_021756c8(void* self) { botw::abi::call<void>(0x02176c28u, self); }
BOTW_EXPORT(0x021756c8, &action_helper_021756c8);

ksys::act::ai::ActionBase* action_helper_02175858(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a5494u, 0x0u);
    detail::writeGuest<f32>(0x104a54ccu, 0.5f);
    detail::writeGuest<f32>(0x104a54d4u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x54d4u);
    detail::writeGuest<f32>(0x104a54c8u, 0.5f);
    detail::writeGuest<f32>(0x104a549cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5508u, 0.0f);
    detail::writeGuest<f32>(0x104a5504u, 1.0f);
    detail::writeGuest<f32>(0x104a550cu, 0.0f);
    detail::writeGuest<f32>(0x104a54c0u, 0.5f);
    detail::writeGuest<f32>(0x104a54c4u, 0.5f);
    detail::writeGuest<f32>(0x104a54d0u, 1.0f);
    detail::writeGuest<f32>(0x104a54bcu, 0.0f);
    detail::writeGuest<f32>(0x104a54b4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a54acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a54b8u, 0.0f);
    detail::writeGuest<f32>(0x104a5500u, 0.5f);
    detail::writeGuest<f32>(0x104a5498u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a54a4u, 0.0f);
    detail::writeGuest<f32>(0x104a54fcu, 1.0f);
    detail::writeGuest<f32>(0x104a54f8u, 1.0f);
    detail::writeGuest<f32>(0x104a54a8u, 0.0f);
    detail::writeGuest<f32>(0x104a54f0u, 1.0f);
    detail::writeGuest<f32>(0x104a5514u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x5514u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a54b0u, 1.0f);
    detail::writeGuest<u32>(0x104a54a0u, 0x8004efu);
    detail::writeGuest<f32>(0x104a54e4u, 1.0f);
    detail::writeGuest<f32>(0x104a5524u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5524u);
    detail::writeGuest<f32>(0x104a54f4u, 1.0f);
    detail::writeGuest<f32>(0x104a54ecu, 1.0f);
    detail::writeGuest<f32>(0x104a54e8u, 1.0f);
    detail::writeGuest<f32>(0x104a5510u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a5598u, 0.0f);
    detail::writeGuest<f32>(0x104a5594u, 1.0f);
    detail::writeGuest<f32>(0x104a5550u, 1.0f);
    detail::writeGuest<f32>(0x104a554cu, 1.0f);
    detail::writeGuest<f32>(0x104a5548u, 0.0f);
    detail::writeGuest<f32>(0x104a5580u, 0.5f);
    detail::writeGuest<f32>(0x104a5544u, 0.0f);
    detail::writeGuest<f32>(0x104a5560u, 0.5f);
    detail::writeGuest<f32>(0x104a5534u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x5534u);
    detail::writeGuest<f32>(0x104a5584u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x5584u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5554u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5574u, 1.0f);
    detail::writeGuest<f32>(0x104a5578u, 1.0f);
    detail::writeGuest<f32>(0x104a557cu, 0.0f);
    detail::writeGuest<f32>(0x104a55a4u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x55a4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a5558u, 0.0f);
    detail::writeGuest<f32>(0x104a555cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a559cu, 1.0f);
    detail::writeGuest<f32>(0x104a55c4u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x55c4u);
    detail::writeGuest<f32>(0x104a55dcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a55d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a55d4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5570u, 1.0f);
    detail::writeGuest<f32>(0x104a5568u, 1.0f);
    detail::writeGuest<f32>(0x104a556cu, 0.0f);
    detail::writeGuest<f32>(0x104a5564u, 1.0f);
    detail::writeGuest<f32>(0x104a55b4u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x55b4u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a55a0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02175858, &action_helper_02175858);

ksys::act::ai::ActionBase* action_helper_02175ce0(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10488088u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10488088u, 0x1u);
        detail::writeGuest<u32>(0x1048808cu, 0x10035ff0u);
    }
    if (!((param_u1 == 0x1048808cu))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487eb8u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487eb8u, 0x1u);
            detail::writeGuest<u32>(0x10487ebcu, 0x10035fe0u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10487ebcu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x10035fd0u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10030000u + 0x5fc0u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02175ce0, &action_helper_02175ce0);

ksys::act::ai::ActionBase* action_helper_021791c8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a5638u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x5638u);
    detail::writeGuest<f32>(0x104a562cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a5634u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a5628u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a5630u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5658u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x5658u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a5635u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5648u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5648u);
    detail::writeGuest<f32>(0x104a5674u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5684u, 1.0f);
    detail::writeGuest<f32>(0x104a56acu, 0.0f);
    detail::writeGuest<f32>(0x104a56a8u, 1.0f);
    detail::writeGuest<f32>(0x104a5694u, 0.5f);
    detail::writeGuest<u32>(0x104a5624u, 0x0u);
    detail::writeGuest<f32>(0x104a56b0u, 0.0f);
    detail::writeGuest<f32>(0x104a56b4u, 0.5f);
    detail::writeGuest<f32>(0x104a56d8u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x56d8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5688u, 1.0f);
    detail::writeGuest<f32>(0x104a5680u, 1.0f);
    detail::writeGuest<f32>(0x104a56e8u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x56e8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a56bcu, 1.0f);
    detail::writeGuest<f32>(0x104a56c0u, 0.0f);
    detail::writeGuest<f32>(0x104a568cu, 1.0f);
    detail::writeGuest<f32>(0x104a5690u, 1.0f);
    detail::writeGuest<f32>(0x104a5678u, 1.0f);
    detail::writeGuest<f32>(0x104a567cu, 1.0f);
    detail::writeGuest<f32>(0x104a5670u, 0.5f);
    detail::writeGuest<f32>(0x104a56c4u, 1.0f);
    detail::writeGuest<f32>(0x104a566cu, 0.5f);
    detail::writeGuest<f32>(0x104a56a4u, 1.0f);
    detail::writeGuest<f32>(0x104a5698u, 1.0f);
    detail::writeGuest<f32>(0x104a56a0u, 0.0f);
    detail::writeGuest<f32>(0x104a56b8u, 0.0f);
    detail::writeGuest<f32>(0x104a569cu, 0.0f);
    detail::writeGuest<f32>(0x104a56c8u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x56c8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a56f8u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x56f8u);
    detail::writeGuest<f32>(0x104a5668u, 0.5f);
    detail::writeGuest<f32>(0x104a5744u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5750u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5758u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x5758u);
    detail::writeGuest<f32>(0x104a5734u, 0.5f);
    detail::writeGuest<f32>(0x104a5770u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5728u, 1.0f);
    detail::writeGuest<f32>(0x104a572cu, 0.0f);
    detail::writeGuest<f32>(0x104a5730u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a576cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5768u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a574cu, 1.0f);
    detail::writeGuest<f32>(0x104a5748u, 0.0f);
    detail::writeGuest<f32>(0x104a5754u, 0.5f);
    detail::writeGuest<f32>(0x104a5714u, 0.5f);
    detail::writeGuest<f32>(0x104a5708u, 1.0f);
    detail::writeGuest<f32>(0x104a570cu, 1.0f);
    detail::writeGuest<f32>(0x104a5710u, 0.0f);
    detail::writeGuest<f32>(0x104a5740u, 1.0f);
    detail::writeGuest<f32>(0x104a573cu, 1.0f);
    detail::writeGuest<f32>(0x104a5738u, 0.0f);
    detail::writeGuest<f32>(0x104a5724u, 1.0f);
    detail::writeGuest<f32>(0x104a5718u, 1.0f);
    detail::writeGuest<f32>(0x104a5720u, 1.0f);
    detail::writeGuest<f32>(0x104a571cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021791c8, &action_helper_021791c8);

bool action_helper_0217a388(void* self, void* heap) {
    return botw::abi::call<bool>(0x02175f90u, self, heap);
}
BOTW_EXPORT(0x0217a388, &action_helper_0217a388);

ksys::act::ai::ActionBase* action_helper_0217a38c(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    u32 res_1 = botw::abi::call<u32>(0x02176838u, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x84);
    u32 val_3 = detail::readField<u32>(param_p0, 0x80);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
    f32 fval_6 = static_cast<f32>(static_cast<f64>(fval_4) * static_cast<f64>(0.017453292f));
    f32 fval_7 = detail::readField<f32>(param_p0, 0x48);
    if (!((static_cast<s32>(val_5) == 0))) {
        f32 fval_8 = static_cast<f32>(static_cast<f64>(fval_7) + static_cast<f64>(fval_6));
        detail::writeField<f32>(param_p0, 0x88, fval_8);
    } else {
        f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_7) - static_cast<f64>(fval_6));
        detail::writeField<f32>(param_p0, 0x88, fval_9);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x0217a38c, &action_helper_0217a38c);

ksys::act::ai::ActionBase* action_helper_0217a62c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104880b0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x104880b0u, 0x1u);
        detail::writeGuest<u32>(0x104880b4u, 0x100369a8u);
    }
    if (!((param_u1 == 0x104880b4u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487eb8u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487eb8u, 0x1u);
            detail::writeGuest<u32>(0x10487ebcu, 0x10036998u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10487ebcu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x10036988u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10030000u + 0x6978u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0217a62c, &action_helper_0217a62c);

ksys::act::ai::ActionBase* action_helper_0217ca48(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a57f4u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x57f4u);
    detail::writeGuest<f32>(0x104a57e8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a57f0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a57e4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a57ecu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5814u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x5814u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a57f1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5804u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5804u);
    detail::writeGuest<f32>(0x104a5830u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5840u, 1.0f);
    detail::writeGuest<f32>(0x104a5868u, 0.0f);
    detail::writeGuest<f32>(0x104a5864u, 1.0f);
    detail::writeGuest<f32>(0x104a5850u, 0.5f);
    detail::writeGuest<u32>(0x104a57e0u, 0x0u);
    detail::writeGuest<f32>(0x104a586cu, 0.0f);
    detail::writeGuest<f32>(0x104a5870u, 0.5f);
    detail::writeGuest<f32>(0x104a5894u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x5894u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5844u, 1.0f);
    detail::writeGuest<f32>(0x104a583cu, 1.0f);
    detail::writeGuest<f32>(0x104a58a4u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x58a4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5878u, 1.0f);
    detail::writeGuest<f32>(0x104a587cu, 0.0f);
    detail::writeGuest<f32>(0x104a5848u, 1.0f);
    detail::writeGuest<f32>(0x104a584cu, 1.0f);
    detail::writeGuest<f32>(0x104a5834u, 1.0f);
    detail::writeGuest<f32>(0x104a5838u, 1.0f);
    detail::writeGuest<f32>(0x104a582cu, 0.5f);
    detail::writeGuest<f32>(0x104a5880u, 1.0f);
    detail::writeGuest<f32>(0x104a5828u, 0.5f);
    detail::writeGuest<f32>(0x104a5860u, 1.0f);
    detail::writeGuest<f32>(0x104a5854u, 1.0f);
    detail::writeGuest<f32>(0x104a585cu, 0.0f);
    detail::writeGuest<f32>(0x104a5874u, 0.0f);
    detail::writeGuest<f32>(0x104a5858u, 0.0f);
    detail::writeGuest<f32>(0x104a5884u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x5884u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a58b4u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x58b4u);
    detail::writeGuest<f32>(0x104a5824u, 0.5f);
    detail::writeGuest<f32>(0x104a5900u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a590cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5914u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x5914u);
    detail::writeGuest<f32>(0x104a58f0u, 0.5f);
    detail::writeGuest<f32>(0x104a592cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a58e4u, 1.0f);
    detail::writeGuest<f32>(0x104a58e8u, 0.0f);
    detail::writeGuest<f32>(0x104a58ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5928u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5924u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a5908u, 1.0f);
    detail::writeGuest<f32>(0x104a5904u, 0.0f);
    detail::writeGuest<f32>(0x104a5910u, 0.5f);
    detail::writeGuest<f32>(0x104a58d0u, 0.5f);
    detail::writeGuest<f32>(0x104a58c4u, 1.0f);
    detail::writeGuest<f32>(0x104a58c8u, 1.0f);
    detail::writeGuest<f32>(0x104a58ccu, 0.0f);
    detail::writeGuest<f32>(0x104a58fcu, 1.0f);
    detail::writeGuest<f32>(0x104a58f8u, 1.0f);
    detail::writeGuest<f32>(0x104a58f4u, 0.0f);
    detail::writeGuest<f32>(0x104a58e0u, 1.0f);
    detail::writeGuest<f32>(0x104a58d4u, 1.0f);
    detail::writeGuest<f32>(0x104a58dcu, 1.0f);
    detail::writeGuest<f32>(0x104a58d8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0217ca48, &action_helper_0217ca48);

ksys::act::ai::ActionBase* action_helper_0217f610(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a5974u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x5974u);
    detail::writeGuest<f32>(0x104a5968u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a5970u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a5964u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a596cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5994u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x5994u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a5971u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5984u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5984u);
    detail::writeGuest<f32>(0x104a59b0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a59c0u, 1.0f);
    detail::writeGuest<f32>(0x104a59e8u, 0.0f);
    detail::writeGuest<f32>(0x104a59e4u, 1.0f);
    detail::writeGuest<f32>(0x104a59d0u, 0.5f);
    detail::writeGuest<u32>(0x104a5960u, 0x0u);
    detail::writeGuest<f32>(0x104a59ecu, 0.0f);
    detail::writeGuest<f32>(0x104a59f0u, 0.5f);
    detail::writeGuest<f32>(0x104a5a14u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x5a14u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a59c4u, 1.0f);
    detail::writeGuest<f32>(0x104a59bcu, 1.0f);
    detail::writeGuest<f32>(0x104a5a24u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x5a24u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a59f8u, 1.0f);
    detail::writeGuest<f32>(0x104a59fcu, 0.0f);
    detail::writeGuest<f32>(0x104a59c8u, 1.0f);
    detail::writeGuest<f32>(0x104a59ccu, 1.0f);
    detail::writeGuest<f32>(0x104a59b4u, 1.0f);
    detail::writeGuest<f32>(0x104a59b8u, 1.0f);
    detail::writeGuest<f32>(0x104a59acu, 0.5f);
    detail::writeGuest<f32>(0x104a5a00u, 1.0f);
    detail::writeGuest<f32>(0x104a59a8u, 0.5f);
    detail::writeGuest<f32>(0x104a59e0u, 1.0f);
    detail::writeGuest<f32>(0x104a59d4u, 1.0f);
    detail::writeGuest<f32>(0x104a59dcu, 0.0f);
    detail::writeGuest<f32>(0x104a59f4u, 0.0f);
    detail::writeGuest<f32>(0x104a59d8u, 0.0f);
    detail::writeGuest<f32>(0x104a5a04u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x5a04u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a5a34u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x5a34u);
    detail::writeGuest<f32>(0x104a59a4u, 0.5f);
    detail::writeGuest<f32>(0x104a5a80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5a8cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5a94u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x5a94u);
    detail::writeGuest<f32>(0x104a5a70u, 0.5f);
    detail::writeGuest<f32>(0x104a5aacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5a64u, 1.0f);
    detail::writeGuest<f32>(0x104a5a68u, 0.0f);
    detail::writeGuest<f32>(0x104a5a6cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5aa8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5aa4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a5a88u, 1.0f);
    detail::writeGuest<f32>(0x104a5a84u, 0.0f);
    detail::writeGuest<f32>(0x104a5a90u, 0.5f);
    detail::writeGuest<f32>(0x104a5a50u, 0.5f);
    detail::writeGuest<f32>(0x104a5a44u, 1.0f);
    detail::writeGuest<f32>(0x104a5a48u, 1.0f);
    detail::writeGuest<f32>(0x104a5a4cu, 0.0f);
    detail::writeGuest<f32>(0x104a5a7cu, 1.0f);
    detail::writeGuest<f32>(0x104a5a78u, 1.0f);
    detail::writeGuest<f32>(0x104a5a74u, 0.0f);
    detail::writeGuest<f32>(0x104a5a60u, 1.0f);
    detail::writeGuest<f32>(0x104a5a54u, 1.0f);
    detail::writeGuest<f32>(0x104a5a5cu, 1.0f);
    detail::writeGuest<f32>(0x104a5a58u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0217f610, &action_helper_0217f610);

ksys::act::ai::ActionBase* action_helper_021807e4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a5ac4u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x5ac4u);
    detail::writeGuest<f32>(0x104a5ab8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a5ac0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a5ab4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a5abcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5ae4u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x5ae4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a5ac1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5ad4u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5ad4u);
    detail::writeGuest<f32>(0x104a5b00u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5b10u, 1.0f);
    detail::writeGuest<f32>(0x104a5b38u, 0.0f);
    detail::writeGuest<f32>(0x104a5b34u, 1.0f);
    detail::writeGuest<f32>(0x104a5b20u, 0.5f);
    detail::writeGuest<u32>(0x104a5ab0u, 0x0u);
    detail::writeGuest<f32>(0x104a5b3cu, 0.0f);
    detail::writeGuest<f32>(0x104a5b40u, 0.5f);
    detail::writeGuest<f32>(0x104a5b64u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x5b64u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5b14u, 1.0f);
    detail::writeGuest<f32>(0x104a5b0cu, 1.0f);
    detail::writeGuest<f32>(0x104a5b74u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x5b74u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5b48u, 1.0f);
    detail::writeGuest<f32>(0x104a5b4cu, 0.0f);
    detail::writeGuest<f32>(0x104a5b18u, 1.0f);
    detail::writeGuest<f32>(0x104a5b1cu, 1.0f);
    detail::writeGuest<f32>(0x104a5b04u, 1.0f);
    detail::writeGuest<f32>(0x104a5b08u, 1.0f);
    detail::writeGuest<f32>(0x104a5afcu, 0.5f);
    detail::writeGuest<f32>(0x104a5b50u, 1.0f);
    detail::writeGuest<f32>(0x104a5af8u, 0.5f);
    detail::writeGuest<f32>(0x104a5b30u, 1.0f);
    detail::writeGuest<f32>(0x104a5b24u, 1.0f);
    detail::writeGuest<f32>(0x104a5b2cu, 0.0f);
    detail::writeGuest<f32>(0x104a5b44u, 0.0f);
    detail::writeGuest<f32>(0x104a5b28u, 0.0f);
    detail::writeGuest<f32>(0x104a5b54u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x5b54u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a5b84u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x5b84u);
    detail::writeGuest<f32>(0x104a5af4u, 0.5f);
    detail::writeGuest<f32>(0x104a5bd0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5bdcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5be4u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x5be4u);
    detail::writeGuest<f32>(0x104a5bc0u, 0.5f);
    detail::writeGuest<f32>(0x104a5bfcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5bb4u, 1.0f);
    detail::writeGuest<f32>(0x104a5bb8u, 0.0f);
    detail::writeGuest<f32>(0x104a5bbcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5bf8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5bf4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a5bd8u, 1.0f);
    detail::writeGuest<f32>(0x104a5bd4u, 0.0f);
    detail::writeGuest<f32>(0x104a5be0u, 0.5f);
    detail::writeGuest<f32>(0x104a5ba0u, 0.5f);
    detail::writeGuest<f32>(0x104a5b94u, 1.0f);
    detail::writeGuest<f32>(0x104a5b98u, 1.0f);
    detail::writeGuest<f32>(0x104a5b9cu, 0.0f);
    detail::writeGuest<f32>(0x104a5bccu, 1.0f);
    detail::writeGuest<f32>(0x104a5bc8u, 1.0f);
    detail::writeGuest<f32>(0x104a5bc4u, 0.0f);
    detail::writeGuest<f32>(0x104a5bb0u, 1.0f);
    detail::writeGuest<f32>(0x104a5ba4u, 1.0f);
    detail::writeGuest<f32>(0x104a5bacu, 1.0f);
    detail::writeGuest<f32>(0x104a5ba8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021807e4, &action_helper_021807e4);

ksys::act::ai::ActionBase* action_helper_0218158c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a5c38u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x5c38u);
    detail::writeGuest<f32>(0x104a5c2cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a5c34u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a5c28u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a5c30u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5c58u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x5c58u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a5c35u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5c48u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5c48u);
    detail::writeGuest<f32>(0x104a5c74u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5c84u, 1.0f);
    detail::writeGuest<f32>(0x104a5cacu, 0.0f);
    detail::writeGuest<f32>(0x104a5ca8u, 1.0f);
    detail::writeGuest<f32>(0x104a5c94u, 0.5f);
    detail::writeGuest<u32>(0x104a5c24u, 0x0u);
    detail::writeGuest<f32>(0x104a5cb0u, 0.0f);
    detail::writeGuest<f32>(0x104a5cb4u, 0.5f);
    detail::writeGuest<f32>(0x104a5cd8u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x5cd8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5c88u, 1.0f);
    detail::writeGuest<f32>(0x104a5c80u, 1.0f);
    detail::writeGuest<f32>(0x104a5ce8u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x5ce8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5cbcu, 1.0f);
    detail::writeGuest<f32>(0x104a5cc0u, 0.0f);
    detail::writeGuest<f32>(0x104a5c8cu, 1.0f);
    detail::writeGuest<f32>(0x104a5c90u, 1.0f);
    detail::writeGuest<f32>(0x104a5c78u, 1.0f);
    detail::writeGuest<f32>(0x104a5c7cu, 1.0f);
    detail::writeGuest<f32>(0x104a5c70u, 0.5f);
    detail::writeGuest<f32>(0x104a5cc4u, 1.0f);
    detail::writeGuest<f32>(0x104a5c6cu, 0.5f);
    detail::writeGuest<f32>(0x104a5ca4u, 1.0f);
    detail::writeGuest<f32>(0x104a5c98u, 1.0f);
    detail::writeGuest<f32>(0x104a5ca0u, 0.0f);
    detail::writeGuest<f32>(0x104a5cb8u, 0.0f);
    detail::writeGuest<f32>(0x104a5c9cu, 0.0f);
    detail::writeGuest<f32>(0x104a5cc8u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x5cc8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a5cf8u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x5cf8u);
    detail::writeGuest<f32>(0x104a5c68u, 0.5f);
    detail::writeGuest<f32>(0x104a5d44u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5d50u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5d58u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x5d58u);
    detail::writeGuest<f32>(0x104a5d34u, 0.5f);
    detail::writeGuest<f32>(0x104a5d70u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5d28u, 1.0f);
    detail::writeGuest<f32>(0x104a5d2cu, 0.0f);
    detail::writeGuest<f32>(0x104a5d30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5d6cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5d68u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a5d4cu, 1.0f);
    detail::writeGuest<f32>(0x104a5d48u, 0.0f);
    detail::writeGuest<f32>(0x104a5d54u, 0.5f);
    detail::writeGuest<f32>(0x104a5d14u, 0.5f);
    detail::writeGuest<f32>(0x104a5d08u, 1.0f);
    detail::writeGuest<f32>(0x104a5d0cu, 1.0f);
    detail::writeGuest<f32>(0x104a5d10u, 0.0f);
    detail::writeGuest<f32>(0x104a5d40u, 1.0f);
    detail::writeGuest<f32>(0x104a5d3cu, 1.0f);
    detail::writeGuest<f32>(0x104a5d38u, 0.0f);
    detail::writeGuest<f32>(0x104a5d24u, 1.0f);
    detail::writeGuest<f32>(0x104a5d18u, 1.0f);
    detail::writeGuest<f32>(0x104a5d20u, 1.0f);
    detail::writeGuest<f32>(0x104a5d1cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0218158c, &action_helper_0218158c);

ksys::act::ai::ActionBase* action_helper_02183390(u32 param_u0, u32 param_u1) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x020de8ccu, val_1, param_u1);
}
BOTW_EXPORT(0x02183390, &action_helper_02183390);

ksys::act::ai::ActionBase* action_helper_02184720(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a5dd0u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x5dd0u);
    detail::writeGuest<f32>(0x104a5dc4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a5dccu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a5dc0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a5dc8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5df0u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x5df0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a5dcdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5de0u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5de0u);
    detail::writeGuest<f32>(0x104a5e0cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5e1cu, 1.0f);
    detail::writeGuest<f32>(0x104a5e44u, 0.0f);
    detail::writeGuest<f32>(0x104a5e40u, 1.0f);
    detail::writeGuest<f32>(0x104a5e2cu, 0.5f);
    detail::writeGuest<u32>(0x104a5dbcu, 0x0u);
    detail::writeGuest<f32>(0x104a5e48u, 0.0f);
    detail::writeGuest<f32>(0x104a5e4cu, 0.5f);
    detail::writeGuest<f32>(0x104a5e70u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x5e70u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5e20u, 1.0f);
    detail::writeGuest<f32>(0x104a5e18u, 1.0f);
    detail::writeGuest<f32>(0x104a5e80u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x5e80u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5e54u, 1.0f);
    detail::writeGuest<f32>(0x104a5e58u, 0.0f);
    detail::writeGuest<f32>(0x104a5e24u, 1.0f);
    detail::writeGuest<f32>(0x104a5e28u, 1.0f);
    detail::writeGuest<f32>(0x104a5e10u, 1.0f);
    detail::writeGuest<f32>(0x104a5e14u, 1.0f);
    detail::writeGuest<f32>(0x104a5e08u, 0.5f);
    detail::writeGuest<f32>(0x104a5e5cu, 1.0f);
    detail::writeGuest<f32>(0x104a5e04u, 0.5f);
    detail::writeGuest<f32>(0x104a5e3cu, 1.0f);
    detail::writeGuest<f32>(0x104a5e30u, 1.0f);
    detail::writeGuest<f32>(0x104a5e38u, 0.0f);
    detail::writeGuest<f32>(0x104a5e50u, 0.0f);
    detail::writeGuest<f32>(0x104a5e34u, 0.0f);
    detail::writeGuest<f32>(0x104a5e60u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x5e60u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a5e90u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x5e90u);
    detail::writeGuest<f32>(0x104a5e00u, 0.5f);
    detail::writeGuest<f32>(0x104a5edcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5ee8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5ef0u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x5ef0u);
    detail::writeGuest<f32>(0x104a5eccu, 0.5f);
    detail::writeGuest<f32>(0x104a5f08u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5ec0u, 1.0f);
    detail::writeGuest<f32>(0x104a5ec4u, 0.0f);
    detail::writeGuest<f32>(0x104a5ec8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a5f04u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a5f00u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a5ee4u, 1.0f);
    detail::writeGuest<f32>(0x104a5ee0u, 0.0f);
    detail::writeGuest<f32>(0x104a5eecu, 0.5f);
    detail::writeGuest<f32>(0x104a5eacu, 0.5f);
    detail::writeGuest<f32>(0x104a5ea0u, 1.0f);
    detail::writeGuest<f32>(0x104a5ea4u, 1.0f);
    detail::writeGuest<f32>(0x104a5ea8u, 0.0f);
    detail::writeGuest<f32>(0x104a5ed8u, 1.0f);
    detail::writeGuest<f32>(0x104a5ed4u, 1.0f);
    detail::writeGuest<f32>(0x104a5ed0u, 0.0f);
    detail::writeGuest<f32>(0x104a5ebcu, 1.0f);
    detail::writeGuest<f32>(0x104a5eb0u, 1.0f);
    detail::writeGuest<f32>(0x104a5eb8u, 1.0f);
    detail::writeGuest<f32>(0x104a5eb4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02184720, &action_helper_02184720);

ksys::act::ai::ActionBase* action_helper_021871f0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a5f50u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x5f50u);
    detail::writeGuest<f32>(0x104a5f44u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a5f4cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a5f40u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a5f48u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5f70u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x5f70u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a5f4du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a5f60u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x5f60u);
    detail::writeGuest<f32>(0x104a5f8cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a5f9cu, 1.0f);
    detail::writeGuest<f32>(0x104a5fc4u, 0.0f);
    detail::writeGuest<f32>(0x104a5fc0u, 1.0f);
    detail::writeGuest<f32>(0x104a5facu, 0.5f);
    detail::writeGuest<u32>(0x104a5f3cu, 0x0u);
    detail::writeGuest<f32>(0x104a5fc8u, 0.0f);
    detail::writeGuest<f32>(0x104a5fccu, 0.5f);
    detail::writeGuest<f32>(0x104a5ff0u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x5ff0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5fa0u, 1.0f);
    detail::writeGuest<f32>(0x104a5f98u, 1.0f);
    detail::writeGuest<f32>(0x104a6000u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x6000u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a5fd4u, 1.0f);
    detail::writeGuest<f32>(0x104a5fd8u, 0.0f);
    detail::writeGuest<f32>(0x104a5fa4u, 1.0f);
    detail::writeGuest<f32>(0x104a5fa8u, 1.0f);
    detail::writeGuest<f32>(0x104a5f90u, 1.0f);
    detail::writeGuest<f32>(0x104a5f94u, 1.0f);
    detail::writeGuest<f32>(0x104a5f88u, 0.5f);
    detail::writeGuest<f32>(0x104a5fdcu, 1.0f);
    detail::writeGuest<f32>(0x104a5f84u, 0.5f);
    detail::writeGuest<f32>(0x104a5fbcu, 1.0f);
    detail::writeGuest<f32>(0x104a5fb0u, 1.0f);
    detail::writeGuest<f32>(0x104a5fb8u, 0.0f);
    detail::writeGuest<f32>(0x104a5fd0u, 0.0f);
    detail::writeGuest<f32>(0x104a5fb4u, 0.0f);
    detail::writeGuest<f32>(0x104a5fe0u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x5fe0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a6010u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x6010u);
    detail::writeGuest<f32>(0x104a5f80u, 0.5f);
    detail::writeGuest<f32>(0x104a605cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6068u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6070u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x6070u);
    detail::writeGuest<f32>(0x104a604cu, 0.5f);
    detail::writeGuest<f32>(0x104a6088u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6040u, 1.0f);
    detail::writeGuest<f32>(0x104a6044u, 0.0f);
    detail::writeGuest<f32>(0x104a6048u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a6084u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6080u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a6064u, 1.0f);
    detail::writeGuest<f32>(0x104a6060u, 0.0f);
    detail::writeGuest<f32>(0x104a606cu, 0.5f);
    detail::writeGuest<f32>(0x104a602cu, 0.5f);
    detail::writeGuest<f32>(0x104a6020u, 1.0f);
    detail::writeGuest<f32>(0x104a6024u, 1.0f);
    detail::writeGuest<f32>(0x104a6028u, 0.0f);
    detail::writeGuest<f32>(0x104a6058u, 1.0f);
    detail::writeGuest<f32>(0x104a6054u, 1.0f);
    detail::writeGuest<f32>(0x104a6050u, 0.0f);
    detail::writeGuest<f32>(0x104a603cu, 1.0f);
    detail::writeGuest<f32>(0x104a6030u, 1.0f);
    detail::writeGuest<f32>(0x104a6038u, 1.0f);
    detail::writeGuest<f32>(0x104a6034u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021871f0, &action_helper_021871f0);

ksys::act::ai::ActionBase* action_helper_02187bc8(u32 param_u0, u32 param_u1) {
    u32 val_1 = (param_u0 + 0xacu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b38a6cu, val_1, param_u1, 0x1u);
}
BOTW_EXPORT(0x02187bc8, &action_helper_02187bc8);

ksys::act::ai::ActionBase* action_helper_0218aa94(void* param_p0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x1c0u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(param_p0, 0x80);
    if (!((static_cast<s32>(static_cast<u32>(flag_1)) == 0))) {
        u32 val_2 = detail::readField<u32>(param_p0, 0x0);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
        f32 ps0_4 = detail::readField<f32>(param_p0, 0x74);
        f32 ps1_5 = detail::readField<f32>(param_p0, 0x78);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_3);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
        u32 val_7 = detail::readField<u32>(param_p0, 0x40);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_6);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_9);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xb8);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, val_10);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xbc);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, val_12);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xb4);
        detail::writeField<f32>(param_p0, 0x60, fval_11);
        detail::writeField<f32>(param_p0, 0x5c, fval_14);
        detail::writeField<f32>(param_p0, 0x64, fval_13);
        f32 ps0_15 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
        f32 ps1_16 = detail::readField<f32>(detail::globalPtr(val_7), 0x4);
        u32 val_17 = detail::readField<u32>(param_p0, 0x34);
        f32 ps0_18 = static_cast<f32>(static_cast<f64>(ps0_15) - static_cast<f64>(ps0_4));
        f32 ps1_19 = static_cast<f32>(static_cast<f64>(ps1_16) - static_cast<f64>(ps1_5));
        f32 fval_20 = detail::readField<f32>(param_p0, 0x7c);
        detail::writeField<f32>(stack_buf.ptr(), 0x60, ps0_18);
        detail::writeField<f32>(stack_buf.ptr(), 0x64, ps1_19);
        u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x64);
        f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_7), 0x8);
        u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x60);
        f32 fval_24 = static_cast<f32>(static_cast<f64>(fval_22) - static_cast<f64>(fval_20));
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_21);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_23);
        detail::writeField<f32>(stack_buf.ptr(), 0x68, fval_24);
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x68);
        f32 ps0_26 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 ps1_27 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_25);
        f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 ps0_30 = static_cast<f32>(static_cast<f64>(ps0_26) * static_cast<f64>(fval_28));
        f32 ps1_31 = static_cast<f32>(static_cast<f64>(ps1_27) * static_cast<f64>(fval_28));
        detail::writeField<f32>(stack_buf.ptr(), 0x6c, ps0_30);
        detail::writeField<f32>(stack_buf.ptr(), 0x70, ps1_31);
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
        f32 fval_33 = static_cast<f32>(static_cast<f64>(fval_29) * static_cast<f64>(fval_28));
        u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_32);
        detail::writeField<f32>(stack_buf.ptr(), 0x74, fval_33);
        u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x74);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_34);
        f32 ps0_36 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        f32 ps1_37 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_35);
        f32 ps0_38 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
        f32 ps1_39 = detail::readField<f32>(detail::globalPtr(val_7), 0x4);
        f32 ps0_40 = static_cast<f32>(static_cast<f64>(ps0_38) + static_cast<f64>(ps0_36));
        f32 ps1_41 = static_cast<f32>(static_cast<f64>(ps1_39) + static_cast<f64>(ps1_37));
        f32 ps0_42 = detail::readField<f32>(param_p0, 0x5c);
        f32 ps1_43 = detail::readField<f32>(param_p0, 0x60);
        detail::writeField<f32>(stack_buf.ptr(), 0x78, ps0_40);
        detail::writeField<f32>(stack_buf.ptr(), 0x7c, ps1_41);
        f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_7), 0x8);
        u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x78);
        f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
        f32 fval_48 = static_cast<f32>(static_cast<f64>(fval_44) + static_cast<f64>(fval_46));
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_45);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_47);
        f32 ps0_49 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 ps1_50 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x80, fval_48);
        u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x80);
        f32 ps0_52 = static_cast<f32>(static_cast<f64>(ps0_49) - static_cast<f64>(ps0_42));
        f32 ps1_53 = static_cast<f32>(static_cast<f64>(ps1_50) - static_cast<f64>(ps1_43));
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_51);
        f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0x84, ps0_52);
        detail::writeField<f32>(stack_buf.ptr(), 0x88, ps1_53);
        f32 fval_55 = static_cast<f32>(static_cast<f64>(fval_54) - static_cast<f64>(fval_13));
        u32 val_56 = detail::readField<u32>(stack_buf.ptr(), 0x84);
        detail::writeField<f32>(stack_buf.ptr(), 0x8c, fval_55);
        u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x8c);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_57);
        f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        u32 val_59 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        f32 fval_60 = static_cast<f32>(static_cast<f64>(fval_58) * static_cast<f64>(fval_58));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_56);
        f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_62 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_61), static_cast<f64>(fval_61), static_cast<f64>(fval_60)));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_59);
        f32 mfv_64 = 0.0f;
        if (static_cast<f64>(fval_62) > static_cast<f64>(0.0f)) {
            f64 dval_66 = (1.0 / std::sqrt(static_cast<f64>(fval_62)));
            f32 fval_67 = static_cast<f32>(dval_66 * dval_66);
            f32 fval_68 = static_cast<f32>(dval_66 * static_cast<f64>(0.5f));
            f32 fval_69 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_67), static_cast<f64>(fval_62), -(static_cast<f64>(3.0f))));
            f32 fval_70 = static_cast<f32>(static_cast<f64>(fval_69) * static_cast<f64>(fval_68));
            f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_73 = static_cast<f32>(static_cast<f64>(fval_71) * static_cast<f64>(fval_71));
            f32 fval_74 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_72), static_cast<f64>(fval_72), static_cast<f64>(fval_73)));
            f32 fval_75 = static_cast<f32>(static_cast<f64>(fval_70) * static_cast<f64>(fval_62));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            if (!(!((static_cast<f64>(fval_74) > static_cast<f64>(0.0f))))) {
                f64 dval_78 = (1.0 / std::sqrt(static_cast<f64>(fval_74)));
                f32 fval_79 = static_cast<f32>(dval_78 * dval_78);
                f32 fval_80 = static_cast<f32>(dval_78 * static_cast<f64>(0.5f));
                f32 fval_81 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_79), static_cast<f64>(fval_74),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_82 =
                    static_cast<f32>(static_cast<f64>(fval_81) * static_cast<f64>(fval_80));
                f32 fval_83 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 ps0_84 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_85 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_86 =
                    static_cast<f32>(static_cast<f64>(fval_83) * static_cast<f64>(fval_82));
                f32 ps0_87 = static_cast<f32>(static_cast<f64>(ps0_84) * static_cast<f64>(fval_82));
                f32 ps1_88 = static_cast<f32>(static_cast<f64>(ps1_85) * static_cast<f64>(fval_82));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_86);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_87);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_88);
            }
            mfv_64 = fval_75;
        } else {
            f32 fval_89 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_62));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            if (!(!((static_cast<f64>(fval_62) > static_cast<f64>(0.0f))))) {
                f64 dval_92 = (1.0 / std::sqrt(static_cast<f64>(fval_62)));
                f32 fval_93 = static_cast<f32>(dval_92 * dval_92);
                f32 fval_94 = static_cast<f32>(dval_92 * static_cast<f64>(0.5f));
                f32 fval_95 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_93), static_cast<f64>(fval_62),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_96 =
                    static_cast<f32>(static_cast<f64>(fval_95) * static_cast<f64>(fval_94));
                f32 fval_97 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 ps0_98 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_99 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_100 =
                    static_cast<f32>(static_cast<f64>(fval_97) * static_cast<f64>(fval_96));
                f32 ps0_101 =
                    static_cast<f32>(static_cast<f64>(ps0_98) * static_cast<f64>(fval_96));
                f32 ps1_102 =
                    static_cast<f32>(static_cast<f64>(ps1_99) * static_cast<f64>(fval_96));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_100);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_101);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_102);
            }
            mfv_64 = fval_89;
        }
        u32 val_103 = detail::readField<u32>(param_p0, 0x2c);
        f32 fval_104 = detail::readField<f32>(detail::globalPtr(val_103), 0x0);
        if (!((static_cast<f64>(mfv_64) < static_cast<f64>(fval_104)))) {
            u32 val_105 = detail::readField<u32>(param_p0, 0x64);
            u32 val_106 = detail::readField<u32>(param_p0, 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0xd4, val_105);
            u32 val_107 = detail::readField<u32>(param_p0, 0x60);
            u32 val_108 = detail::readField<u32>(param_p0, 0x5c);
            detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_107);
            detail::writeField<u32>(stack_buf.ptr(), 0xcc, val_108);
            f32 ps0_109 = detail::readField<f32>(detail::globalPtr(val_106), 0x0);
            f32 ps1_110 = detail::readField<f32>(detail::globalPtr(val_106), 0x4);
            f32 ps0_111 = detail::readField<f32>(stack_buf.ptr(), 0x54);
            f32 ps1_112 = detail::readField<f32>(stack_buf.ptr(), 0x58);
            f32 fval_113 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
            f32 ps0_114 = static_cast<f32>(static_cast<f64>(ps0_109) + static_cast<f64>(ps0_111));
            f32 ps1_115 = static_cast<f32>(static_cast<f64>(ps1_110) + static_cast<f64>(ps1_112));
            detail::writeField<f32>(stack_buf.ptr(), 0x90, ps0_114);
            detail::writeField<f32>(stack_buf.ptr(), 0x94, ps1_115);
            u32 val_116 = detail::readField<u32>(stack_buf.ptr(), 0x94);
            f32 fval_117 = detail::readField<f32>(detail::globalPtr(val_106), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0xdc, val_116);
            f32 fval_118 =
                static_cast<f32>(static_cast<f64>(fval_117) + static_cast<f64>(fval_113));
            u32 val_119 = detail::readField<u32>(stack_buf.ptr(), 0x90);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, 0xfu);
            detail::writeField<f32>(stack_buf.ptr(), 0x98, fval_118);
            u32 val_120 = detail::readField<u32>(stack_buf.ptr(), 0x98);
            detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_119);
            detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_120);
            botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0xe4), 0x0u,
                                  detail::addOffset(stack_buf.ptr(), 0x38));
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xfu);
            botw::abi::call<void>(0x034c9d94u, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0x3c));
            detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x4u);
            botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0x40));
            detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
            botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0x44));
            detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x8u);
            botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0x48));
            detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x9u);
            botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0x4c));
            detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x2u);
            botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0x50));
            f32 fval_128 = detail::readField<f32>(stack_buf.ptr(), 0xd4);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
            f32 ps0_129 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 ps1_130 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 ps0_131 = detail::readField<f32>(stack_buf.ptr(), 0xcc);
            f32 ps1_132 = detail::readField<f32>(stack_buf.ptr(), 0xd0);
            detail::writeField<f32>(stack_buf.ptr(), 0xa4, fval_128);
            u32 val_133 = detail::readField<u32>(stack_buf.ptr(), 0xa4);
            f32 ps0_134 = static_cast<f32>(static_cast<f64>(ps0_131) + static_cast<f64>(ps0_129));
            f32 ps1_135 = static_cast<f32>(static_cast<f64>(ps1_132) + static_cast<f64>(ps1_130));
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x9c, ps0_134);
            detail::writeField<f32>(stack_buf.ptr(), 0xa0, ps1_135);
            u32 val_136 = detail::readField<u32>(stack_buf.ptr(), 0xa0);
            u32 val_137 = detail::readField<u32>(stack_buf.ptr(), 0x9c);
            detail::writeField<u32>(stack_buf.ptr(), 0xc4, val_136);
            detail::writeField<u32>(stack_buf.ptr(), 0xc8, val_133);
            detail::writeField<u32>(stack_buf.ptr(), 0xc0, val_137);
            botw::abi::call<void>(0x034c9dbcu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0xc0));
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
            f32 ps0_139 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 ps1_140 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_141 = detail::readField<f32>(stack_buf.ptr(), 0xe0);
            f32 ps0_142 = detail::readField<f32>(stack_buf.ptr(), 0xd8);
            f32 ps1_143 = detail::readField<f32>(stack_buf.ptr(), 0xdc);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
            f32 ps0_144 = static_cast<f32>(static_cast<f64>(ps0_142) + static_cast<f64>(ps0_139));
            f32 ps1_145 = static_cast<f32>(static_cast<f64>(ps1_143) + static_cast<f64>(ps1_140));
            detail::writeField<f32>(stack_buf.ptr(), 0xb0, fval_141);
            u32 val_146 = detail::readField<u32>(stack_buf.ptr(), 0xb0);
            detail::writeField<f32>(stack_buf.ptr(), 0xa8, ps0_144);
            detail::writeField<f32>(stack_buf.ptr(), 0xac, ps1_145);
            u32 val_147 = detail::readField<u32>(stack_buf.ptr(), 0xa8);
            u32 val_148 = detail::readField<u32>(stack_buf.ptr(), 0xac);
            detail::writeField<u32>(stack_buf.ptr(), 0xc0, val_147);
            detail::writeField<u32>(stack_buf.ptr(), 0xc8, val_146);
            detail::writeField<u32>(stack_buf.ptr(), 0xc4, val_148);
            botw::abi::call<void>(0x034c9dd8u, detail::addOffset(stack_buf.ptr(), 0xe4),
                                  detail::addOffset(stack_buf.ptr(), 0xc0));
            u32 res_150 =
                botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0xe4), 0x0u);
            if (!((static_cast<s32>(res_150) == 0))) {
                detail::writeField<u8>(param_p0, 0x80, static_cast<u8>(0x0u));
            }
            botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0xe4), 0x2u);
            u8 flag_152 = detail::readField<u8>(param_p0, 0x80);
            if (!((static_cast<s32>(static_cast<u32>(flag_152)) == 0))) {
                u32 val_153 = detail::readField<u32>(param_p0, 0x2c);
                f32 fval_154 = detail::readField<f32>(detail::globalPtr(val_153), 0x0);
                u32 val_155 = detail::readField<u32>(param_p0, 0x0);
                f32 fval_156 =
                    static_cast<f32>(static_cast<f64>(fval_154) * static_cast<f64>(0.75f));
                f32 fval_157 = detail::readField<f32>(detail::globalPtr(val_155), 0x274);
                f32 fval_158 = static_cast<f32>(std::fma(static_cast<f64>(fval_156),
                                                         static_cast<f64>(fval_157),
                                                         static_cast<f64>(mfv_64)));
                u32 res_159 = botw::abi::call<u32>(
                    0x0218a85cu, param_p0, detail::addOffset(stack_buf.ptr(), 0x8), fval_158, 0.0f);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_159);
            } else {
                if (static_cast<s32>(param_u1) == 0) {
                    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
                } else {
                    u32 val_160 = detail::readField<u32>(param_p0, 0x2c);
                    f32 fval_161 = detail::readField<f32>(detail::globalPtr(val_160), 0x0);
                    u32 val_162 = detail::readField<u32>(param_p0, 0x0);
                    f32 fval_163 =
                        static_cast<f32>(static_cast<f64>(fval_161) * static_cast<f64>(0.75f));
                    f32 fval_164 = detail::readField<f32>(detail::globalPtr(val_162), 0x274);
                    f32 fval_165 = static_cast<f32>(std::fma(static_cast<f64>(fval_163),
                                                             static_cast<f64>(fval_164),
                                                             static_cast<f64>(mfv_64)));
                    u32 res_166 = botw::abi::call<u32>(0x0218a85cu, param_p0,
                                                       detail::addOffset(stack_buf.ptr(), 0x8),
                                                       fval_165, 0.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_166);
                }
            }
        } else {
            detail::writeField<u8>(param_p0, 0x80, static_cast<u8>(0x0u));
            if (!((static_cast<s32>(param_u1) == 0))) {
                u32 val_167 = detail::readField<u32>(param_p0, 0x2c);
                f32 fval_168 = detail::readField<f32>(detail::globalPtr(val_167), 0x0);
                u32 val_169 = detail::readField<u32>(param_p0, 0x0);
                f32 fval_170 =
                    static_cast<f32>(static_cast<f64>(fval_168) * static_cast<f64>(0.75f));
                f32 fval_171 = detail::readField<f32>(detail::globalPtr(val_169), 0x274);
                f32 fval_172 = static_cast<f32>(std::fma(static_cast<f64>(fval_170),
                                                         static_cast<f64>(fval_171),
                                                         static_cast<f64>(mfv_64)));
                u32 res_173 = botw::abi::call<u32>(
                    0x0218a85cu, param_p0, detail::addOffset(stack_buf.ptr(), 0x8), fval_172, 0.0f);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_173);
            } else {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
            }
        }
    } else {
        if (static_cast<s32>(param_u1) == 0) {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        } else {
            u32 val_174 = detail::readField<u32>(param_p0, 0x0);
            f32 fval_175 = detail::readField<f32>(detail::globalPtr(val_174), 0x204);
            f32 ps0_176 = detail::readField<f32>(param_p0, 0x74);
            f32 ps1_177 = detail::readField<f32>(param_p0, 0x78);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_175);
            f32 fval_178 = detail::readField<f32>(detail::globalPtr(val_174), 0x214);
            u32 val_179 = detail::readField<u32>(param_p0, 0x40);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_178);
            u32 val_180 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            f32 fval_181 = detail::readField<f32>(detail::globalPtr(val_174), 0x224);
            detail::writeField<u32>(stack_buf.ptr(), 0xb8, val_180);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_181);
            u32 val_182 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            f32 fval_183 = detail::readField<f32>(stack_buf.ptr(), 0xb8);
            u32 val_184 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            detail::writeField<u32>(stack_buf.ptr(), 0xbc, val_182);
            f32 fval_185 = detail::readField<f32>(stack_buf.ptr(), 0xbc);
            detail::writeField<u32>(stack_buf.ptr(), 0xb4, val_184);
            f32 fval_186 = detail::readField<f32>(stack_buf.ptr(), 0xb4);
            detail::writeField<f32>(param_p0, 0x60, fval_183);
            detail::writeField<f32>(param_p0, 0x5c, fval_186);
            detail::writeField<f32>(param_p0, 0x64, fval_185);
            f32 ps0_187 = detail::readField<f32>(detail::globalPtr(val_179), 0x0);
            f32 ps1_188 = detail::readField<f32>(detail::globalPtr(val_179), 0x4);
            u32 val_189 = detail::readField<u32>(param_p0, 0x34);
            f32 ps0_190 = static_cast<f32>(static_cast<f64>(ps0_187) - static_cast<f64>(ps0_176));
            f32 ps1_191 = static_cast<f32>(static_cast<f64>(ps1_188) - static_cast<f64>(ps1_177));
            f32 fval_192 = detail::readField<f32>(param_p0, 0x7c);
            detail::writeField<f32>(stack_buf.ptr(), 0x60, ps0_190);
            detail::writeField<f32>(stack_buf.ptr(), 0x64, ps1_191);
            u32 val_193 = detail::readField<u32>(stack_buf.ptr(), 0x64);
            f32 fval_194 = detail::readField<f32>(detail::globalPtr(val_179), 0x8);
            u32 val_195 = detail::readField<u32>(stack_buf.ptr(), 0x60);
            f32 fval_196 =
                static_cast<f32>(static_cast<f64>(fval_194) - static_cast<f64>(fval_192));
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_193);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_195);
            detail::writeField<f32>(stack_buf.ptr(), 0x68, fval_196);
            u32 val_197 = detail::readField<u32>(stack_buf.ptr(), 0x68);
            f32 ps0_198 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 ps1_199 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_197);
            f32 fval_200 = detail::readField<f32>(detail::globalPtr(val_189), 0x0);
            f32 fval_201 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            f32 ps0_202 = static_cast<f32>(static_cast<f64>(ps0_198) * static_cast<f64>(fval_200));
            f32 ps1_203 = static_cast<f32>(static_cast<f64>(ps1_199) * static_cast<f64>(fval_200));
            detail::writeField<f32>(stack_buf.ptr(), 0x6c, ps0_202);
            detail::writeField<f32>(stack_buf.ptr(), 0x70, ps1_203);
            u32 val_204 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
            f32 fval_205 =
                static_cast<f32>(static_cast<f64>(fval_201) * static_cast<f64>(fval_200));
            u32 val_206 = detail::readField<u32>(stack_buf.ptr(), 0x70);
            detail::writeField<u32>(stack_buf.ptr(), 0x54, val_204);
            detail::writeField<f32>(stack_buf.ptr(), 0x74, fval_205);
            u32 val_207 = detail::readField<u32>(stack_buf.ptr(), 0x74);
            detail::writeField<u32>(stack_buf.ptr(), 0x58, val_206);
            f32 ps0_208 = detail::readField<f32>(stack_buf.ptr(), 0x54);
            f32 ps1_209 = detail::readField<f32>(stack_buf.ptr(), 0x58);
            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_207);
            f32 ps0_210 = detail::readField<f32>(detail::globalPtr(val_179), 0x0);
            f32 ps1_211 = detail::readField<f32>(detail::globalPtr(val_179), 0x4);
            f32 ps0_212 = static_cast<f32>(static_cast<f64>(ps0_210) + static_cast<f64>(ps0_208));
            f32 ps1_213 = static_cast<f32>(static_cast<f64>(ps1_211) + static_cast<f64>(ps1_209));
            f32 ps0_214 = detail::readField<f32>(param_p0, 0x5c);
            f32 ps1_215 = detail::readField<f32>(param_p0, 0x60);
            detail::writeField<f32>(stack_buf.ptr(), 0x78, ps0_212);
            detail::writeField<f32>(stack_buf.ptr(), 0x7c, ps1_213);
            f32 fval_216 = detail::readField<f32>(detail::globalPtr(val_179), 0x8);
            u32 val_217 = detail::readField<u32>(stack_buf.ptr(), 0x78);
            f32 fval_218 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
            u32 val_219 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
            f32 fval_220 =
                static_cast<f32>(static_cast<f64>(fval_216) + static_cast<f64>(fval_218));
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_217);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_219);
            f32 ps0_221 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 ps1_222 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            detail::writeField<f32>(stack_buf.ptr(), 0x80, fval_220);
            u32 val_223 = detail::readField<u32>(stack_buf.ptr(), 0x80);
            f32 ps0_224 = static_cast<f32>(static_cast<f64>(ps0_221) - static_cast<f64>(ps0_214));
            f32 ps1_225 = static_cast<f32>(static_cast<f64>(ps1_222) - static_cast<f64>(ps1_215));
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_223);
            f32 fval_226 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            detail::writeField<f32>(stack_buf.ptr(), 0x84, ps0_224);
            detail::writeField<f32>(stack_buf.ptr(), 0x88, ps1_225);
            f32 fval_227 =
                static_cast<f32>(static_cast<f64>(fval_226) - static_cast<f64>(fval_185));
            u32 val_228 = detail::readField<u32>(stack_buf.ptr(), 0x84);
            detail::writeField<f32>(stack_buf.ptr(), 0x8c, fval_227);
            u32 val_229 = detail::readField<u32>(stack_buf.ptr(), 0x8c);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_229);
            f32 fval_230 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            u32 val_231 = detail::readField<u32>(stack_buf.ptr(), 0x88);
            f32 fval_232 =
                static_cast<f32>(static_cast<f64>(fval_230) * static_cast<f64>(fval_230));
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_228);
            f32 fval_233 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_234 =
                static_cast<f32>(std::fma(static_cast<f64>(fval_233), static_cast<f64>(fval_233),
                                          static_cast<f64>(fval_232)));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_231);
            f32 mfv_236 = 0.0f;
            if (static_cast<f64>(fval_234) > static_cast<f64>(0.0f)) {
                f64 dval_238 = (1.0 / std::sqrt(static_cast<f64>(fval_234)));
                f32 fval_239 = static_cast<f32>(dval_238 * dval_238);
                f32 fval_240 = static_cast<f32>(dval_238 * static_cast<f64>(0.5f));
                f32 fval_241 = static_cast<f32>(-std::fma(static_cast<f64>(fval_239),
                                                          static_cast<f64>(fval_234),
                                                          -(static_cast<f64>(3.0f))));
                f32 fval_242 =
                    static_cast<f32>(static_cast<f64>(fval_241) * static_cast<f64>(fval_240));
                f32 fval_243 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_244 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_245 =
                    static_cast<f32>(static_cast<f64>(fval_243) * static_cast<f64>(fval_243));
                f32 fval_246 = static_cast<f32>(std::fma(static_cast<f64>(fval_244),
                                                         static_cast<f64>(fval_244),
                                                         static_cast<f64>(fval_245)));
                f32 fval_247 =
                    static_cast<f32>(static_cast<f64>(fval_242) * static_cast<f64>(fval_234));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                if (!(!((static_cast<f64>(fval_246) > static_cast<f64>(0.0f))))) {
                    f64 dval_250 = (1.0 / std::sqrt(static_cast<f64>(fval_246)));
                    f32 fval_251 = static_cast<f32>(dval_250 * dval_250);
                    f32 fval_252 = static_cast<f32>(dval_250 * static_cast<f64>(0.5f));
                    f32 fval_253 = static_cast<f32>(-std::fma(static_cast<f64>(fval_251),
                                                              static_cast<f64>(fval_246),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_254 =
                        static_cast<f32>(static_cast<f64>(fval_253) * static_cast<f64>(fval_252));
                    f32 fval_255 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 ps0_256 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_257 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_258 =
                        static_cast<f32>(static_cast<f64>(fval_255) * static_cast<f64>(fval_254));
                    f32 ps0_259 =
                        static_cast<f32>(static_cast<f64>(ps0_256) * static_cast<f64>(fval_254));
                    f32 ps1_260 =
                        static_cast<f32>(static_cast<f64>(ps1_257) * static_cast<f64>(fval_254));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_258);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_259);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_260);
                }
                mfv_236 = fval_247;
            } else {
                f32 fval_261 =
                    static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_234));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                if (!(!((static_cast<f64>(fval_234) > static_cast<f64>(0.0f))))) {
                    f64 dval_264 = (1.0 / std::sqrt(static_cast<f64>(fval_234)));
                    f32 fval_265 = static_cast<f32>(dval_264 * dval_264);
                    f32 fval_266 = static_cast<f32>(dval_264 * static_cast<f64>(0.5f));
                    f32 fval_267 = static_cast<f32>(-std::fma(static_cast<f64>(fval_265),
                                                              static_cast<f64>(fval_234),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_268 =
                        static_cast<f32>(static_cast<f64>(fval_267) * static_cast<f64>(fval_266));
                    f32 fval_269 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 ps0_270 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_271 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_272 =
                        static_cast<f32>(static_cast<f64>(fval_269) * static_cast<f64>(fval_268));
                    f32 ps0_273 =
                        static_cast<f32>(static_cast<f64>(ps0_270) * static_cast<f64>(fval_268));
                    f32 ps1_274 =
                        static_cast<f32>(static_cast<f64>(ps1_271) * static_cast<f64>(fval_268));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_272);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_273);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_274);
                }
                mfv_236 = fval_261;
            }
            u32 val_275 = detail::readField<u32>(param_p0, 0x2c);
            f32 fval_276 = detail::readField<f32>(detail::globalPtr(val_275), 0x0);
            if (!((static_cast<f64>(mfv_236) < static_cast<f64>(fval_276)))) {
                u32 val_277 = detail::readField<u32>(param_p0, 0x64);
                u32 val_278 = detail::readField<u32>(param_p0, 0x40);
                detail::writeField<u32>(stack_buf.ptr(), 0xd4, val_277);
                u32 val_279 = detail::readField<u32>(param_p0, 0x60);
                u32 val_280 = detail::readField<u32>(param_p0, 0x5c);
                detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_279);
                detail::writeField<u32>(stack_buf.ptr(), 0xcc, val_280);
                f32 ps0_281 = detail::readField<f32>(detail::globalPtr(val_278), 0x0);
                f32 ps1_282 = detail::readField<f32>(detail::globalPtr(val_278), 0x4);
                f32 ps0_283 = detail::readField<f32>(stack_buf.ptr(), 0x54);
                f32 ps1_284 = detail::readField<f32>(stack_buf.ptr(), 0x58);
                f32 fval_285 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
                f32 ps0_286 =
                    static_cast<f32>(static_cast<f64>(ps0_281) + static_cast<f64>(ps0_283));
                f32 ps1_287 =
                    static_cast<f32>(static_cast<f64>(ps1_282) + static_cast<f64>(ps1_284));
                detail::writeField<f32>(stack_buf.ptr(), 0x90, ps0_286);
                detail::writeField<f32>(stack_buf.ptr(), 0x94, ps1_287);
                u32 val_288 = detail::readField<u32>(stack_buf.ptr(), 0x94);
                f32 fval_289 = detail::readField<f32>(detail::globalPtr(val_278), 0x8);
                detail::writeField<u32>(stack_buf.ptr(), 0xdc, val_288);
                f32 fval_290 =
                    static_cast<f32>(static_cast<f64>(fval_289) + static_cast<f64>(fval_285));
                u32 val_291 = detail::readField<u32>(stack_buf.ptr(), 0x90);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, 0xfu);
                detail::writeField<f32>(stack_buf.ptr(), 0x98, fval_290);
                u32 val_292 = detail::readField<u32>(stack_buf.ptr(), 0x98);
                detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_291);
                detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_292);
                botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0xe4), 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x38));
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xfu);
                botw::abi::call<void>(0x034c9d94u, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0x3c));
                detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x4u);
                botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0x40));
                detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
                botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0x44));
                detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x8u);
                botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0x48));
                detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x9u);
                botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0x4c));
                detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x2u);
                botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0x50));
                f32 fval_300 = detail::readField<f32>(stack_buf.ptr(), 0xd4);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                f32 ps0_301 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 ps1_302 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 ps0_303 = detail::readField<f32>(stack_buf.ptr(), 0xcc);
                f32 ps1_304 = detail::readField<f32>(stack_buf.ptr(), 0xd0);
                detail::writeField<f32>(stack_buf.ptr(), 0xa4, fval_300);
                u32 val_305 = detail::readField<u32>(stack_buf.ptr(), 0xa4);
                f32 ps0_306 =
                    static_cast<f32>(static_cast<f64>(ps0_303) + static_cast<f64>(ps0_301));
                f32 ps1_307 =
                    static_cast<f32>(static_cast<f64>(ps1_304) + static_cast<f64>(ps1_302));
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x9c, ps0_306);
                detail::writeField<f32>(stack_buf.ptr(), 0xa0, ps1_307);
                u32 val_308 = detail::readField<u32>(stack_buf.ptr(), 0xa0);
                u32 val_309 = detail::readField<u32>(stack_buf.ptr(), 0x9c);
                detail::writeField<u32>(stack_buf.ptr(), 0xc4, val_308);
                detail::writeField<u32>(stack_buf.ptr(), 0xc8, val_305);
                detail::writeField<u32>(stack_buf.ptr(), 0xc0, val_309);
                botw::abi::call<void>(0x034c9dbcu, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0xc0));
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                f32 ps0_311 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 ps1_312 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_313 = detail::readField<f32>(stack_buf.ptr(), 0xe0);
                f32 ps0_314 = detail::readField<f32>(stack_buf.ptr(), 0xd8);
                f32 ps1_315 = detail::readField<f32>(stack_buf.ptr(), 0xdc);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                f32 ps0_316 =
                    static_cast<f32>(static_cast<f64>(ps0_314) + static_cast<f64>(ps0_311));
                f32 ps1_317 =
                    static_cast<f32>(static_cast<f64>(ps1_315) + static_cast<f64>(ps1_312));
                detail::writeField<f32>(stack_buf.ptr(), 0xb0, fval_313);
                u32 val_318 = detail::readField<u32>(stack_buf.ptr(), 0xb0);
                detail::writeField<f32>(stack_buf.ptr(), 0xa8, ps0_316);
                detail::writeField<f32>(stack_buf.ptr(), 0xac, ps1_317);
                u32 val_319 = detail::readField<u32>(stack_buf.ptr(), 0xa8);
                u32 val_320 = detail::readField<u32>(stack_buf.ptr(), 0xac);
                detail::writeField<u32>(stack_buf.ptr(), 0xc0, val_319);
                detail::writeField<u32>(stack_buf.ptr(), 0xc8, val_318);
                detail::writeField<u32>(stack_buf.ptr(), 0xc4, val_320);
                botw::abi::call<void>(0x034c9dd8u, detail::addOffset(stack_buf.ptr(), 0xe4),
                                      detail::addOffset(stack_buf.ptr(), 0xc0));
                u32 res_322 = botw::abi::call<u32>(0x034cc2ccu,
                                                   detail::addOffset(stack_buf.ptr(), 0xe4), 0x0u);
                if (!((static_cast<s32>(res_322) == 0))) {
                    detail::writeField<u8>(param_p0, 0x80, static_cast<u8>(0x0u));
                }
                botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0xe4), 0x2u);
                u8 flag_324 = detail::readField<u8>(param_p0, 0x80);
                if (!((static_cast<s32>(static_cast<u32>(flag_324)) == 0))) {
                    u32 val_325 = detail::readField<u32>(param_p0, 0x2c);
                    f32 fval_326 = detail::readField<f32>(detail::globalPtr(val_325), 0x0);
                    u32 val_327 = detail::readField<u32>(param_p0, 0x0);
                    f32 fval_328 =
                        static_cast<f32>(static_cast<f64>(fval_326) * static_cast<f64>(0.75f));
                    f32 fval_329 = detail::readField<f32>(detail::globalPtr(val_327), 0x274);
                    f32 fval_330 = static_cast<f32>(std::fma(static_cast<f64>(fval_328),
                                                             static_cast<f64>(fval_329),
                                                             static_cast<f64>(mfv_236)));
                    u32 res_331 = botw::abi::call<u32>(0x0218a85cu, param_p0,
                                                       detail::addOffset(stack_buf.ptr(), 0x8),
                                                       fval_330, 0.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_331);
                } else {
                    if (static_cast<s32>(param_u1) == 0) {
                        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
                    } else {
                        u32 val_332 = detail::readField<u32>(param_p0, 0x2c);
                        f32 fval_333 = detail::readField<f32>(detail::globalPtr(val_332), 0x0);
                        u32 val_334 = detail::readField<u32>(param_p0, 0x0);
                        f32 fval_335 =
                            static_cast<f32>(static_cast<f64>(fval_333) * static_cast<f64>(0.75f));
                        f32 fval_336 = detail::readField<f32>(detail::globalPtr(val_334), 0x274);
                        f32 fval_337 = static_cast<f32>(std::fma(static_cast<f64>(fval_335),
                                                                 static_cast<f64>(fval_336),
                                                                 static_cast<f64>(mfv_236)));
                        u32 res_338 = botw::abi::call<u32>(0x0218a85cu, param_p0,
                                                           detail::addOffset(stack_buf.ptr(), 0x8),
                                                           fval_337, 0.0f);
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_338);
                    }
                }
            } else {
                detail::writeField<u8>(param_p0, 0x80, static_cast<u8>(0x0u));
                if (!((static_cast<s32>(param_u1) == 0))) {
                    u32 val_339 = detail::readField<u32>(param_p0, 0x2c);
                    f32 fval_340 = detail::readField<f32>(detail::globalPtr(val_339), 0x0);
                    u32 val_341 = detail::readField<u32>(param_p0, 0x0);
                    f32 fval_342 =
                        static_cast<f32>(static_cast<f64>(fval_340) * static_cast<f64>(0.75f));
                    f32 fval_343 = detail::readField<f32>(detail::globalPtr(val_341), 0x274);
                    f32 fval_344 = static_cast<f32>(std::fma(static_cast<f64>(fval_342),
                                                             static_cast<f64>(fval_343),
                                                             static_cast<f64>(mfv_236)));
                    u32 res_345 = botw::abi::call<u32>(0x0218a85cu, param_p0,
                                                       detail::addOffset(stack_buf.ptr(), 0x8),
                                                       fval_344, 0.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_345);
                } else {
                    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
                }
            }
        }
    }
}
BOTW_EXPORT(0x0218aa94, &action_helper_0218aa94);

ksys::act::ai::ActionBase* action_helper_0218c584(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a627cu, 0.0f);
    u32 val_1 = (0x104a0000u + 0x627cu);
    detail::writeGuest<f32>(0x104a6260u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a6278u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a625cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a6264u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a629cu, 0.5f);
    u32 val_2 = (0x104a0000u + 0x629cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a6279u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104a62b8u, 0.5f);
    detail::writeGuest<f32>(0x104a628cu, 0.0f);
    u32 val_3 = (0x104a0000u + 0x628cu);
    detail::writeGuest<f32>(0x104a62c8u, 1.0f);
    detail::writeGuest<f32>(0x104a62f0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a62d8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a62ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104a6258u, 0x0u);
    detail::writeGuest<f32>(0x104a62ccu, 1.0f);
    detail::writeGuest<f32>(0x104a630cu, 0.0f);
    u32 val_4 = (0x104a0000u + 0x630cu);
    detail::writeGuest<f32>(0x104a6300u, 1.0f);
    detail::writeGuest<f32>(0x104a6304u, 0.0f);
    detail::writeGuest<f32>(0x104a6308u, 1.0f);
    detail::writeGuest<f32>(0x104a62f4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a631cu, 0.0f);
    u32 val_5 = (0x104a0000u + 0x631cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a62d0u, 1.0f);
    detail::writeGuest<f32>(0x104a62d4u, 1.0f);
    detail::writeGuest<f32>(0x104a632cu, 0.0f);
    u32 val_6 = (0x104a0000u + 0x632cu);
    detail::writeGuest<f32>(0x104a62c4u, 1.0f);
    detail::writeGuest<f32>(0x104a62f8u, 0.5f);
    detail::writeGuest<f32>(0x104a62bcu, 1.0f);
    detail::writeGuest<f32>(0x104a62c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a62fcu, 0.0f);
    detail::writeGuest<f32>(0x104a62b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a62e8u, 1.0f);
    detail::writeGuest<f32>(0x104a633cu, 1.0f);
    u32 val_7 = (0x104a0000u + 0x633cu);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a62b0u, 0.5f);
    detail::writeGuest<f32>(0x104a62dcu, 1.0f);
    detail::writeGuest<f32>(0x104a62e4u, 0.0f);
    detail::writeGuest<f32>(0x104a62e0u, 0.0f);
    detail::writeGuest<f32>(0x104a6358u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a6388u, 1.0f);
    detail::writeGuest<f32>(0x104a62acu, 0.5f);
    detail::writeGuest<f32>(0x104a6378u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a639cu, 0.0f);
    u32 val_8 = (0x104a0000u + 0x639cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a6368u, 1.0f);
    detail::writeGuest<f32>(0x104a6394u, 1.0f);
    detail::writeGuest<u32>(0x104a6270u, 0x0u);
    detail::writeGuest<f32>(0x104a63b4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104a626cu, 0x0u);
    detail::writeGuest<f32>(0x104a63b0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104a6268u, 0x0u);
    detail::writeGuest<f32>(0x104a6384u, 1.0f);
    detail::writeGuest<f32>(0x104a6390u, 1.0f);
    detail::writeGuest<f32>(0x104a6398u, 0.5f);
    detail::writeGuest<f32>(0x104a6364u, 1.0f);
    detail::writeGuest<f32>(0x104a6360u, 0.0f);
    detail::writeGuest<f32>(0x104a636cu, 1.0f);
    detail::writeGuest<f32>(0x104a6370u, 0.0f);
    detail::writeGuest<f32>(0x104a6374u, 1.0f);
    detail::writeGuest<f32>(0x104a6380u, 1.0f);
    detail::writeGuest<f32>(0x104a637cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a634cu, 1.0f);
    detail::writeGuest<f32>(0x104a6350u, 1.0f);
    detail::writeGuest<f32>(0x104a6354u, 0.0f);
    detail::writeGuest<f32>(0x104a63acu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a638cu, 0.0f);
    detail::writeGuest<u32>(0x104a6274u, 0x0u);
    detail::writeGuest<f32>(0x104a635cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x0218c584, &action_helper_0218c584);

ksys::act::ai::ActionBase* action_helper_0218d460(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a63ccu, 0.0f);
    u32 val_1 = (0x104a0000u + 0x63ccu);
    detail::writeGuest<f32>(0x104a63c0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a63c8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a63bcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a63c4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a63ecu, 0.5f);
    u32 val_2 = (0x104a0000u + 0x63ecu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a63c9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a63dcu, 0.0f);
    u32 val_3 = (0x104a0000u + 0x63dcu);
    detail::writeGuest<f32>(0x104a6408u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6418u, 1.0f);
    detail::writeGuest<f32>(0x104a6440u, 0.0f);
    detail::writeGuest<f32>(0x104a643cu, 1.0f);
    detail::writeGuest<f32>(0x104a6428u, 0.5f);
    detail::writeGuest<u32>(0x104a63b8u, 0x0u);
    detail::writeGuest<f32>(0x104a6444u, 0.0f);
    detail::writeGuest<f32>(0x104a6448u, 0.5f);
    detail::writeGuest<f32>(0x104a646cu, 0.0f);
    u32 val_4 = (0x104a0000u + 0x646cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a641cu, 1.0f);
    detail::writeGuest<f32>(0x104a6414u, 1.0f);
    detail::writeGuest<f32>(0x104a647cu, 0.0f);
    u32 val_5 = (0x104a0000u + 0x647cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6450u, 1.0f);
    detail::writeGuest<f32>(0x104a6454u, 0.0f);
    detail::writeGuest<f32>(0x104a6420u, 1.0f);
    detail::writeGuest<f32>(0x104a6424u, 1.0f);
    detail::writeGuest<f32>(0x104a640cu, 1.0f);
    detail::writeGuest<f32>(0x104a6410u, 1.0f);
    detail::writeGuest<f32>(0x104a6404u, 0.5f);
    detail::writeGuest<f32>(0x104a6458u, 1.0f);
    detail::writeGuest<f32>(0x104a6400u, 0.5f);
    detail::writeGuest<f32>(0x104a6438u, 1.0f);
    detail::writeGuest<f32>(0x104a642cu, 1.0f);
    detail::writeGuest<f32>(0x104a6434u, 0.0f);
    detail::writeGuest<f32>(0x104a644cu, 0.0f);
    detail::writeGuest<f32>(0x104a6430u, 0.0f);
    detail::writeGuest<f32>(0x104a645cu, 0.0f);
    u32 val_6 = (0x104a0000u + 0x645cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a648cu, 1.0f);
    u32 val_7 = (0x104a0000u + 0x648cu);
    detail::writeGuest<f32>(0x104a63fcu, 0.5f);
    detail::writeGuest<f32>(0x104a64d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a64e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a64ecu, 0.0f);
    u32 val_8 = (0x104a0000u + 0x64ecu);
    detail::writeGuest<f32>(0x104a64c8u, 0.5f);
    detail::writeGuest<f32>(0x104a6504u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a64bcu, 1.0f);
    detail::writeGuest<f32>(0x104a64c0u, 0.0f);
    detail::writeGuest<f32>(0x104a64c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a6500u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a64fcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a64e0u, 1.0f);
    detail::writeGuest<f32>(0x104a64dcu, 0.0f);
    detail::writeGuest<f32>(0x104a64e8u, 0.5f);
    detail::writeGuest<f32>(0x104a64a8u, 0.5f);
    detail::writeGuest<f32>(0x104a649cu, 1.0f);
    detail::writeGuest<f32>(0x104a64a0u, 1.0f);
    detail::writeGuest<f32>(0x104a64a4u, 0.0f);
    detail::writeGuest<f32>(0x104a64d4u, 1.0f);
    detail::writeGuest<f32>(0x104a64d0u, 1.0f);
    detail::writeGuest<f32>(0x104a64ccu, 0.0f);
    detail::writeGuest<f32>(0x104a64b8u, 1.0f);
    detail::writeGuest<f32>(0x104a64acu, 1.0f);
    detail::writeGuest<f32>(0x104a64b4u, 1.0f);
    detail::writeGuest<f32>(0x104a64b0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0218d460, &action_helper_0218d460);

ksys::act::ai::ActionBase* action_helper_0218db14(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a6508u, 0x0u);
    detail::writeGuest<f32>(0x104a6540u, 0.5f);
    detail::writeGuest<f32>(0x104a6548u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x6548u);
    detail::writeGuest<f32>(0x104a653cu, 0.5f);
    detail::writeGuest<f32>(0x104a6510u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a657cu, 0.0f);
    detail::writeGuest<f32>(0x104a6578u, 1.0f);
    detail::writeGuest<f32>(0x104a6580u, 0.0f);
    detail::writeGuest<f32>(0x104a6534u, 0.5f);
    detail::writeGuest<f32>(0x104a6538u, 0.5f);
    detail::writeGuest<f32>(0x104a6544u, 1.0f);
    detail::writeGuest<f32>(0x104a6530u, 0.0f);
    detail::writeGuest<f32>(0x104a6528u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6520u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a652cu, 0.0f);
    detail::writeGuest<f32>(0x104a6574u, 0.5f);
    detail::writeGuest<f32>(0x104a650cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a6518u, 0.0f);
    detail::writeGuest<f32>(0x104a6570u, 1.0f);
    detail::writeGuest<f32>(0x104a656cu, 1.0f);
    detail::writeGuest<f32>(0x104a651cu, 0.0f);
    detail::writeGuest<f32>(0x104a6564u, 1.0f);
    detail::writeGuest<f32>(0x104a6588u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x6588u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a6524u, 1.0f);
    detail::writeGuest<u32>(0x104a6514u, 0x8004efu);
    detail::writeGuest<f32>(0x104a6558u, 1.0f);
    detail::writeGuest<f32>(0x104a6598u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x6598u);
    detail::writeGuest<f32>(0x104a6568u, 1.0f);
    detail::writeGuest<f32>(0x104a6560u, 1.0f);
    detail::writeGuest<f32>(0x104a655cu, 1.0f);
    detail::writeGuest<f32>(0x104a6584u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a660cu, 0.0f);
    detail::writeGuest<f32>(0x104a6608u, 1.0f);
    detail::writeGuest<f32>(0x104a65c4u, 1.0f);
    detail::writeGuest<f32>(0x104a65c0u, 1.0f);
    detail::writeGuest<f32>(0x104a65bcu, 0.0f);
    detail::writeGuest<f32>(0x104a65f4u, 0.5f);
    detail::writeGuest<f32>(0x104a65b8u, 0.0f);
    detail::writeGuest<f32>(0x104a65d4u, 0.5f);
    detail::writeGuest<f32>(0x104a65a8u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x65a8u);
    detail::writeGuest<f32>(0x104a65f8u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x65f8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a65c8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a65e8u, 1.0f);
    detail::writeGuest<f32>(0x104a65ecu, 1.0f);
    detail::writeGuest<f32>(0x104a65f0u, 0.0f);
    detail::writeGuest<f32>(0x104a6618u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x6618u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a65ccu, 0.0f);
    detail::writeGuest<f32>(0x104a65d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a6610u, 1.0f);
    detail::writeGuest<f32>(0x104a6638u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x6638u);
    detail::writeGuest<f32>(0x104a6650u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a664cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6648u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a65e4u, 1.0f);
    detail::writeGuest<f32>(0x104a65dcu, 1.0f);
    detail::writeGuest<f32>(0x104a65e0u, 0.0f);
    detail::writeGuest<f32>(0x104a65d8u, 1.0f);
    detail::writeGuest<f32>(0x104a6628u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x6628u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a6614u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0218db14, &action_helper_0218db14);

ksys::act::ai::ActionBase* action_helper_0218ebf4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a67d8u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x67d8u);
    detail::writeGuest<f32>(0x104a67ccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a67d4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a67c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a67d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a67f8u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x67f8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a67d5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a67e8u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x67e8u);
    detail::writeGuest<f32>(0x104a6814u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6824u, 1.0f);
    detail::writeGuest<f32>(0x104a684cu, 0.0f);
    detail::writeGuest<f32>(0x104a6848u, 1.0f);
    detail::writeGuest<f32>(0x104a6834u, 0.5f);
    detail::writeGuest<u32>(0x104a67c4u, 0x0u);
    detail::writeGuest<f32>(0x104a6850u, 0.0f);
    detail::writeGuest<f32>(0x104a6854u, 0.5f);
    detail::writeGuest<f32>(0x104a6878u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x6878u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6828u, 1.0f);
    detail::writeGuest<f32>(0x104a6820u, 1.0f);
    detail::writeGuest<f32>(0x104a6888u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x6888u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a685cu, 1.0f);
    detail::writeGuest<f32>(0x104a6860u, 0.0f);
    detail::writeGuest<f32>(0x104a682cu, 1.0f);
    detail::writeGuest<f32>(0x104a6830u, 1.0f);
    detail::writeGuest<f32>(0x104a6818u, 1.0f);
    detail::writeGuest<f32>(0x104a681cu, 1.0f);
    detail::writeGuest<f32>(0x104a6810u, 0.5f);
    detail::writeGuest<f32>(0x104a6864u, 1.0f);
    detail::writeGuest<f32>(0x104a680cu, 0.5f);
    detail::writeGuest<f32>(0x104a6844u, 1.0f);
    detail::writeGuest<f32>(0x104a6838u, 1.0f);
    detail::writeGuest<f32>(0x104a6840u, 0.0f);
    detail::writeGuest<f32>(0x104a6858u, 0.0f);
    detail::writeGuest<f32>(0x104a683cu, 0.0f);
    detail::writeGuest<f32>(0x104a6868u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x6868u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a6898u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x6898u);
    detail::writeGuest<f32>(0x104a6808u, 0.5f);
    detail::writeGuest<f32>(0x104a68e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a68f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a68f8u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x68f8u);
    detail::writeGuest<f32>(0x104a68d4u, 0.5f);
    detail::writeGuest<f32>(0x104a6910u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a68c8u, 1.0f);
    detail::writeGuest<f32>(0x104a68ccu, 0.0f);
    detail::writeGuest<f32>(0x104a68d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a690cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6908u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a68ecu, 1.0f);
    detail::writeGuest<f32>(0x104a68e8u, 0.0f);
    detail::writeGuest<f32>(0x104a68f4u, 0.5f);
    detail::writeGuest<f32>(0x104a68b4u, 0.5f);
    detail::writeGuest<f32>(0x104a68a8u, 1.0f);
    detail::writeGuest<f32>(0x104a68acu, 1.0f);
    detail::writeGuest<f32>(0x104a68b0u, 0.0f);
    detail::writeGuest<f32>(0x104a68e0u, 1.0f);
    detail::writeGuest<f32>(0x104a68dcu, 1.0f);
    detail::writeGuest<f32>(0x104a68d8u, 0.0f);
    detail::writeGuest<f32>(0x104a68c4u, 1.0f);
    detail::writeGuest<f32>(0x104a68b8u, 1.0f);
    detail::writeGuest<f32>(0x104a68c0u, 1.0f);
    detail::writeGuest<f32>(0x104a68bcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0218ebf4, &action_helper_0218ebf4);

ksys::act::ai::ActionBase* action_helper_02190268(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a6928u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x6928u);
    detail::writeGuest<f32>(0x104a691cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a6924u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a6918u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a6920u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6948u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x6948u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a6925u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a6938u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x6938u);
    detail::writeGuest<f32>(0x104a6964u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6974u, 1.0f);
    detail::writeGuest<f32>(0x104a699cu, 0.0f);
    detail::writeGuest<f32>(0x104a6998u, 1.0f);
    detail::writeGuest<f32>(0x104a6984u, 0.5f);
    detail::writeGuest<u32>(0x104a6914u, 0x0u);
    detail::writeGuest<f32>(0x104a69a0u, 0.0f);
    detail::writeGuest<f32>(0x104a69a4u, 0.5f);
    detail::writeGuest<f32>(0x104a69c8u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x69c8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6978u, 1.0f);
    detail::writeGuest<f32>(0x104a6970u, 1.0f);
    detail::writeGuest<f32>(0x104a69d8u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x69d8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a69acu, 1.0f);
    detail::writeGuest<f32>(0x104a69b0u, 0.0f);
    detail::writeGuest<f32>(0x104a697cu, 1.0f);
    detail::writeGuest<f32>(0x104a6980u, 1.0f);
    detail::writeGuest<f32>(0x104a6968u, 1.0f);
    detail::writeGuest<f32>(0x104a696cu, 1.0f);
    detail::writeGuest<f32>(0x104a6960u, 0.5f);
    detail::writeGuest<f32>(0x104a69b4u, 1.0f);
    detail::writeGuest<f32>(0x104a695cu, 0.5f);
    detail::writeGuest<f32>(0x104a6994u, 1.0f);
    detail::writeGuest<f32>(0x104a6988u, 1.0f);
    detail::writeGuest<f32>(0x104a6990u, 0.0f);
    detail::writeGuest<f32>(0x104a69a8u, 0.0f);
    detail::writeGuest<f32>(0x104a698cu, 0.0f);
    detail::writeGuest<f32>(0x104a69b8u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x69b8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a69e8u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x69e8u);
    detail::writeGuest<f32>(0x104a6958u, 0.5f);
    detail::writeGuest<f32>(0x104a6a34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6a40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6a48u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x6a48u);
    detail::writeGuest<f32>(0x104a6a24u, 0.5f);
    detail::writeGuest<f32>(0x104a6a60u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6a18u, 1.0f);
    detail::writeGuest<f32>(0x104a6a1cu, 0.0f);
    detail::writeGuest<f32>(0x104a6a20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a6a5cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6a58u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a6a3cu, 1.0f);
    detail::writeGuest<f32>(0x104a6a38u, 0.0f);
    detail::writeGuest<f32>(0x104a6a44u, 0.5f);
    detail::writeGuest<f32>(0x104a6a04u, 0.5f);
    detail::writeGuest<f32>(0x104a69f8u, 1.0f);
    detail::writeGuest<f32>(0x104a69fcu, 1.0f);
    detail::writeGuest<f32>(0x104a6a00u, 0.0f);
    detail::writeGuest<f32>(0x104a6a30u, 1.0f);
    detail::writeGuest<f32>(0x104a6a2cu, 1.0f);
    detail::writeGuest<f32>(0x104a6a28u, 0.0f);
    detail::writeGuest<f32>(0x104a6a14u, 1.0f);
    detail::writeGuest<f32>(0x104a6a08u, 1.0f);
    detail::writeGuest<f32>(0x104a6a10u, 1.0f);
    detail::writeGuest<f32>(0x104a6a0cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02190268, &action_helper_02190268);

ksys::act::ai::ActionBase* action_helper_02190688(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a6a78u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x6a78u);
    detail::writeGuest<f32>(0x104a6a6cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a6a74u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a6a68u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a6a70u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6a98u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x6a98u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a6a75u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a6a88u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x6a88u);
    detail::writeGuest<f32>(0x104a6ab4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6ac4u, 1.0f);
    detail::writeGuest<f32>(0x104a6aecu, 0.0f);
    detail::writeGuest<f32>(0x104a6ae8u, 1.0f);
    detail::writeGuest<f32>(0x104a6ad4u, 0.5f);
    detail::writeGuest<u32>(0x104a6a64u, 0x0u);
    detail::writeGuest<f32>(0x104a6af0u, 0.0f);
    detail::writeGuest<f32>(0x104a6af4u, 0.5f);
    detail::writeGuest<f32>(0x104a6b18u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x6b18u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6ac8u, 1.0f);
    detail::writeGuest<f32>(0x104a6ac0u, 1.0f);
    detail::writeGuest<f32>(0x104a6b28u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x6b28u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6afcu, 1.0f);
    detail::writeGuest<f32>(0x104a6b00u, 0.0f);
    detail::writeGuest<f32>(0x104a6accu, 1.0f);
    detail::writeGuest<f32>(0x104a6ad0u, 1.0f);
    detail::writeGuest<f32>(0x104a6ab8u, 1.0f);
    detail::writeGuest<f32>(0x104a6abcu, 1.0f);
    detail::writeGuest<f32>(0x104a6ab0u, 0.5f);
    detail::writeGuest<f32>(0x104a6b04u, 1.0f);
    detail::writeGuest<f32>(0x104a6aacu, 0.5f);
    detail::writeGuest<f32>(0x104a6ae4u, 1.0f);
    detail::writeGuest<f32>(0x104a6ad8u, 1.0f);
    detail::writeGuest<f32>(0x104a6ae0u, 0.0f);
    detail::writeGuest<f32>(0x104a6af8u, 0.0f);
    detail::writeGuest<f32>(0x104a6adcu, 0.0f);
    detail::writeGuest<f32>(0x104a6b08u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x6b08u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a6b38u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x6b38u);
    detail::writeGuest<f32>(0x104a6aa8u, 0.5f);
    detail::writeGuest<f32>(0x104a6b84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6b90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6b98u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x6b98u);
    detail::writeGuest<f32>(0x104a6b74u, 0.5f);
    detail::writeGuest<f32>(0x104a6bb0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6b68u, 1.0f);
    detail::writeGuest<f32>(0x104a6b6cu, 0.0f);
    detail::writeGuest<f32>(0x104a6b70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a6bacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6ba8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a6b8cu, 1.0f);
    detail::writeGuest<f32>(0x104a6b88u, 0.0f);
    detail::writeGuest<f32>(0x104a6b94u, 0.5f);
    detail::writeGuest<f32>(0x104a6b54u, 0.5f);
    detail::writeGuest<f32>(0x104a6b48u, 1.0f);
    detail::writeGuest<f32>(0x104a6b4cu, 1.0f);
    detail::writeGuest<f32>(0x104a6b50u, 0.0f);
    detail::writeGuest<f32>(0x104a6b80u, 1.0f);
    detail::writeGuest<f32>(0x104a6b7cu, 1.0f);
    detail::writeGuest<f32>(0x104a6b78u, 0.0f);
    detail::writeGuest<f32>(0x104a6b64u, 1.0f);
    detail::writeGuest<f32>(0x104a6b58u, 1.0f);
    detail::writeGuest<f32>(0x104a6b60u, 1.0f);
    detail::writeGuest<f32>(0x104a6b5cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02190688, &action_helper_02190688);

ksys::act::ai::ActionBase* action_helper_02190ce8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a6bb4u, 0x0u);
    detail::writeGuest<f32>(0x104a6bf0u, 0.5f);
    detail::writeGuest<f32>(0x104a6becu, 0.5f);
    detail::writeGuest<f32>(0x104a6bf8u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x6bf8u);
    detail::writeGuest<f32>(0x104a6be8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a6bd0u, 0.0f);
    detail::writeGuest<f32>(0x104a6be4u, 0.5f);
    detail::writeGuest<f32>(0x104a6bf4u, 1.0f);
    detail::writeGuest<f32>(0x104a6bc8u, 0.0f);
    detail::writeGuest<f32>(0x104a6bccu, 0.0f);
    detail::writeGuest<f32>(0x104a6c38u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x6c38u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a6c2cu, 0.0f);
    detail::writeGuest<f32>(0x104a6c14u, 1.0f);
    detail::writeGuest<f32>(0x104a6c24u, 0.5f);
    detail::writeGuest<f32>(0x104a6c28u, 1.0f);
    detail::writeGuest<f32>(0x104a6be0u, 0.0f);
    detail::writeGuest<f32>(0x104a6bd8u, 0.0f);
    detail::writeGuest<f32>(0x104a6bdcu, 0.0f);
    detail::writeGuest<f32>(0x104a6c20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6bbcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6c1cu, 1.0f);
    detail::writeGuest<f32>(0x104a6bb8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a6c30u, 0.0f);
    detail::writeGuest<f32>(0x104a6bd4u, 1.0f);
    detail::writeGuest<u32>(0x104a6bc0u, 0x8004efu);
    detail::writeGuest<f32>(0x104a6c18u, 1.0f);
    detail::writeGuest<f32>(0x104a6c08u, 1.0f);
    detail::writeGuest<f32>(0x104a6c10u, 1.0f);
    detail::writeGuest<f32>(0x104a6c0cu, 1.0f);
    detail::writeGuest<f32>(0x104a6c34u, 1.0f);
    detail::writeGuest<f32>(0x104a6c48u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x6c48u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a6ca4u, 0.5f);
    detail::writeGuest<f32>(0x104a6cbcu, 0.0f);
    detail::writeGuest<f32>(0x104a6c84u, 0.5f);
    detail::writeGuest<f32>(0x104a6c74u, 1.0f);
    detail::writeGuest<f32>(0x104a6cb8u, 1.0f);
    detail::writeGuest<f32>(0x104a6c70u, 1.0f);
    detail::writeGuest<f32>(0x104a6c58u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x6c58u);
    detail::writeGuest<f32>(0x104a6c6cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6c68u, 0.0f);
    detail::writeGuest<f32>(0x104a6c94u, 1.0f);
    detail::writeGuest<f32>(0x104a6c8cu, 1.0f);
    detail::writeGuest<f32>(0x104a6cd8u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x6cd8u);
    detail::writeGuest<f32>(0x104a6c78u, 0.0f);
    detail::writeGuest<f32>(0x104a6c7cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a6ce8u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x6ce8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6cc0u, 1.0f);
    detail::writeGuest<f32>(0x104a6cc8u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x6cc8u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a6c98u, 1.0f);
    detail::writeGuest<f32>(0x104a6ca8u, 1.0f);
    u32 val_8 = (0x104a0000u + 0x6ca8u);
    detail::writeGuest<f32>(0x104a6d00u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a6cc4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeGuest<u8>(0x104a6bc5u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104a6c88u, 1.0f);
    detail::writeGuest<f32>(0x104a6c90u, 0.0f);
    detail::writeGuest<f32>(0x104a6c9cu, 1.0f);
    detail::writeGuest<f32>(0x104a6ca0u, 0.0f);
    detail::writeGuest<f32>(0x104a6cfcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6cf8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6c80u, 1.0f);
    detail::writeGuest<u8>(0x104a6bc4u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02190ce8, &action_helper_02190ce8);

ksys::act::ai::ActionBase* action_helper_02194c88(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a6d18u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x6d18u);
    detail::writeGuest<f32>(0x104a6d0cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a6d14u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a6d08u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a6d10u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6d38u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x6d38u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a6d15u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a6d28u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x6d28u);
    detail::writeGuest<f32>(0x104a6d54u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6d64u, 1.0f);
    detail::writeGuest<f32>(0x104a6d8cu, 0.0f);
    detail::writeGuest<f32>(0x104a6d88u, 1.0f);
    detail::writeGuest<f32>(0x104a6d74u, 0.5f);
    detail::writeGuest<u32>(0x104a6d04u, 0x0u);
    detail::writeGuest<f32>(0x104a6d90u, 0.0f);
    detail::writeGuest<f32>(0x104a6d94u, 0.5f);
    detail::writeGuest<f32>(0x104a6db8u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x6db8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6d68u, 1.0f);
    detail::writeGuest<f32>(0x104a6d60u, 1.0f);
    detail::writeGuest<f32>(0x104a6dc8u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x6dc8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6d9cu, 1.0f);
    detail::writeGuest<f32>(0x104a6da0u, 0.0f);
    detail::writeGuest<f32>(0x104a6d6cu, 1.0f);
    detail::writeGuest<f32>(0x104a6d70u, 1.0f);
    detail::writeGuest<f32>(0x104a6d58u, 1.0f);
    detail::writeGuest<f32>(0x104a6d5cu, 1.0f);
    detail::writeGuest<f32>(0x104a6d50u, 0.5f);
    detail::writeGuest<f32>(0x104a6da4u, 1.0f);
    detail::writeGuest<f32>(0x104a6d4cu, 0.5f);
    detail::writeGuest<f32>(0x104a6d84u, 1.0f);
    detail::writeGuest<f32>(0x104a6d78u, 1.0f);
    detail::writeGuest<f32>(0x104a6d80u, 0.0f);
    detail::writeGuest<f32>(0x104a6d98u, 0.0f);
    detail::writeGuest<f32>(0x104a6d7cu, 0.0f);
    detail::writeGuest<f32>(0x104a6da8u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x6da8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a6dd8u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x6dd8u);
    detail::writeGuest<f32>(0x104a6d48u, 0.5f);
    detail::writeGuest<f32>(0x104a6e24u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a6e30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a6e38u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x6e38u);
    detail::writeGuest<f32>(0x104a6e14u, 0.5f);
    detail::writeGuest<f32>(0x104a6e50u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6e08u, 1.0f);
    detail::writeGuest<f32>(0x104a6e0cu, 0.0f);
    detail::writeGuest<f32>(0x104a6e10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a6e4cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a6e48u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a6e2cu, 1.0f);
    detail::writeGuest<f32>(0x104a6e28u, 0.0f);
    detail::writeGuest<f32>(0x104a6e34u, 0.5f);
    detail::writeGuest<f32>(0x104a6df4u, 0.5f);
    detail::writeGuest<f32>(0x104a6de8u, 1.0f);
    detail::writeGuest<f32>(0x104a6decu, 1.0f);
    detail::writeGuest<f32>(0x104a6df0u, 0.0f);
    detail::writeGuest<f32>(0x104a6e20u, 1.0f);
    detail::writeGuest<f32>(0x104a6e1cu, 1.0f);
    detail::writeGuest<f32>(0x104a6e18u, 0.0f);
    detail::writeGuest<f32>(0x104a6e04u, 1.0f);
    detail::writeGuest<f32>(0x104a6df8u, 1.0f);
    detail::writeGuest<f32>(0x104a6e00u, 1.0f);
    detail::writeGuest<f32>(0x104a6dfcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02194c88, &action_helper_02194c88);

ksys::act::ai::ActionBase* action_helper_02197f3c(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a6fecu, 0x0u);
    detail::writeGuest<f32>(0x104a7024u, 0.5f);
    detail::writeGuest<f32>(0x104a702cu, 0.5f);
    u32 val_1 = (0x104a0000u + 0x702cu);
    detail::writeGuest<f32>(0x104a7020u, 0.5f);
    detail::writeGuest<f32>(0x104a6ff4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7060u, 0.0f);
    detail::writeGuest<f32>(0x104a705cu, 1.0f);
    detail::writeGuest<f32>(0x104a7064u, 0.0f);
    detail::writeGuest<f32>(0x104a7018u, 0.5f);
    detail::writeGuest<f32>(0x104a701cu, 0.5f);
    detail::writeGuest<f32>(0x104a7028u, 1.0f);
    detail::writeGuest<f32>(0x104a7014u, 0.0f);
    detail::writeGuest<f32>(0x104a700cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7004u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a7010u, 0.0f);
    detail::writeGuest<f32>(0x104a7058u, 0.5f);
    detail::writeGuest<f32>(0x104a6ff0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a6ffcu, 0.0f);
    detail::writeGuest<f32>(0x104a7054u, 1.0f);
    detail::writeGuest<f32>(0x104a7050u, 1.0f);
    detail::writeGuest<f32>(0x104a7000u, 0.0f);
    detail::writeGuest<f32>(0x104a7048u, 1.0f);
    detail::writeGuest<f32>(0x104a706cu, 1.0f);
    u32 val_2 = (0x104a0000u + 0x706cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7008u, 1.0f);
    detail::writeGuest<u32>(0x104a6ff8u, 0x8004efu);
    detail::writeGuest<f32>(0x104a703cu, 1.0f);
    detail::writeGuest<f32>(0x104a707cu, 0.0f);
    u32 val_3 = (0x104a0000u + 0x707cu);
    detail::writeGuest<f32>(0x104a704cu, 1.0f);
    detail::writeGuest<f32>(0x104a7044u, 1.0f);
    detail::writeGuest<f32>(0x104a7040u, 1.0f);
    detail::writeGuest<f32>(0x104a7068u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a70f0u, 0.0f);
    detail::writeGuest<f32>(0x104a70ecu, 1.0f);
    detail::writeGuest<f32>(0x104a70a8u, 1.0f);
    detail::writeGuest<f32>(0x104a70a4u, 1.0f);
    detail::writeGuest<f32>(0x104a70a0u, 0.0f);
    detail::writeGuest<f32>(0x104a70d8u, 0.5f);
    detail::writeGuest<f32>(0x104a709cu, 0.0f);
    detail::writeGuest<f32>(0x104a70b8u, 0.5f);
    detail::writeGuest<f32>(0x104a708cu, 0.0f);
    u32 val_4 = (0x104a0000u + 0x708cu);
    detail::writeGuest<f32>(0x104a70dcu, 1.0f);
    u32 val_5 = (0x104a0000u + 0x70dcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a70acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a70ccu, 1.0f);
    detail::writeGuest<f32>(0x104a70d0u, 1.0f);
    detail::writeGuest<f32>(0x104a70d4u, 0.0f);
    detail::writeGuest<f32>(0x104a70fcu, 0.0f);
    u32 val_6 = (0x104a0000u + 0x70fcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a70b0u, 0.0f);
    detail::writeGuest<f32>(0x104a70b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a70f4u, 1.0f);
    detail::writeGuest<f32>(0x104a711cu, 0.0f);
    u32 val_7 = (0x104a0000u + 0x711cu);
    detail::writeGuest<f32>(0x104a7134u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7130u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a712cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a70c8u, 1.0f);
    detail::writeGuest<f32>(0x104a70c0u, 1.0f);
    detail::writeGuest<f32>(0x104a70c4u, 0.0f);
    detail::writeGuest<f32>(0x104a70bcu, 1.0f);
    detail::writeGuest<f32>(0x104a710cu, 0.0f);
    u32 val_8 = (0x104a0000u + 0x710cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a70f8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02197f3c, &action_helper_02197f3c);

ksys::act::ai::ActionBase* action_helper_021988bc(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a7138u, 0x0u);
    detail::writeGuest<f32>(0x104a7170u, 0.5f);
    detail::writeGuest<f32>(0x104a7178u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x7178u);
    detail::writeGuest<f32>(0x104a716cu, 0.5f);
    detail::writeGuest<f32>(0x104a7140u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a71acu, 0.0f);
    detail::writeGuest<f32>(0x104a71a8u, 1.0f);
    detail::writeGuest<f32>(0x104a71b0u, 0.0f);
    detail::writeGuest<f32>(0x104a7164u, 0.5f);
    detail::writeGuest<f32>(0x104a7168u, 0.5f);
    detail::writeGuest<f32>(0x104a7174u, 1.0f);
    detail::writeGuest<f32>(0x104a7160u, 0.0f);
    detail::writeGuest<f32>(0x104a7158u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7150u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a715cu, 0.0f);
    detail::writeGuest<f32>(0x104a71a4u, 0.5f);
    detail::writeGuest<f32>(0x104a713cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a7148u, 0.0f);
    detail::writeGuest<f32>(0x104a71a0u, 1.0f);
    detail::writeGuest<f32>(0x104a719cu, 1.0f);
    detail::writeGuest<f32>(0x104a714cu, 0.0f);
    detail::writeGuest<f32>(0x104a7194u, 1.0f);
    detail::writeGuest<f32>(0x104a71b8u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x71b8u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7154u, 1.0f);
    detail::writeGuest<u32>(0x104a7144u, 0x8004efu);
    detail::writeGuest<f32>(0x104a7188u, 1.0f);
    detail::writeGuest<f32>(0x104a71c8u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x71c8u);
    detail::writeGuest<f32>(0x104a7198u, 1.0f);
    detail::writeGuest<f32>(0x104a7190u, 1.0f);
    detail::writeGuest<f32>(0x104a718cu, 1.0f);
    detail::writeGuest<f32>(0x104a71b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a723cu, 0.0f);
    detail::writeGuest<f32>(0x104a7238u, 1.0f);
    detail::writeGuest<f32>(0x104a71f4u, 1.0f);
    detail::writeGuest<f32>(0x104a71f0u, 1.0f);
    detail::writeGuest<f32>(0x104a71ecu, 0.0f);
    detail::writeGuest<f32>(0x104a7224u, 0.5f);
    detail::writeGuest<f32>(0x104a71e8u, 0.0f);
    detail::writeGuest<f32>(0x104a7204u, 0.5f);
    detail::writeGuest<f32>(0x104a71d8u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x71d8u);
    detail::writeGuest<f32>(0x104a7228u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x7228u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a71f8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7218u, 1.0f);
    detail::writeGuest<f32>(0x104a721cu, 1.0f);
    detail::writeGuest<f32>(0x104a7220u, 0.0f);
    detail::writeGuest<f32>(0x104a7248u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7248u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a71fcu, 0.0f);
    detail::writeGuest<f32>(0x104a7200u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a7240u, 1.0f);
    detail::writeGuest<f32>(0x104a7268u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7268u);
    detail::writeGuest<f32>(0x104a7280u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a727cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7278u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7214u, 1.0f);
    detail::writeGuest<f32>(0x104a720cu, 1.0f);
    detail::writeGuest<f32>(0x104a7210u, 0.0f);
    detail::writeGuest<f32>(0x104a7208u, 1.0f);
    detail::writeGuest<f32>(0x104a7258u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x7258u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7244u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021988bc, &action_helper_021988bc);

ksys::act::ai::ActionBase* action_helper_02199068(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a7284u, 0x0u);
    detail::writeGuest<f32>(0x104a72bcu, 0.5f);
    detail::writeGuest<f32>(0x104a72c4u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x72c4u);
    detail::writeGuest<f32>(0x104a72b8u, 0.5f);
    detail::writeGuest<f32>(0x104a728cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a72f8u, 0.0f);
    detail::writeGuest<f32>(0x104a72f4u, 1.0f);
    detail::writeGuest<f32>(0x104a72fcu, 0.0f);
    detail::writeGuest<f32>(0x104a72b0u, 0.5f);
    detail::writeGuest<f32>(0x104a72b4u, 0.5f);
    detail::writeGuest<f32>(0x104a72c0u, 1.0f);
    detail::writeGuest<f32>(0x104a72acu, 0.0f);
    detail::writeGuest<f32>(0x104a72a4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a729cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a72a8u, 0.0f);
    detail::writeGuest<f32>(0x104a72f0u, 0.5f);
    detail::writeGuest<f32>(0x104a7288u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a7294u, 0.0f);
    detail::writeGuest<f32>(0x104a72ecu, 1.0f);
    detail::writeGuest<f32>(0x104a72e8u, 1.0f);
    detail::writeGuest<f32>(0x104a7298u, 0.0f);
    detail::writeGuest<f32>(0x104a72e0u, 1.0f);
    detail::writeGuest<f32>(0x104a7304u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7304u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a72a0u, 1.0f);
    detail::writeGuest<u32>(0x104a7290u, 0x8004efu);
    detail::writeGuest<f32>(0x104a72d4u, 1.0f);
    detail::writeGuest<f32>(0x104a7314u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7314u);
    detail::writeGuest<f32>(0x104a72e4u, 1.0f);
    detail::writeGuest<f32>(0x104a72dcu, 1.0f);
    detail::writeGuest<f32>(0x104a72d8u, 1.0f);
    detail::writeGuest<f32>(0x104a7300u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7388u, 0.0f);
    detail::writeGuest<f32>(0x104a7384u, 1.0f);
    detail::writeGuest<f32>(0x104a7340u, 1.0f);
    detail::writeGuest<f32>(0x104a733cu, 1.0f);
    detail::writeGuest<f32>(0x104a7338u, 0.0f);
    detail::writeGuest<f32>(0x104a7370u, 0.5f);
    detail::writeGuest<f32>(0x104a7334u, 0.0f);
    detail::writeGuest<f32>(0x104a7350u, 0.5f);
    detail::writeGuest<f32>(0x104a7324u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7324u);
    detail::writeGuest<f32>(0x104a7374u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x7374u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7344u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7364u, 1.0f);
    detail::writeGuest<f32>(0x104a7368u, 1.0f);
    detail::writeGuest<f32>(0x104a736cu, 0.0f);
    detail::writeGuest<f32>(0x104a7394u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7394u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7348u, 0.0f);
    detail::writeGuest<f32>(0x104a734cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a738cu, 1.0f);
    detail::writeGuest<f32>(0x104a73b4u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x73b4u);
    detail::writeGuest<f32>(0x104a73ccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a73c8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a73c4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7360u, 1.0f);
    detail::writeGuest<f32>(0x104a7358u, 1.0f);
    detail::writeGuest<f32>(0x104a735cu, 0.0f);
    detail::writeGuest<f32>(0x104a7354u, 1.0f);
    detail::writeGuest<f32>(0x104a73a4u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x73a4u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7390u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02199068, &action_helper_02199068);

ksys::act::ai::ActionBase* action_helper_021997e8(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a73d0u, 0x0u);
    detail::writeGuest<f32>(0x104a7408u, 0.5f);
    detail::writeGuest<f32>(0x104a7410u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x7410u);
    detail::writeGuest<f32>(0x104a7404u, 0.5f);
    detail::writeGuest<f32>(0x104a73d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7444u, 0.0f);
    detail::writeGuest<f32>(0x104a7440u, 1.0f);
    detail::writeGuest<f32>(0x104a7448u, 0.0f);
    detail::writeGuest<f32>(0x104a73fcu, 0.5f);
    detail::writeGuest<f32>(0x104a7400u, 0.5f);
    detail::writeGuest<f32>(0x104a740cu, 1.0f);
    detail::writeGuest<f32>(0x104a73f8u, 0.0f);
    detail::writeGuest<f32>(0x104a73f0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a73e8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a73f4u, 0.0f);
    detail::writeGuest<f32>(0x104a743cu, 0.5f);
    detail::writeGuest<f32>(0x104a73d4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a73e0u, 0.0f);
    detail::writeGuest<f32>(0x104a7438u, 1.0f);
    detail::writeGuest<f32>(0x104a7434u, 1.0f);
    detail::writeGuest<f32>(0x104a73e4u, 0.0f);
    detail::writeGuest<f32>(0x104a742cu, 1.0f);
    detail::writeGuest<f32>(0x104a7450u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7450u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a73ecu, 1.0f);
    detail::writeGuest<u32>(0x104a73dcu, 0x8004efu);
    detail::writeGuest<f32>(0x104a7420u, 1.0f);
    detail::writeGuest<f32>(0x104a7460u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7460u);
    detail::writeGuest<f32>(0x104a7430u, 1.0f);
    detail::writeGuest<f32>(0x104a7428u, 1.0f);
    detail::writeGuest<f32>(0x104a7424u, 1.0f);
    detail::writeGuest<f32>(0x104a744cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a74d4u, 0.0f);
    detail::writeGuest<f32>(0x104a74d0u, 1.0f);
    detail::writeGuest<f32>(0x104a748cu, 1.0f);
    detail::writeGuest<f32>(0x104a7488u, 1.0f);
    detail::writeGuest<f32>(0x104a7484u, 0.0f);
    detail::writeGuest<f32>(0x104a74bcu, 0.5f);
    detail::writeGuest<f32>(0x104a7480u, 0.0f);
    detail::writeGuest<f32>(0x104a749cu, 0.5f);
    detail::writeGuest<f32>(0x104a7470u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7470u);
    detail::writeGuest<f32>(0x104a74c0u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x74c0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7490u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a74b0u, 1.0f);
    detail::writeGuest<f32>(0x104a74b4u, 1.0f);
    detail::writeGuest<f32>(0x104a74b8u, 0.0f);
    detail::writeGuest<f32>(0x104a74e0u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x74e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7494u, 0.0f);
    detail::writeGuest<f32>(0x104a7498u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a74d8u, 1.0f);
    detail::writeGuest<f32>(0x104a7500u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7500u);
    detail::writeGuest<f32>(0x104a7518u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7514u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7510u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a74acu, 1.0f);
    detail::writeGuest<f32>(0x104a74a4u, 1.0f);
    detail::writeGuest<f32>(0x104a74a8u, 0.0f);
    detail::writeGuest<f32>(0x104a74a0u, 1.0f);
    detail::writeGuest<f32>(0x104a74f0u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x74f0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a74dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021997e8, &action_helper_021997e8);

ksys::act::ai::ActionBase* action_helper_0219c674(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x10487678u);
    u32 val_2 = (0x10480000u + 0x7678u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x1048767cu, 0x1003c354u);
    }
    if (!((param_u1 == 0x1048767cu))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_4 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10040000u + 0xffffc314u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0219c674, &action_helper_0219c674);

ksys::act::ai::ActionBase* action_helper_0219e5f0(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10463f38u);
    u32 res_2 = botw::abi::call<u32>(0x02d497c4u, gval_1);
    if (!((static_cast<s32>(res_2) == 0))) {
        if (param_u1 > 0x2u) {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        } else {
            u32 val_3 = (param_u1 << 1u);
            u32 val_4 = (0x10040000u + 0xffffcdf4u);
            u16 hval_5 = detail::readGuest<u16>((val_3 + val_4));
            u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
            u32 val_7 = (val_6 + static_cast<u32>(hval_5));
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x4);
            u32 res_9 = botw::abi::call<u32>(val_8, res_2);
            if (!((static_cast<s32>(res_9) == 0))) {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
            } else {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            }
        }
    } else {
        detail::setFailed(static_cast<ksys::act::ai::ActionBase*>(param_p0));
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    }
}
BOTW_EXPORT(0x0219e5f0, &action_helper_0219e5f0);

ksys::act::ai::ActionBase* action_helper_0219ed98(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a7584u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x7584u);
    detail::writeGuest<f32>(0x104a7578u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a7580u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a7574u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a757cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a75a4u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x75a4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a7581u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7594u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7594u);
    detail::writeGuest<f32>(0x104a75c0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a75d0u, 1.0f);
    detail::writeGuest<f32>(0x104a75f8u, 0.0f);
    detail::writeGuest<f32>(0x104a75f4u, 1.0f);
    detail::writeGuest<f32>(0x104a75e0u, 0.5f);
    detail::writeGuest<u32>(0x104a7570u, 0x0u);
    detail::writeGuest<f32>(0x104a75fcu, 0.0f);
    detail::writeGuest<f32>(0x104a7600u, 0.5f);
    detail::writeGuest<f32>(0x104a7624u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7624u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a75d4u, 1.0f);
    detail::writeGuest<f32>(0x104a75ccu, 1.0f);
    detail::writeGuest<f32>(0x104a7634u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x7634u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7608u, 1.0f);
    detail::writeGuest<f32>(0x104a760cu, 0.0f);
    detail::writeGuest<f32>(0x104a75d8u, 1.0f);
    detail::writeGuest<f32>(0x104a75dcu, 1.0f);
    detail::writeGuest<f32>(0x104a75c4u, 1.0f);
    detail::writeGuest<f32>(0x104a75c8u, 1.0f);
    detail::writeGuest<f32>(0x104a75bcu, 0.5f);
    detail::writeGuest<f32>(0x104a7610u, 1.0f);
    detail::writeGuest<f32>(0x104a75b8u, 0.5f);
    detail::writeGuest<f32>(0x104a75f0u, 1.0f);
    detail::writeGuest<f32>(0x104a75e4u, 1.0f);
    detail::writeGuest<f32>(0x104a75ecu, 0.0f);
    detail::writeGuest<f32>(0x104a7604u, 0.0f);
    detail::writeGuest<f32>(0x104a75e8u, 0.0f);
    detail::writeGuest<f32>(0x104a7614u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7614u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a7644u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x7644u);
    detail::writeGuest<f32>(0x104a75b4u, 0.5f);
    detail::writeGuest<f32>(0x104a7690u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a769cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a76a4u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x76a4u);
    detail::writeGuest<f32>(0x104a7680u, 0.5f);
    detail::writeGuest<f32>(0x104a76bcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7674u, 1.0f);
    detail::writeGuest<f32>(0x104a7678u, 0.0f);
    detail::writeGuest<f32>(0x104a767cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a76b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a76b4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a7698u, 1.0f);
    detail::writeGuest<f32>(0x104a7694u, 0.0f);
    detail::writeGuest<f32>(0x104a76a0u, 0.5f);
    detail::writeGuest<f32>(0x104a7660u, 0.5f);
    detail::writeGuest<f32>(0x104a7654u, 1.0f);
    detail::writeGuest<f32>(0x104a7658u, 1.0f);
    detail::writeGuest<f32>(0x104a765cu, 0.0f);
    detail::writeGuest<f32>(0x104a768cu, 1.0f);
    detail::writeGuest<f32>(0x104a7688u, 1.0f);
    detail::writeGuest<f32>(0x104a7684u, 0.0f);
    detail::writeGuest<f32>(0x104a7670u, 1.0f);
    detail::writeGuest<f32>(0x104a7664u, 1.0f);
    detail::writeGuest<f32>(0x104a766cu, 1.0f);
    detail::writeGuest<f32>(0x104a7668u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0219ed98, &action_helper_0219ed98);

ksys::act::ai::ActionBase* action_helper_0219fcac(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a76d0u, 0x0u);
    detail::writeGuest<f32>(0x104a7708u, 0.5f);
    detail::writeGuest<f32>(0x104a7710u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x7710u);
    detail::writeGuest<f32>(0x104a7704u, 0.5f);
    detail::writeGuest<f32>(0x104a76d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7744u, 0.0f);
    detail::writeGuest<f32>(0x104a7740u, 1.0f);
    detail::writeGuest<f32>(0x104a7748u, 0.0f);
    detail::writeGuest<f32>(0x104a76fcu, 0.5f);
    detail::writeGuest<f32>(0x104a7700u, 0.5f);
    detail::writeGuest<f32>(0x104a770cu, 1.0f);
    detail::writeGuest<f32>(0x104a76f8u, 0.0f);
    detail::writeGuest<f32>(0x104a76f0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a76e8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a76f4u, 0.0f);
    detail::writeGuest<f32>(0x104a773cu, 0.5f);
    detail::writeGuest<f32>(0x104a76d4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a76e0u, 0.0f);
    detail::writeGuest<f32>(0x104a7738u, 1.0f);
    detail::writeGuest<f32>(0x104a7734u, 1.0f);
    detail::writeGuest<f32>(0x104a76e4u, 0.0f);
    detail::writeGuest<f32>(0x104a772cu, 1.0f);
    detail::writeGuest<f32>(0x104a7750u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7750u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a76ecu, 1.0f);
    detail::writeGuest<u32>(0x104a76dcu, 0x8004efu);
    detail::writeGuest<f32>(0x104a7720u, 1.0f);
    detail::writeGuest<f32>(0x104a7760u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7760u);
    detail::writeGuest<f32>(0x104a7730u, 1.0f);
    detail::writeGuest<f32>(0x104a7728u, 1.0f);
    detail::writeGuest<f32>(0x104a7724u, 1.0f);
    detail::writeGuest<f32>(0x104a774cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a77d4u, 0.0f);
    detail::writeGuest<f32>(0x104a77d0u, 1.0f);
    detail::writeGuest<f32>(0x104a778cu, 1.0f);
    detail::writeGuest<f32>(0x104a7788u, 1.0f);
    detail::writeGuest<f32>(0x104a7784u, 0.0f);
    detail::writeGuest<f32>(0x104a77bcu, 0.5f);
    detail::writeGuest<f32>(0x104a7780u, 0.0f);
    detail::writeGuest<f32>(0x104a779cu, 0.5f);
    detail::writeGuest<f32>(0x104a7770u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7770u);
    detail::writeGuest<f32>(0x104a77c0u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x77c0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7790u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a77b0u, 1.0f);
    detail::writeGuest<f32>(0x104a77b4u, 1.0f);
    detail::writeGuest<f32>(0x104a77b8u, 0.0f);
    detail::writeGuest<f32>(0x104a77e0u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x77e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7794u, 0.0f);
    detail::writeGuest<f32>(0x104a7798u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a77d8u, 1.0f);
    detail::writeGuest<f32>(0x104a7800u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7800u);
    detail::writeGuest<f32>(0x104a7818u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7814u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7810u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a77acu, 1.0f);
    detail::writeGuest<f32>(0x104a77a4u, 1.0f);
    detail::writeGuest<f32>(0x104a77a8u, 0.0f);
    detail::writeGuest<f32>(0x104a77a0u, 1.0f);
    detail::writeGuest<f32>(0x104a77f0u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x77f0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a77dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0219fcac, &action_helper_0219fcac);

ksys::act::ai::ActionBase* action_helper_021a0bcc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a7830u, 0.0f);
    u32 val_1 = (0x104a0000u + 0x7830u);
    detail::writeGuest<f32>(0x104a7824u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a782cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a7820u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a7828u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a7850u, 0.5f);
    u32 val_2 = (0x104a0000u + 0x7850u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a782du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7840u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7840u);
    detail::writeGuest<f32>(0x104a786cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a787cu, 1.0f);
    detail::writeGuest<f32>(0x104a78a4u, 0.0f);
    detail::writeGuest<f32>(0x104a78a0u, 1.0f);
    detail::writeGuest<f32>(0x104a788cu, 0.5f);
    detail::writeGuest<u32>(0x104a781cu, 0x0u);
    detail::writeGuest<f32>(0x104a78a8u, 0.0f);
    detail::writeGuest<f32>(0x104a78acu, 0.5f);
    detail::writeGuest<f32>(0x104a78d0u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x78d0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7880u, 1.0f);
    detail::writeGuest<f32>(0x104a7878u, 1.0f);
    detail::writeGuest<f32>(0x104a78e0u, 0.0f);
    u32 val_5 = (0x104a0000u + 0x78e0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a78b4u, 1.0f);
    detail::writeGuest<f32>(0x104a78b8u, 0.0f);
    detail::writeGuest<f32>(0x104a7884u, 1.0f);
    detail::writeGuest<f32>(0x104a7888u, 1.0f);
    detail::writeGuest<f32>(0x104a7870u, 1.0f);
    detail::writeGuest<f32>(0x104a7874u, 1.0f);
    detail::writeGuest<f32>(0x104a7868u, 0.5f);
    detail::writeGuest<f32>(0x104a78bcu, 1.0f);
    detail::writeGuest<f32>(0x104a7864u, 0.5f);
    detail::writeGuest<f32>(0x104a789cu, 1.0f);
    detail::writeGuest<f32>(0x104a7890u, 1.0f);
    detail::writeGuest<f32>(0x104a7898u, 0.0f);
    detail::writeGuest<f32>(0x104a78b0u, 0.0f);
    detail::writeGuest<f32>(0x104a7894u, 0.0f);
    detail::writeGuest<f32>(0x104a78c0u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x78c0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a78f0u, 1.0f);
    u32 val_7 = (0x104a0000u + 0x78f0u);
    detail::writeGuest<f32>(0x104a7860u, 0.5f);
    detail::writeGuest<f32>(0x104a793cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7948u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a7950u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x7950u);
    detail::writeGuest<f32>(0x104a792cu, 0.5f);
    detail::writeGuest<f32>(0x104a7968u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7920u, 1.0f);
    detail::writeGuest<f32>(0x104a7924u, 0.0f);
    detail::writeGuest<f32>(0x104a7928u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7964u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7960u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a7944u, 1.0f);
    detail::writeGuest<f32>(0x104a7940u, 0.0f);
    detail::writeGuest<f32>(0x104a794cu, 0.5f);
    detail::writeGuest<f32>(0x104a790cu, 0.5f);
    detail::writeGuest<f32>(0x104a7900u, 1.0f);
    detail::writeGuest<f32>(0x104a7904u, 1.0f);
    detail::writeGuest<f32>(0x104a7908u, 0.0f);
    detail::writeGuest<f32>(0x104a7938u, 1.0f);
    detail::writeGuest<f32>(0x104a7934u, 1.0f);
    detail::writeGuest<f32>(0x104a7930u, 0.0f);
    detail::writeGuest<f32>(0x104a791cu, 1.0f);
    detail::writeGuest<f32>(0x104a7910u, 1.0f);
    detail::writeGuest<f32>(0x104a7918u, 1.0f);
    detail::writeGuest<f32>(0x104a7914u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a0bcc, &action_helper_021a0bcc);

ksys::act::ai::ActionBase* action_helper_021a21c8(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a798cu, 0x0u);
    detail::writeGuest<f32>(0x104a79c4u, 0.5f);
    detail::writeGuest<f32>(0x104a79ccu, 0.5f);
    u32 val_1 = (0x104a0000u + 0x79ccu);
    detail::writeGuest<f32>(0x104a79c0u, 0.5f);
    detail::writeGuest<f32>(0x104a7994u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7a00u, 0.0f);
    detail::writeGuest<f32>(0x104a79fcu, 1.0f);
    detail::writeGuest<f32>(0x104a7a04u, 0.0f);
    detail::writeGuest<f32>(0x104a79b8u, 0.5f);
    detail::writeGuest<f32>(0x104a79bcu, 0.5f);
    detail::writeGuest<f32>(0x104a79c8u, 1.0f);
    detail::writeGuest<f32>(0x104a79b4u, 0.0f);
    detail::writeGuest<f32>(0x104a79acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a79a4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a79b0u, 0.0f);
    detail::writeGuest<f32>(0x104a79f8u, 0.5f);
    detail::writeGuest<f32>(0x104a7990u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a799cu, 0.0f);
    detail::writeGuest<f32>(0x104a79f4u, 1.0f);
    detail::writeGuest<f32>(0x104a79f0u, 1.0f);
    detail::writeGuest<f32>(0x104a79a0u, 0.0f);
    detail::writeGuest<f32>(0x104a79e8u, 1.0f);
    detail::writeGuest<f32>(0x104a7a0cu, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7a0cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a79a8u, 1.0f);
    detail::writeGuest<u32>(0x104a7998u, 0x8004efu);
    detail::writeGuest<f32>(0x104a79dcu, 1.0f);
    detail::writeGuest<f32>(0x104a7a1cu, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7a1cu);
    detail::writeGuest<f32>(0x104a79ecu, 1.0f);
    detail::writeGuest<f32>(0x104a79e4u, 1.0f);
    detail::writeGuest<f32>(0x104a79e0u, 1.0f);
    detail::writeGuest<f32>(0x104a7a08u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7a90u, 0.0f);
    detail::writeGuest<f32>(0x104a7a8cu, 1.0f);
    detail::writeGuest<f32>(0x104a7a48u, 1.0f);
    detail::writeGuest<f32>(0x104a7a44u, 1.0f);
    detail::writeGuest<f32>(0x104a7a40u, 0.0f);
    detail::writeGuest<f32>(0x104a7a78u, 0.5f);
    detail::writeGuest<f32>(0x104a7a3cu, 0.0f);
    detail::writeGuest<f32>(0x104a7a58u, 0.5f);
    detail::writeGuest<f32>(0x104a7a2cu, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7a2cu);
    detail::writeGuest<f32>(0x104a7a7cu, 1.0f);
    u32 val_5 = (0x104a0000u + 0x7a7cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7a4cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7a6cu, 1.0f);
    detail::writeGuest<f32>(0x104a7a70u, 1.0f);
    detail::writeGuest<f32>(0x104a7a74u, 0.0f);
    detail::writeGuest<f32>(0x104a7a9cu, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7a9cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7a50u, 0.0f);
    detail::writeGuest<f32>(0x104a7a54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a7a94u, 1.0f);
    detail::writeGuest<f32>(0x104a7abcu, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7abcu);
    detail::writeGuest<f32>(0x104a7ad4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7ad0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7accu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7a68u, 1.0f);
    detail::writeGuest<f32>(0x104a7a60u, 1.0f);
    detail::writeGuest<f32>(0x104a7a64u, 0.0f);
    detail::writeGuest<f32>(0x104a7a5cu, 1.0f);
    detail::writeGuest<f32>(0x104a7aacu, 0.0f);
    u32 val_8 = (0x104a0000u + 0x7aacu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7a98u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a21c8, &action_helper_021a21c8);

ksys::act::ai::ActionBase* action_helper_021a2624(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a7ad8u, 0x0u);
    detail::writeGuest<f32>(0x104a7b10u, 0.5f);
    detail::writeGuest<f32>(0x104a7b18u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x7b18u);
    detail::writeGuest<f32>(0x104a7b0cu, 0.5f);
    detail::writeGuest<f32>(0x104a7ae0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7b4cu, 0.0f);
    detail::writeGuest<f32>(0x104a7b48u, 1.0f);
    detail::writeGuest<f32>(0x104a7b50u, 0.0f);
    detail::writeGuest<f32>(0x104a7b04u, 0.5f);
    detail::writeGuest<f32>(0x104a7b08u, 0.5f);
    detail::writeGuest<f32>(0x104a7b14u, 1.0f);
    detail::writeGuest<f32>(0x104a7b00u, 0.0f);
    detail::writeGuest<f32>(0x104a7af8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7af0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a7afcu, 0.0f);
    detail::writeGuest<f32>(0x104a7b44u, 0.5f);
    detail::writeGuest<f32>(0x104a7adcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a7ae8u, 0.0f);
    detail::writeGuest<f32>(0x104a7b40u, 1.0f);
    detail::writeGuest<f32>(0x104a7b3cu, 1.0f);
    detail::writeGuest<f32>(0x104a7aecu, 0.0f);
    detail::writeGuest<f32>(0x104a7b34u, 1.0f);
    detail::writeGuest<f32>(0x104a7b58u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7b58u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7af4u, 1.0f);
    detail::writeGuest<u32>(0x104a7ae4u, 0x8004efu);
    detail::writeGuest<f32>(0x104a7b28u, 1.0f);
    detail::writeGuest<f32>(0x104a7b68u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7b68u);
    detail::writeGuest<f32>(0x104a7b38u, 1.0f);
    detail::writeGuest<f32>(0x104a7b30u, 1.0f);
    detail::writeGuest<f32>(0x104a7b2cu, 1.0f);
    detail::writeGuest<f32>(0x104a7b54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7bdcu, 0.0f);
    detail::writeGuest<f32>(0x104a7bd8u, 1.0f);
    detail::writeGuest<f32>(0x104a7b94u, 1.0f);
    detail::writeGuest<f32>(0x104a7b90u, 1.0f);
    detail::writeGuest<f32>(0x104a7b8cu, 0.0f);
    detail::writeGuest<f32>(0x104a7bc4u, 0.5f);
    detail::writeGuest<f32>(0x104a7b88u, 0.0f);
    detail::writeGuest<f32>(0x104a7ba4u, 0.5f);
    detail::writeGuest<f32>(0x104a7b78u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7b78u);
    detail::writeGuest<f32>(0x104a7bc8u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x7bc8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7b98u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7bb8u, 1.0f);
    detail::writeGuest<f32>(0x104a7bbcu, 1.0f);
    detail::writeGuest<f32>(0x104a7bc0u, 0.0f);
    detail::writeGuest<f32>(0x104a7be8u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7be8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7b9cu, 0.0f);
    detail::writeGuest<f32>(0x104a7ba0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a7be0u, 1.0f);
    detail::writeGuest<f32>(0x104a7c08u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7c08u);
    detail::writeGuest<f32>(0x104a7c20u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7c1cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7c18u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7bb4u, 1.0f);
    detail::writeGuest<f32>(0x104a7bacu, 1.0f);
    detail::writeGuest<f32>(0x104a7bb0u, 0.0f);
    detail::writeGuest<f32>(0x104a7ba8u, 1.0f);
    detail::writeGuest<f32>(0x104a7bf8u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x7bf8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7be4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a2624, &action_helper_021a2624);

ksys::act::ai::ActionBase* action_helper_021a2a80(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a7c24u, 0x0u);
    detail::writeGuest<f32>(0x104a7c5cu, 0.5f);
    detail::writeGuest<f32>(0x104a7c64u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x7c64u);
    detail::writeGuest<f32>(0x104a7c58u, 0.5f);
    detail::writeGuest<f32>(0x104a7c2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7c98u, 0.0f);
    detail::writeGuest<f32>(0x104a7c94u, 1.0f);
    detail::writeGuest<f32>(0x104a7c9cu, 0.0f);
    detail::writeGuest<f32>(0x104a7c50u, 0.5f);
    detail::writeGuest<f32>(0x104a7c54u, 0.5f);
    detail::writeGuest<f32>(0x104a7c60u, 1.0f);
    detail::writeGuest<f32>(0x104a7c4cu, 0.0f);
    detail::writeGuest<f32>(0x104a7c44u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7c3cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a7c48u, 0.0f);
    detail::writeGuest<f32>(0x104a7c90u, 0.5f);
    detail::writeGuest<f32>(0x104a7c28u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a7c34u, 0.0f);
    detail::writeGuest<f32>(0x104a7c8cu, 1.0f);
    detail::writeGuest<f32>(0x104a7c88u, 1.0f);
    detail::writeGuest<f32>(0x104a7c38u, 0.0f);
    detail::writeGuest<f32>(0x104a7c80u, 1.0f);
    detail::writeGuest<f32>(0x104a7ca4u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7ca4u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7c40u, 1.0f);
    detail::writeGuest<u32>(0x104a7c30u, 0x8004efu);
    detail::writeGuest<f32>(0x104a7c74u, 1.0f);
    detail::writeGuest<f32>(0x104a7cb4u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7cb4u);
    detail::writeGuest<f32>(0x104a7c84u, 1.0f);
    detail::writeGuest<f32>(0x104a7c7cu, 1.0f);
    detail::writeGuest<f32>(0x104a7c78u, 1.0f);
    detail::writeGuest<f32>(0x104a7ca0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7d28u, 0.0f);
    detail::writeGuest<f32>(0x104a7d24u, 1.0f);
    detail::writeGuest<f32>(0x104a7ce0u, 1.0f);
    detail::writeGuest<f32>(0x104a7cdcu, 1.0f);
    detail::writeGuest<f32>(0x104a7cd8u, 0.0f);
    detail::writeGuest<f32>(0x104a7d10u, 0.5f);
    detail::writeGuest<f32>(0x104a7cd4u, 0.0f);
    detail::writeGuest<f32>(0x104a7cf0u, 0.5f);
    detail::writeGuest<f32>(0x104a7cc4u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7cc4u);
    detail::writeGuest<f32>(0x104a7d14u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x7d14u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7ce4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7d04u, 1.0f);
    detail::writeGuest<f32>(0x104a7d08u, 1.0f);
    detail::writeGuest<f32>(0x104a7d0cu, 0.0f);
    detail::writeGuest<f32>(0x104a7d34u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7d34u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7ce8u, 0.0f);
    detail::writeGuest<f32>(0x104a7cecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a7d2cu, 1.0f);
    detail::writeGuest<f32>(0x104a7d54u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7d54u);
    detail::writeGuest<f32>(0x104a7d6cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7d68u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7d64u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7d00u, 1.0f);
    detail::writeGuest<f32>(0x104a7cf8u, 1.0f);
    detail::writeGuest<f32>(0x104a7cfcu, 0.0f);
    detail::writeGuest<f32>(0x104a7cf4u, 1.0f);
    detail::writeGuest<f32>(0x104a7d44u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x7d44u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7d30u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a2a80, &action_helper_021a2a80);

ksys::act::ai::ActionBase* action_helper_021a2edc(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a7d70u, 0x0u);
    detail::writeGuest<f32>(0x104a7da8u, 0.5f);
    detail::writeGuest<f32>(0x104a7db0u, 0.5f);
    u32 val_1 = (0x104a0000u + 0x7db0u);
    detail::writeGuest<f32>(0x104a7da4u, 0.5f);
    detail::writeGuest<f32>(0x104a7d78u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7de4u, 0.0f);
    detail::writeGuest<f32>(0x104a7de0u, 1.0f);
    detail::writeGuest<f32>(0x104a7de8u, 0.0f);
    detail::writeGuest<f32>(0x104a7d9cu, 0.5f);
    detail::writeGuest<f32>(0x104a7da0u, 0.5f);
    detail::writeGuest<f32>(0x104a7dacu, 1.0f);
    detail::writeGuest<f32>(0x104a7d98u, 0.0f);
    detail::writeGuest<f32>(0x104a7d90u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7d88u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a7d94u, 0.0f);
    detail::writeGuest<f32>(0x104a7ddcu, 0.5f);
    detail::writeGuest<f32>(0x104a7d74u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a7d80u, 0.0f);
    detail::writeGuest<f32>(0x104a7dd8u, 1.0f);
    detail::writeGuest<f32>(0x104a7dd4u, 1.0f);
    detail::writeGuest<f32>(0x104a7d84u, 0.0f);
    detail::writeGuest<f32>(0x104a7dccu, 1.0f);
    detail::writeGuest<f32>(0x104a7df0u, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7df0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7d8cu, 1.0f);
    detail::writeGuest<u32>(0x104a7d7cu, 0x8004efu);
    detail::writeGuest<f32>(0x104a7dc0u, 1.0f);
    detail::writeGuest<f32>(0x104a7e00u, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7e00u);
    detail::writeGuest<f32>(0x104a7dd0u, 1.0f);
    detail::writeGuest<f32>(0x104a7dc8u, 1.0f);
    detail::writeGuest<f32>(0x104a7dc4u, 1.0f);
    detail::writeGuest<f32>(0x104a7decu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7e74u, 0.0f);
    detail::writeGuest<f32>(0x104a7e70u, 1.0f);
    detail::writeGuest<f32>(0x104a7e2cu, 1.0f);
    detail::writeGuest<f32>(0x104a7e28u, 1.0f);
    detail::writeGuest<f32>(0x104a7e24u, 0.0f);
    detail::writeGuest<f32>(0x104a7e5cu, 0.5f);
    detail::writeGuest<f32>(0x104a7e20u, 0.0f);
    detail::writeGuest<f32>(0x104a7e3cu, 0.5f);
    detail::writeGuest<f32>(0x104a7e10u, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7e10u);
    detail::writeGuest<f32>(0x104a7e60u, 1.0f);
    u32 val_5 = (0x104a0000u + 0x7e60u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7e30u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7e50u, 1.0f);
    detail::writeGuest<f32>(0x104a7e54u, 1.0f);
    detail::writeGuest<f32>(0x104a7e58u, 0.0f);
    detail::writeGuest<f32>(0x104a7e80u, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7e80u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7e34u, 0.0f);
    detail::writeGuest<f32>(0x104a7e38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a7e78u, 1.0f);
    detail::writeGuest<f32>(0x104a7ea0u, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7ea0u);
    detail::writeGuest<f32>(0x104a7eb8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7eb4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7eb0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7e4cu, 1.0f);
    detail::writeGuest<f32>(0x104a7e44u, 1.0f);
    detail::writeGuest<f32>(0x104a7e48u, 0.0f);
    detail::writeGuest<f32>(0x104a7e40u, 1.0f);
    detail::writeGuest<f32>(0x104a7e90u, 0.0f);
    u32 val_8 = (0x104a0000u + 0x7e90u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7e7cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a2edc, &action_helper_021a2edc);

ksys::act::ai::ActionBase* action_helper_021a3338(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a7ebcu, 0x0u);
    detail::writeGuest<f32>(0x104a7ef4u, 0.5f);
    detail::writeGuest<f32>(0x104a7efcu, 0.5f);
    u32 val_1 = (0x104a0000u + 0x7efcu);
    detail::writeGuest<f32>(0x104a7ef0u, 0.5f);
    detail::writeGuest<f32>(0x104a7ec4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7f30u, 0.0f);
    detail::writeGuest<f32>(0x104a7f2cu, 1.0f);
    detail::writeGuest<f32>(0x104a7f34u, 0.0f);
    detail::writeGuest<f32>(0x104a7ee8u, 0.5f);
    detail::writeGuest<f32>(0x104a7eecu, 0.5f);
    detail::writeGuest<f32>(0x104a7ef8u, 1.0f);
    detail::writeGuest<f32>(0x104a7ee4u, 0.0f);
    detail::writeGuest<f32>(0x104a7edcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7ed4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a7ee0u, 0.0f);
    detail::writeGuest<f32>(0x104a7f28u, 0.5f);
    detail::writeGuest<f32>(0x104a7ec0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a7eccu, 0.0f);
    detail::writeGuest<f32>(0x104a7f24u, 1.0f);
    detail::writeGuest<f32>(0x104a7f20u, 1.0f);
    detail::writeGuest<f32>(0x104a7ed0u, 0.0f);
    detail::writeGuest<f32>(0x104a7f18u, 1.0f);
    detail::writeGuest<f32>(0x104a7f3cu, 1.0f);
    u32 val_2 = (0x104a0000u + 0x7f3cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a7ed8u, 1.0f);
    detail::writeGuest<u32>(0x104a7ec8u, 0x8004efu);
    detail::writeGuest<f32>(0x104a7f0cu, 1.0f);
    detail::writeGuest<f32>(0x104a7f4cu, 0.0f);
    u32 val_3 = (0x104a0000u + 0x7f4cu);
    detail::writeGuest<f32>(0x104a7f1cu, 1.0f);
    detail::writeGuest<f32>(0x104a7f14u, 1.0f);
    detail::writeGuest<f32>(0x104a7f10u, 1.0f);
    detail::writeGuest<f32>(0x104a7f38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7fc0u, 0.0f);
    detail::writeGuest<f32>(0x104a7fbcu, 1.0f);
    detail::writeGuest<f32>(0x104a7f78u, 1.0f);
    detail::writeGuest<f32>(0x104a7f74u, 1.0f);
    detail::writeGuest<f32>(0x104a7f70u, 0.0f);
    detail::writeGuest<f32>(0x104a7fa8u, 0.5f);
    detail::writeGuest<f32>(0x104a7f6cu, 0.0f);
    detail::writeGuest<f32>(0x104a7f88u, 0.5f);
    detail::writeGuest<f32>(0x104a7f5cu, 0.0f);
    u32 val_4 = (0x104a0000u + 0x7f5cu);
    detail::writeGuest<f32>(0x104a7facu, 1.0f);
    u32 val_5 = (0x104a0000u + 0x7facu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a7f7cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7f9cu, 1.0f);
    detail::writeGuest<f32>(0x104a7fa0u, 1.0f);
    detail::writeGuest<f32>(0x104a7fa4u, 0.0f);
    detail::writeGuest<f32>(0x104a7fccu, 0.0f);
    u32 val_6 = (0x104a0000u + 0x7fccu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a7f80u, 0.0f);
    detail::writeGuest<f32>(0x104a7f84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a7fc4u, 1.0f);
    detail::writeGuest<f32>(0x104a7fecu, 0.0f);
    u32 val_7 = (0x104a0000u + 0x7fecu);
    detail::writeGuest<f32>(0x104a8004u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8000u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7ffcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a7f98u, 1.0f);
    detail::writeGuest<f32>(0x104a7f90u, 1.0f);
    detail::writeGuest<f32>(0x104a7f94u, 0.0f);
    detail::writeGuest<f32>(0x104a7f8cu, 1.0f);
    detail::writeGuest<f32>(0x104a7fdcu, 0.0f);
    u32 val_8 = (0x104a0000u + 0x7fdcu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a7fc8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a3338, &action_helper_021a3338);

ksys::act::ai::ActionBase* action_helper_021a41f4(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a8028u, 0x0u);
    detail::writeGuest<f32>(0x104a8060u, 0.5f);
    detail::writeGuest<f32>(0x104a8068u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff8068u);
    detail::writeGuest<f32>(0x104a805cu, 0.5f);
    detail::writeGuest<f32>(0x104a8030u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a809cu, 0.0f);
    detail::writeGuest<f32>(0x104a8098u, 1.0f);
    detail::writeGuest<f32>(0x104a80a0u, 0.0f);
    detail::writeGuest<f32>(0x104a8054u, 0.5f);
    detail::writeGuest<f32>(0x104a8058u, 0.5f);
    detail::writeGuest<f32>(0x104a8064u, 1.0f);
    detail::writeGuest<f32>(0x104a8050u, 0.0f);
    detail::writeGuest<f32>(0x104a8048u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8040u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a804cu, 0.0f);
    detail::writeGuest<f32>(0x104a8094u, 0.5f);
    detail::writeGuest<f32>(0x104a802cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a8038u, 0.0f);
    detail::writeGuest<f32>(0x104a8090u, 1.0f);
    detail::writeGuest<f32>(0x104a808cu, 1.0f);
    detail::writeGuest<f32>(0x104a803cu, 0.0f);
    detail::writeGuest<f32>(0x104a8084u, 1.0f);
    detail::writeGuest<f32>(0x104a80a8u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff80a8u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a8044u, 1.0f);
    detail::writeGuest<u32>(0x104a8034u, 0x8004efu);
    detail::writeGuest<f32>(0x104a8078u, 1.0f);
    detail::writeGuest<f32>(0x104a80b8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff80b8u);
    detail::writeGuest<f32>(0x104a8088u, 1.0f);
    detail::writeGuest<f32>(0x104a8080u, 1.0f);
    detail::writeGuest<f32>(0x104a807cu, 1.0f);
    detail::writeGuest<f32>(0x104a80a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a812cu, 0.0f);
    detail::writeGuest<f32>(0x104a8128u, 1.0f);
    detail::writeGuest<f32>(0x104a80e4u, 1.0f);
    detail::writeGuest<f32>(0x104a80e0u, 1.0f);
    detail::writeGuest<f32>(0x104a80dcu, 0.0f);
    detail::writeGuest<f32>(0x104a8114u, 0.5f);
    detail::writeGuest<f32>(0x104a80d8u, 0.0f);
    detail::writeGuest<f32>(0x104a80f4u, 0.5f);
    detail::writeGuest<f32>(0x104a80c8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff80c8u);
    detail::writeGuest<f32>(0x104a8118u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff8118u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a80e8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8108u, 1.0f);
    detail::writeGuest<f32>(0x104a810cu, 1.0f);
    detail::writeGuest<f32>(0x104a8110u, 0.0f);
    detail::writeGuest<f32>(0x104a8138u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff8138u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a80ecu, 0.0f);
    detail::writeGuest<f32>(0x104a80f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a8130u, 1.0f);
    detail::writeGuest<f32>(0x104a8158u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff8158u);
    detail::writeGuest<f32>(0x104a8170u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a816cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8168u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8104u, 1.0f);
    detail::writeGuest<f32>(0x104a80fcu, 1.0f);
    detail::writeGuest<f32>(0x104a8100u, 0.0f);
    detail::writeGuest<f32>(0x104a80f8u, 1.0f);
    detail::writeGuest<f32>(0x104a8148u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff8148u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8134u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a41f4, &action_helper_021a41f4);

ksys::act::ai::ActionBase* action_helper_021a7888(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a81c0u, 0x0u);
    detail::writeGuest<f32>(0x104a81f8u, 0.5f);
    detail::writeGuest<f32>(0x104a8200u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff8200u);
    detail::writeGuest<f32>(0x104a81f4u, 0.5f);
    detail::writeGuest<f32>(0x104a81c8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8234u, 0.0f);
    detail::writeGuest<f32>(0x104a8230u, 1.0f);
    detail::writeGuest<f32>(0x104a8238u, 0.0f);
    detail::writeGuest<f32>(0x104a81ecu, 0.5f);
    detail::writeGuest<f32>(0x104a81f0u, 0.5f);
    detail::writeGuest<f32>(0x104a81fcu, 1.0f);
    detail::writeGuest<f32>(0x104a81e8u, 0.0f);
    detail::writeGuest<f32>(0x104a81e0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a81d8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a81e4u, 0.0f);
    detail::writeGuest<f32>(0x104a822cu, 0.5f);
    detail::writeGuest<f32>(0x104a81c4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a81d0u, 0.0f);
    detail::writeGuest<f32>(0x104a8228u, 1.0f);
    detail::writeGuest<f32>(0x104a8224u, 1.0f);
    detail::writeGuest<f32>(0x104a81d4u, 0.0f);
    detail::writeGuest<f32>(0x104a821cu, 1.0f);
    detail::writeGuest<f32>(0x104a8240u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff8240u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a81dcu, 1.0f);
    detail::writeGuest<u32>(0x104a81ccu, 0x8004efu);
    detail::writeGuest<f32>(0x104a8210u, 1.0f);
    detail::writeGuest<f32>(0x104a8250u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff8250u);
    detail::writeGuest<f32>(0x104a8220u, 1.0f);
    detail::writeGuest<f32>(0x104a8218u, 1.0f);
    detail::writeGuest<f32>(0x104a8214u, 1.0f);
    detail::writeGuest<f32>(0x104a823cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a82c4u, 0.0f);
    detail::writeGuest<f32>(0x104a82c0u, 1.0f);
    detail::writeGuest<f32>(0x104a827cu, 1.0f);
    detail::writeGuest<f32>(0x104a8278u, 1.0f);
    detail::writeGuest<f32>(0x104a8274u, 0.0f);
    detail::writeGuest<f32>(0x104a82acu, 0.5f);
    detail::writeGuest<f32>(0x104a8270u, 0.0f);
    detail::writeGuest<f32>(0x104a828cu, 0.5f);
    detail::writeGuest<f32>(0x104a8260u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff8260u);
    detail::writeGuest<f32>(0x104a82b0u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff82b0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8280u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a82a0u, 1.0f);
    detail::writeGuest<f32>(0x104a82a4u, 1.0f);
    detail::writeGuest<f32>(0x104a82a8u, 0.0f);
    detail::writeGuest<f32>(0x104a82d0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff82d0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8284u, 0.0f);
    detail::writeGuest<f32>(0x104a8288u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a82c8u, 1.0f);
    detail::writeGuest<f32>(0x104a82f0u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff82f0u);
    detail::writeGuest<f32>(0x104a8308u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8304u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8300u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a829cu, 1.0f);
    detail::writeGuest<f32>(0x104a8294u, 1.0f);
    detail::writeGuest<f32>(0x104a8298u, 0.0f);
    detail::writeGuest<f32>(0x104a8290u, 1.0f);
    detail::writeGuest<f32>(0x104a82e0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff82e0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a82ccu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a7888, &action_helper_021a7888);

ksys::act::ai::ActionBase* action_helper_021a8008(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a830cu, 0x0u);
    detail::writeGuest<f32>(0x104a8344u, 0.5f);
    detail::writeGuest<f32>(0x104a834cu, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff834cu);
    detail::writeGuest<f32>(0x104a8340u, 0.5f);
    detail::writeGuest<f32>(0x104a8314u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8380u, 0.0f);
    detail::writeGuest<f32>(0x104a837cu, 1.0f);
    detail::writeGuest<f32>(0x104a8384u, 0.0f);
    detail::writeGuest<f32>(0x104a8338u, 0.5f);
    detail::writeGuest<f32>(0x104a833cu, 0.5f);
    detail::writeGuest<f32>(0x104a8348u, 1.0f);
    detail::writeGuest<f32>(0x104a8334u, 0.0f);
    detail::writeGuest<f32>(0x104a832cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8324u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a8330u, 0.0f);
    detail::writeGuest<f32>(0x104a8378u, 0.5f);
    detail::writeGuest<f32>(0x104a8310u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a831cu, 0.0f);
    detail::writeGuest<f32>(0x104a8374u, 1.0f);
    detail::writeGuest<f32>(0x104a8370u, 1.0f);
    detail::writeGuest<f32>(0x104a8320u, 0.0f);
    detail::writeGuest<f32>(0x104a8368u, 1.0f);
    detail::writeGuest<f32>(0x104a838cu, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff838cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a8328u, 1.0f);
    detail::writeGuest<u32>(0x104a8318u, 0x8004efu);
    detail::writeGuest<f32>(0x104a835cu, 1.0f);
    detail::writeGuest<f32>(0x104a839cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff839cu);
    detail::writeGuest<f32>(0x104a836cu, 1.0f);
    detail::writeGuest<f32>(0x104a8364u, 1.0f);
    detail::writeGuest<f32>(0x104a8360u, 1.0f);
    detail::writeGuest<f32>(0x104a8388u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8410u, 0.0f);
    detail::writeGuest<f32>(0x104a840cu, 1.0f);
    detail::writeGuest<f32>(0x104a83c8u, 1.0f);
    detail::writeGuest<f32>(0x104a83c4u, 1.0f);
    detail::writeGuest<f32>(0x104a83c0u, 0.0f);
    detail::writeGuest<f32>(0x104a83f8u, 0.5f);
    detail::writeGuest<f32>(0x104a83bcu, 0.0f);
    detail::writeGuest<f32>(0x104a83d8u, 0.5f);
    detail::writeGuest<f32>(0x104a83acu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff83acu);
    detail::writeGuest<f32>(0x104a83fcu, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff83fcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a83ccu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a83ecu, 1.0f);
    detail::writeGuest<f32>(0x104a83f0u, 1.0f);
    detail::writeGuest<f32>(0x104a83f4u, 0.0f);
    detail::writeGuest<f32>(0x104a841cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff841cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a83d0u, 0.0f);
    detail::writeGuest<f32>(0x104a83d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a8414u, 1.0f);
    detail::writeGuest<f32>(0x104a843cu, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff843cu);
    detail::writeGuest<f32>(0x104a8454u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8450u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a844cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a83e8u, 1.0f);
    detail::writeGuest<f32>(0x104a83e0u, 1.0f);
    detail::writeGuest<f32>(0x104a83e4u, 0.0f);
    detail::writeGuest<f32>(0x104a83dcu, 1.0f);
    detail::writeGuest<f32>(0x104a842cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff842cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8418u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a8008, &action_helper_021a8008);

ksys::act::ai::ActionBase* action_helper_021a87d8(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a8458u, 0x0u);
    detail::writeGuest<f32>(0x104a8490u, 0.5f);
    detail::writeGuest<f32>(0x104a8498u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff8498u);
    detail::writeGuest<f32>(0x104a848cu, 0.5f);
    detail::writeGuest<f32>(0x104a8460u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a84ccu, 0.0f);
    detail::writeGuest<f32>(0x104a84c8u, 1.0f);
    detail::writeGuest<f32>(0x104a84d0u, 0.0f);
    detail::writeGuest<f32>(0x104a8484u, 0.5f);
    detail::writeGuest<f32>(0x104a8488u, 0.5f);
    detail::writeGuest<f32>(0x104a8494u, 1.0f);
    detail::writeGuest<f32>(0x104a8480u, 0.0f);
    detail::writeGuest<f32>(0x104a8478u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8470u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a847cu, 0.0f);
    detail::writeGuest<f32>(0x104a84c4u, 0.5f);
    detail::writeGuest<f32>(0x104a845cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a8468u, 0.0f);
    detail::writeGuest<f32>(0x104a84c0u, 1.0f);
    detail::writeGuest<f32>(0x104a84bcu, 1.0f);
    detail::writeGuest<f32>(0x104a846cu, 0.0f);
    detail::writeGuest<f32>(0x104a84b4u, 1.0f);
    detail::writeGuest<f32>(0x104a84d8u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff84d8u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a8474u, 1.0f);
    detail::writeGuest<u32>(0x104a8464u, 0x8004efu);
    detail::writeGuest<f32>(0x104a84a8u, 1.0f);
    detail::writeGuest<f32>(0x104a84e8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff84e8u);
    detail::writeGuest<f32>(0x104a84b8u, 1.0f);
    detail::writeGuest<f32>(0x104a84b0u, 1.0f);
    detail::writeGuest<f32>(0x104a84acu, 1.0f);
    detail::writeGuest<f32>(0x104a84d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a855cu, 0.0f);
    detail::writeGuest<f32>(0x104a8558u, 1.0f);
    detail::writeGuest<f32>(0x104a8514u, 1.0f);
    detail::writeGuest<f32>(0x104a8510u, 1.0f);
    detail::writeGuest<f32>(0x104a850cu, 0.0f);
    detail::writeGuest<f32>(0x104a8544u, 0.5f);
    detail::writeGuest<f32>(0x104a8508u, 0.0f);
    detail::writeGuest<f32>(0x104a8524u, 0.5f);
    detail::writeGuest<f32>(0x104a84f8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff84f8u);
    detail::writeGuest<f32>(0x104a8548u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff8548u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8518u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8538u, 1.0f);
    detail::writeGuest<f32>(0x104a853cu, 1.0f);
    detail::writeGuest<f32>(0x104a8540u, 0.0f);
    detail::writeGuest<f32>(0x104a8568u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff8568u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a851cu, 0.0f);
    detail::writeGuest<f32>(0x104a8520u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a8560u, 1.0f);
    detail::writeGuest<f32>(0x104a8588u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff8588u);
    detail::writeGuest<f32>(0x104a85a0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a859cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8598u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8534u, 1.0f);
    detail::writeGuest<f32>(0x104a852cu, 1.0f);
    detail::writeGuest<f32>(0x104a8530u, 0.0f);
    detail::writeGuest<f32>(0x104a8528u, 1.0f);
    detail::writeGuest<f32>(0x104a8578u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff8578u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8564u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a87d8, &action_helper_021a87d8);

ksys::act::ai::ActionBase* action_helper_021a93dc(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a85a4u, 0x0u);
    detail::writeGuest<f32>(0x104a85dcu, 0.5f);
    detail::writeGuest<f32>(0x104a85e4u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff85e4u);
    detail::writeGuest<f32>(0x104a85d8u, 0.5f);
    detail::writeGuest<f32>(0x104a85acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8618u, 0.0f);
    detail::writeGuest<f32>(0x104a8614u, 1.0f);
    detail::writeGuest<f32>(0x104a861cu, 0.0f);
    detail::writeGuest<f32>(0x104a85d0u, 0.5f);
    detail::writeGuest<f32>(0x104a85d4u, 0.5f);
    detail::writeGuest<f32>(0x104a85e0u, 1.0f);
    detail::writeGuest<f32>(0x104a85ccu, 0.0f);
    detail::writeGuest<f32>(0x104a85c4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a85bcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a85c8u, 0.0f);
    detail::writeGuest<f32>(0x104a8610u, 0.5f);
    detail::writeGuest<f32>(0x104a85a8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a85b4u, 0.0f);
    detail::writeGuest<f32>(0x104a860cu, 1.0f);
    detail::writeGuest<f32>(0x104a8608u, 1.0f);
    detail::writeGuest<f32>(0x104a85b8u, 0.0f);
    detail::writeGuest<f32>(0x104a8600u, 1.0f);
    detail::writeGuest<f32>(0x104a8624u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff8624u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a85c0u, 1.0f);
    detail::writeGuest<u32>(0x104a85b0u, 0x8004efu);
    detail::writeGuest<f32>(0x104a85f4u, 1.0f);
    detail::writeGuest<f32>(0x104a8634u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff8634u);
    detail::writeGuest<f32>(0x104a8604u, 1.0f);
    detail::writeGuest<f32>(0x104a85fcu, 1.0f);
    detail::writeGuest<f32>(0x104a85f8u, 1.0f);
    detail::writeGuest<f32>(0x104a8620u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a86a8u, 0.0f);
    detail::writeGuest<f32>(0x104a86a4u, 1.0f);
    detail::writeGuest<f32>(0x104a8660u, 1.0f);
    detail::writeGuest<f32>(0x104a865cu, 1.0f);
    detail::writeGuest<f32>(0x104a8658u, 0.0f);
    detail::writeGuest<f32>(0x104a8690u, 0.5f);
    detail::writeGuest<f32>(0x104a8654u, 0.0f);
    detail::writeGuest<f32>(0x104a8670u, 0.5f);
    detail::writeGuest<f32>(0x104a8644u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff8644u);
    detail::writeGuest<f32>(0x104a8694u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff8694u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8664u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8684u, 1.0f);
    detail::writeGuest<f32>(0x104a8688u, 1.0f);
    detail::writeGuest<f32>(0x104a868cu, 0.0f);
    detail::writeGuest<f32>(0x104a86b4u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff86b4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8668u, 0.0f);
    detail::writeGuest<f32>(0x104a866cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a86acu, 1.0f);
    detail::writeGuest<f32>(0x104a86d4u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff86d4u);
    detail::writeGuest<f32>(0x104a86ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a86e8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a86e4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8680u, 1.0f);
    detail::writeGuest<f32>(0x104a8678u, 1.0f);
    detail::writeGuest<f32>(0x104a867cu, 0.0f);
    detail::writeGuest<f32>(0x104a8674u, 1.0f);
    detail::writeGuest<f32>(0x104a86c4u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff86c4u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a86b0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a93dc, &action_helper_021a93dc);

ksys::act::ai::ActionBase* action_helper_021a9bf4(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a86f0u, 0x0u);
    detail::writeGuest<f32>(0x104a8728u, 0.5f);
    detail::writeGuest<f32>(0x104a8730u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff8730u);
    detail::writeGuest<f32>(0x104a8724u, 0.5f);
    detail::writeGuest<f32>(0x104a86f8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8764u, 0.0f);
    detail::writeGuest<f32>(0x104a8760u, 1.0f);
    detail::writeGuest<f32>(0x104a8768u, 0.0f);
    detail::writeGuest<f32>(0x104a871cu, 0.5f);
    detail::writeGuest<f32>(0x104a8720u, 0.5f);
    detail::writeGuest<f32>(0x104a872cu, 1.0f);
    detail::writeGuest<f32>(0x104a8718u, 0.0f);
    detail::writeGuest<f32>(0x104a8710u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8708u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a8714u, 0.0f);
    detail::writeGuest<f32>(0x104a875cu, 0.5f);
    detail::writeGuest<f32>(0x104a86f4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a8700u, 0.0f);
    detail::writeGuest<f32>(0x104a8758u, 1.0f);
    detail::writeGuest<f32>(0x104a8754u, 1.0f);
    detail::writeGuest<f32>(0x104a8704u, 0.0f);
    detail::writeGuest<f32>(0x104a874cu, 1.0f);
    detail::writeGuest<f32>(0x104a8770u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff8770u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a870cu, 1.0f);
    detail::writeGuest<u32>(0x104a86fcu, 0x8004efu);
    detail::writeGuest<f32>(0x104a8740u, 1.0f);
    detail::writeGuest<f32>(0x104a8780u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff8780u);
    detail::writeGuest<f32>(0x104a8750u, 1.0f);
    detail::writeGuest<f32>(0x104a8748u, 1.0f);
    detail::writeGuest<f32>(0x104a8744u, 1.0f);
    detail::writeGuest<f32>(0x104a876cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a87f4u, 0.0f);
    detail::writeGuest<f32>(0x104a87f0u, 1.0f);
    detail::writeGuest<f32>(0x104a87acu, 1.0f);
    detail::writeGuest<f32>(0x104a87a8u, 1.0f);
    detail::writeGuest<f32>(0x104a87a4u, 0.0f);
    detail::writeGuest<f32>(0x104a87dcu, 0.5f);
    detail::writeGuest<f32>(0x104a87a0u, 0.0f);
    detail::writeGuest<f32>(0x104a87bcu, 0.5f);
    detail::writeGuest<f32>(0x104a8790u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff8790u);
    detail::writeGuest<f32>(0x104a87e0u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff87e0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a87b0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a87d0u, 1.0f);
    detail::writeGuest<f32>(0x104a87d4u, 1.0f);
    detail::writeGuest<f32>(0x104a87d8u, 0.0f);
    detail::writeGuest<f32>(0x104a8800u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff8800u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a87b4u, 0.0f);
    detail::writeGuest<f32>(0x104a87b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a87f8u, 1.0f);
    detail::writeGuest<f32>(0x104a8820u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff8820u);
    detail::writeGuest<f32>(0x104a8838u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8834u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8830u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a87ccu, 1.0f);
    detail::writeGuest<f32>(0x104a87c4u, 1.0f);
    detail::writeGuest<f32>(0x104a87c8u, 0.0f);
    detail::writeGuest<f32>(0x104a87c0u, 1.0f);
    detail::writeGuest<f32>(0x104a8810u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff8810u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a87fcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021a9bf4, &action_helper_021a9bf4);

ksys::act::ai::ActionBase* action_helper_021aa5f4(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a883cu, 0x0u);
    detail::writeGuest<f32>(0x104a8874u, 0.5f);
    detail::writeGuest<f32>(0x104a887cu, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff887cu);
    detail::writeGuest<f32>(0x104a8870u, 0.5f);
    detail::writeGuest<f32>(0x104a8844u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a88b0u, 0.0f);
    detail::writeGuest<f32>(0x104a88acu, 1.0f);
    detail::writeGuest<f32>(0x104a88b4u, 0.0f);
    detail::writeGuest<f32>(0x104a8868u, 0.5f);
    detail::writeGuest<f32>(0x104a886cu, 0.5f);
    detail::writeGuest<f32>(0x104a8878u, 1.0f);
    detail::writeGuest<f32>(0x104a8864u, 0.0f);
    detail::writeGuest<f32>(0x104a885cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8854u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a8860u, 0.0f);
    detail::writeGuest<f32>(0x104a88a8u, 0.5f);
    detail::writeGuest<f32>(0x104a8840u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a884cu, 0.0f);
    detail::writeGuest<f32>(0x104a88a4u, 1.0f);
    detail::writeGuest<f32>(0x104a88a0u, 1.0f);
    detail::writeGuest<f32>(0x104a8850u, 0.0f);
    detail::writeGuest<f32>(0x104a8898u, 1.0f);
    detail::writeGuest<f32>(0x104a88bcu, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff88bcu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a8858u, 1.0f);
    detail::writeGuest<u32>(0x104a8848u, 0x8004efu);
    detail::writeGuest<f32>(0x104a888cu, 1.0f);
    detail::writeGuest<f32>(0x104a88ccu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff88ccu);
    detail::writeGuest<f32>(0x104a889cu, 1.0f);
    detail::writeGuest<f32>(0x104a8894u, 1.0f);
    detail::writeGuest<f32>(0x104a8890u, 1.0f);
    detail::writeGuest<f32>(0x104a88b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8940u, 0.0f);
    detail::writeGuest<f32>(0x104a893cu, 1.0f);
    detail::writeGuest<f32>(0x104a88f8u, 1.0f);
    detail::writeGuest<f32>(0x104a88f4u, 1.0f);
    detail::writeGuest<f32>(0x104a88f0u, 0.0f);
    detail::writeGuest<f32>(0x104a8928u, 0.5f);
    detail::writeGuest<f32>(0x104a88ecu, 0.0f);
    detail::writeGuest<f32>(0x104a8908u, 0.5f);
    detail::writeGuest<f32>(0x104a88dcu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff88dcu);
    detail::writeGuest<f32>(0x104a892cu, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff892cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a88fcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a891cu, 1.0f);
    detail::writeGuest<f32>(0x104a8920u, 1.0f);
    detail::writeGuest<f32>(0x104a8924u, 0.0f);
    detail::writeGuest<f32>(0x104a894cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff894cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8900u, 0.0f);
    detail::writeGuest<f32>(0x104a8904u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a8944u, 1.0f);
    detail::writeGuest<f32>(0x104a896cu, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff896cu);
    detail::writeGuest<f32>(0x104a8984u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8980u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a897cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8918u, 1.0f);
    detail::writeGuest<f32>(0x104a8910u, 1.0f);
    detail::writeGuest<f32>(0x104a8914u, 0.0f);
    detail::writeGuest<f32>(0x104a890cu, 1.0f);
    detail::writeGuest<f32>(0x104a895cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff895cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8948u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021aa5f4, &action_helper_021aa5f4);

ksys::act::ai::ActionBase* action_helper_021abf4c(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a8998u, 0x0u);
    detail::writeGuest<f32>(0x104a89d0u, 0.5f);
    detail::writeGuest<f32>(0x104a89d8u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff89d8u);
    detail::writeGuest<f32>(0x104a89ccu, 0.5f);
    detail::writeGuest<f32>(0x104a89a0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8a0cu, 0.0f);
    detail::writeGuest<f32>(0x104a8a08u, 1.0f);
    detail::writeGuest<f32>(0x104a8a10u, 0.0f);
    detail::writeGuest<f32>(0x104a89c4u, 0.5f);
    detail::writeGuest<f32>(0x104a89c8u, 0.5f);
    detail::writeGuest<f32>(0x104a89d4u, 1.0f);
    detail::writeGuest<f32>(0x104a89c0u, 0.0f);
    detail::writeGuest<f32>(0x104a89b8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a89b0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a89bcu, 0.0f);
    detail::writeGuest<f32>(0x104a8a04u, 0.5f);
    detail::writeGuest<f32>(0x104a899cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a89a8u, 0.0f);
    detail::writeGuest<f32>(0x104a8a00u, 1.0f);
    detail::writeGuest<f32>(0x104a89fcu, 1.0f);
    detail::writeGuest<f32>(0x104a89acu, 0.0f);
    detail::writeGuest<f32>(0x104a89f4u, 1.0f);
    detail::writeGuest<f32>(0x104a8a18u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff8a18u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a89b4u, 1.0f);
    detail::writeGuest<u32>(0x104a89a4u, 0x8004efu);
    detail::writeGuest<f32>(0x104a89e8u, 1.0f);
    detail::writeGuest<f32>(0x104a8a28u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff8a28u);
    detail::writeGuest<f32>(0x104a89f8u, 1.0f);
    detail::writeGuest<f32>(0x104a89f0u, 1.0f);
    detail::writeGuest<f32>(0x104a89ecu, 1.0f);
    detail::writeGuest<f32>(0x104a8a14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8a9cu, 0.0f);
    detail::writeGuest<f32>(0x104a8a98u, 1.0f);
    detail::writeGuest<f32>(0x104a8a54u, 1.0f);
    detail::writeGuest<f32>(0x104a8a50u, 1.0f);
    detail::writeGuest<f32>(0x104a8a4cu, 0.0f);
    detail::writeGuest<f32>(0x104a8a84u, 0.5f);
    detail::writeGuest<f32>(0x104a8a48u, 0.0f);
    detail::writeGuest<f32>(0x104a8a64u, 0.5f);
    detail::writeGuest<f32>(0x104a8a38u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff8a38u);
    detail::writeGuest<f32>(0x104a8a88u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff8a88u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8a58u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8a78u, 1.0f);
    detail::writeGuest<f32>(0x104a8a7cu, 1.0f);
    detail::writeGuest<f32>(0x104a8a80u, 0.0f);
    detail::writeGuest<f32>(0x104a8aa8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff8aa8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8a5cu, 0.0f);
    detail::writeGuest<f32>(0x104a8a60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a8aa0u, 1.0f);
    detail::writeGuest<f32>(0x104a8ac8u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff8ac8u);
    detail::writeGuest<f32>(0x104a8ae0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8adcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8ad8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8a74u, 1.0f);
    detail::writeGuest<f32>(0x104a8a6cu, 1.0f);
    detail::writeGuest<f32>(0x104a8a70u, 0.0f);
    detail::writeGuest<f32>(0x104a8a68u, 1.0f);
    detail::writeGuest<f32>(0x104a8ab8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff8ab8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8aa4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021abf4c, &action_helper_021abf4c);

ksys::act::ai::ActionBase* action_helper_021ac5f8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a8af8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffff8af8u);
    detail::writeGuest<f32>(0x104a8aecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a8af4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a8ae8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a8af0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a8b18u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffff8b18u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a8af5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a8b08u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff8b08u);
    detail::writeGuest<f32>(0x104a8b34u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a8b44u, 1.0f);
    detail::writeGuest<f32>(0x104a8b6cu, 0.0f);
    detail::writeGuest<f32>(0x104a8b68u, 1.0f);
    detail::writeGuest<f32>(0x104a8b54u, 0.5f);
    detail::writeGuest<u32>(0x104a8ae4u, 0x0u);
    detail::writeGuest<f32>(0x104a8b70u, 0.0f);
    detail::writeGuest<f32>(0x104a8b74u, 0.5f);
    detail::writeGuest<f32>(0x104a8b98u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff8b98u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8b48u, 1.0f);
    detail::writeGuest<f32>(0x104a8b40u, 1.0f);
    detail::writeGuest<f32>(0x104a8ba8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff8ba8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8b7cu, 1.0f);
    detail::writeGuest<f32>(0x104a8b80u, 0.0f);
    detail::writeGuest<f32>(0x104a8b4cu, 1.0f);
    detail::writeGuest<f32>(0x104a8b50u, 1.0f);
    detail::writeGuest<f32>(0x104a8b38u, 1.0f);
    detail::writeGuest<f32>(0x104a8b3cu, 1.0f);
    detail::writeGuest<f32>(0x104a8b30u, 0.5f);
    detail::writeGuest<f32>(0x104a8b84u, 1.0f);
    detail::writeGuest<f32>(0x104a8b2cu, 0.5f);
    detail::writeGuest<f32>(0x104a8b64u, 1.0f);
    detail::writeGuest<f32>(0x104a8b58u, 1.0f);
    detail::writeGuest<f32>(0x104a8b60u, 0.0f);
    detail::writeGuest<f32>(0x104a8b78u, 0.0f);
    detail::writeGuest<f32>(0x104a8b5cu, 0.0f);
    detail::writeGuest<f32>(0x104a8b88u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff8b88u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a8bb8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffff8bb8u);
    detail::writeGuest<f32>(0x104a8b28u, 0.5f);
    detail::writeGuest<f32>(0x104a8c04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8c10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a8c18u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff8c18u);
    detail::writeGuest<f32>(0x104a8bf4u, 0.5f);
    detail::writeGuest<f32>(0x104a8c30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8be8u, 1.0f);
    detail::writeGuest<f32>(0x104a8becu, 0.0f);
    detail::writeGuest<f32>(0x104a8bf0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a8c2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8c28u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a8c0cu, 1.0f);
    detail::writeGuest<f32>(0x104a8c08u, 0.0f);
    detail::writeGuest<f32>(0x104a8c14u, 0.5f);
    detail::writeGuest<f32>(0x104a8bd4u, 0.5f);
    detail::writeGuest<f32>(0x104a8bc8u, 1.0f);
    detail::writeGuest<f32>(0x104a8bccu, 1.0f);
    detail::writeGuest<f32>(0x104a8bd0u, 0.0f);
    detail::writeGuest<f32>(0x104a8c00u, 1.0f);
    detail::writeGuest<f32>(0x104a8bfcu, 1.0f);
    detail::writeGuest<f32>(0x104a8bf8u, 0.0f);
    detail::writeGuest<f32>(0x104a8be4u, 1.0f);
    detail::writeGuest<f32>(0x104a8bd8u, 1.0f);
    detail::writeGuest<f32>(0x104a8be0u, 1.0f);
    detail::writeGuest<f32>(0x104a8bdcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021ac5f8, &action_helper_021ac5f8);

ksys::act::ai::ActionBase* action_helper_021ad1e0(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a8c40u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a8c3cu, 0x0u);
    detail::writeGuest<f32>(0x104a8c80u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff8c80u);
    detail::writeGuest<u32>(0x104a8c48u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a8c50u, 0.0f);
    u32 val_2 = (0x104b0000u + 0xffff8c50u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a8cb8u, 0.0f);
    detail::writeGuest<f32>(0x104a8cb4u, 0.0f);
    detail::writeGuest<f32>(0x104a8c9cu, 1.0f);
    detail::writeGuest<f32>(0x104a8c44u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8ca8u, 1.0f);
    detail::writeGuest<f32>(0x104a8ca4u, 1.0f);
    detail::writeGuest<f32>(0x104a8ca0u, 1.0f);
    detail::writeGuest<f32>(0x104a8cb0u, 1.0f);
    detail::writeGuest<f32>(0x104a8c68u, 0.0f);
    detail::writeGuest<f32>(0x104a8c64u, 0.0f);
    detail::writeGuest<f32>(0x104a8c90u, 1.0f);
    detail::writeGuest<u8>(0x104a8c4du, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104a8c60u, 0.0f);
    detail::writeGuest<f32>(0x104a8c98u, 1.0f);
    detail::writeGuest<f32>(0x104a8c94u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104a8c4cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a8cbcu, 1.0f);
    detail::writeGuest<f32>(0x104a8c7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8cacu, 0.5f);
    detail::writeGuest<f32>(0x104a8c78u, 0.5f);
    detail::writeGuest<f32>(0x104a8c74u, 0.5f);
    detail::writeGuest<f32>(0x104a8cd0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff8cd0u);
    detail::writeGuest<f32>(0x104a8c6cu, 0.5f);
    detail::writeGuest<f32>(0x104a8cecu, 0.5f);
    detail::writeGuest<f32>(0x104a8d30u, 1.0f);
    u32 val_4 = (0x104b0000u + 0xffff8d30u);
    detail::writeGuest<f32>(0x104a8cc0u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffff8cc0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a8ce0u, 0.0f);
    detail::writeGuest<f32>(0x104a8ce4u, 1.0f);
    detail::writeGuest<f32>(0x104a8ce8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8d28u, 0.0f);
    detail::writeGuest<f32>(0x104a8cfcu, 1.0f);
    detail::writeGuest<f32>(0x104a8d58u, 1.0f);
    detail::writeGuest<f32>(0x104a8c70u, 0.5f);
    detail::writeGuest<f32>(0x104a8d0cu, 0.5f);
    detail::writeGuest<f32>(0x104a8d1cu, 1.0f);
    detail::writeGuest<f32>(0x104a8d18u, 0.0f);
    detail::writeGuest<f32>(0x104a8d60u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff8d60u);
    detail::writeGuest<f32>(0x104a8d24u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a8d20u, 1.0f);
    detail::writeGuest<f32>(0x104a8cf0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a8d7cu, 0.0f);
    detail::writeGuest<f32>(0x104a8d4cu, 0.5f);
    detail::writeGuest<f32>(0x104a8d88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8d54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<u32>(0x104a8d98u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8d9cu, 0x2u);
    detail::writeGuest<f32>(0x104a8d48u, 1.0f);
    detail::writeGuest<u32>(0x104a8d94u, 0x1u);
    detail::writeGuest<f32>(0x104a8d44u, 0.0f);
    detail::writeGuest<f32>(0x104a8d40u, 1.0f);
    detail::writeGuest<f32>(0x104a8d14u, 1.0f);
    detail::writeGuest<f32>(0x104a8d10u, 1.0f);
    detail::writeGuest<f32>(0x104a8d50u, 0.0f);
    detail::writeGuest<u32>(0x104a8db8u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8dc0u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8dbcu, 0x6u);
    detail::writeGuest<u32>(0x104a8dc4u, 0x7u);
    detail::writeGuest<u32>(0x104a8dd0u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8db0u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8dacu, 0x4u);
    detail::writeGuest<u32>(0x104a8da8u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8db4u, 0x5u);
    detail::writeGuest<u32>(0x104a8d8cu, 0x0u);
    detail::writeGuest<f32>(0x104a8d00u, 0.0f);
    detail::writeGuest<f32>(0x104a8d04u, 0.0f);
    detail::writeGuest<f32>(0x104a8d08u, 1.0f);
    detail::writeGuest<f32>(0x104a8d84u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104a8d90u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8da4u, 0x3u);
    detail::writeGuest<u32>(0x104a8da0u, 0x1003f600u);
    detail::writeGuest<f32>(0x104a8cf4u, 0.0f);
    detail::writeGuest<f32>(0x104a8cf8u, 1.0f);
    detail::writeGuest<f32>(0x104a8d2cu, 0.5f);
    detail::writeGuest<u32>(0x104a8df0u, 0x1003f600u);
    detail::writeGuest<f32>(0x104a8d80u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104a8df8u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e10u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8df4u, 0xau);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeGuest<u32>(0x104a8e04u, 0xbu);
    detail::writeGuest<u32>(0x104a8e14u, 0xdu);
    detail::writeGuest<u32>(0x104a8dd8u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e08u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8de8u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e0cu, 0xcu);
    detail::writeGuest<u32>(0x104a8e00u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8dc8u, 0x1003f600u);
    detail::writeGuest<f32>(0x104a8d70u, 0.0f);
    detail::writeGuest<u32>(0x104a8de0u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8de4u, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8dccu, 0x8u);
    detail::writeGuest<f32>(0x104a8d78u, 0.0f);
    detail::writeGuest<f32>(0x104a8d74u, 0.0f);
    detail::writeGuest<u32>(0x104a8e18u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e1cu, 0xeu);
    detail::writeGuest<u32>(0x104a8e28u, 0x1003f600u);
    detail::writeGuest<f32>(0x104a8d5cu, 1.0f);
    detail::writeGuest<u32>(0x104a8dfcu, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8decu, 0x9u);
    detail::writeGuest<u32>(0x104a8dd4u, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8ddcu, 0x1cu);
    detail::writeGuest<u32>(0x104a8e80u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e88u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e84u, 0x14u);
    detail::writeGuest<u32>(0x104a8e8cu, 0x15u);
    detail::writeGuest<u32>(0x104a8e74u, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8e20u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e58u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e54u, 0x11u);
    detail::writeGuest<u32>(0x104a8e78u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e7cu, 0x12u);
    detail::writeGuest<u32>(0x104a8e6cu, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8e70u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e24u, 0xfu);
    detail::writeGuest<u32>(0x104a8e4cu, 0x10u);
    detail::writeGuest<u32>(0x104a8e64u, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8e44u, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8e68u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e48u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e5cu, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8e3cu, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8e60u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e40u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e50u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e90u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8ea0u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8eb0u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8ec8u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e34u, 0xffffffffu);
    detail::writeGuest<u32>(0x104a8ec4u, 0x13u);
    detail::writeGuest<u32>(0x104a8c34u, 0x28u);
    u32 val_7 = (0x104b0000u + 0xffff8c34u);
    detail::writeGuest<u32>(0x104a8e9cu, 0x17u);
    detail::writeGuest<u32>(0x104a8ec0u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e30u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e38u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e2cu, 0xffffffffu);
    detail::writeField<u32>(detail::globalPtr(val_7), 0x4, 0x104a8d8cu);
    detail::writeGuest<u32>(0x104a8eacu, 0x19u);
    detail::writeGuest<u32>(0x104a8ebcu, 0x1bu);
    detail::writeGuest<u32>(0x104a8e94u, 0x16u);
    detail::writeGuest<u32>(0x104a8eb4u, 0x1au);
    detail::writeGuest<u32>(0x104a8ea8u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8e98u, 0x1003f600u);
    detail::writeGuest<u32>(0x104a8ea4u, 0x18u);
    detail::writeGuest<u32>(0x104a8eb8u, 0x1003f600u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104a8d20u);
}
BOTW_EXPORT(0x021ad1e0, &action_helper_021ad1e0);

ksys::act::ai::ActionBase* action_helper_021ae228(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104a8eccu, 0x0u);
    detail::writeGuest<f32>(0x104a8f08u, 0.5f);
    detail::writeGuest<f32>(0x104a8f04u, 0.5f);
    detail::writeGuest<f32>(0x104a8f10u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffff8f10u);
    detail::writeGuest<f32>(0x104a8f00u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104a8ee8u, 0.0f);
    detail::writeGuest<f32>(0x104a8efcu, 0.5f);
    detail::writeGuest<f32>(0x104a8f0cu, 1.0f);
    detail::writeGuest<f32>(0x104a8ee0u, 0.0f);
    detail::writeGuest<f32>(0x104a8ee4u, 0.0f);
    detail::writeGuest<f32>(0x104a8f50u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffff8f50u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a8f44u, 0.0f);
    detail::writeGuest<f32>(0x104a8f2cu, 1.0f);
    detail::writeGuest<f32>(0x104a8f3cu, 0.5f);
    detail::writeGuest<f32>(0x104a8f40u, 1.0f);
    detail::writeGuest<f32>(0x104a8ef8u, 0.0f);
    detail::writeGuest<f32>(0x104a8ef0u, 0.0f);
    detail::writeGuest<f32>(0x104a8ef4u, 0.0f);
    detail::writeGuest<f32>(0x104a8f38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8ed4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8f34u, 1.0f);
    detail::writeGuest<f32>(0x104a8ed0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104a8f48u, 0.0f);
    detail::writeGuest<f32>(0x104a8eecu, 1.0f);
    detail::writeGuest<u32>(0x104a8ed8u, 0x8004efu);
    detail::writeGuest<f32>(0x104a8f30u, 1.0f);
    detail::writeGuest<f32>(0x104a8f20u, 1.0f);
    detail::writeGuest<f32>(0x104a8f28u, 1.0f);
    detail::writeGuest<f32>(0x104a8f24u, 1.0f);
    detail::writeGuest<f32>(0x104a8f4cu, 1.0f);
    detail::writeGuest<f32>(0x104a8f60u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff8f60u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8fbcu, 0.5f);
    detail::writeGuest<f32>(0x104a8fd4u, 0.0f);
    detail::writeGuest<f32>(0x104a8f9cu, 0.5f);
    detail::writeGuest<f32>(0x104a8f8cu, 1.0f);
    detail::writeGuest<f32>(0x104a8fd0u, 1.0f);
    detail::writeGuest<f32>(0x104a8f88u, 1.0f);
    detail::writeGuest<f32>(0x104a8f70u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff8f70u);
    detail::writeGuest<f32>(0x104a8f84u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a8f80u, 0.0f);
    detail::writeGuest<f32>(0x104a8facu, 1.0f);
    detail::writeGuest<f32>(0x104a8fa4u, 1.0f);
    detail::writeGuest<f32>(0x104a8ff0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff8ff0u);
    detail::writeGuest<f32>(0x104a8f90u, 0.0f);
    detail::writeGuest<f32>(0x104a8f94u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a9000u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff9000u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a8fd8u, 1.0f);
    detail::writeGuest<f32>(0x104a8fe0u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffff8fe0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104a8fb0u, 1.0f);
    detail::writeGuest<f32>(0x104a8fc0u, 1.0f);
    u32 val_8 = (0x104b0000u + 0xffff8fc0u);
    detail::writeGuest<f32>(0x104a9018u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104a8fdcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeGuest<u8>(0x104a8eddu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104a8fa0u, 1.0f);
    detail::writeGuest<f32>(0x104a8fa8u, 0.0f);
    detail::writeGuest<f32>(0x104a8fb4u, 1.0f);
    detail::writeGuest<f32>(0x104a8fb8u, 0.0f);
    detail::writeGuest<f32>(0x104a9014u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a9010u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a8f98u, 1.0f);
    detail::writeGuest<u8>(0x104a8edcu, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021ae228, &action_helper_021ae228);

ksys::act::ai::ActionBase* action_helper_021b944c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a94c8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffff94c8u);
    detail::writeGuest<f32>(0x104a94bcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a94c4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a94b8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a94c0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a94e8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffff94e8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a94c5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a94d8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff94d8u);
    detail::writeGuest<f32>(0x104a9504u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9514u, 1.0f);
    detail::writeGuest<f32>(0x104a953cu, 0.0f);
    detail::writeGuest<f32>(0x104a9538u, 1.0f);
    detail::writeGuest<f32>(0x104a9524u, 0.5f);
    detail::writeGuest<u32>(0x104a94b4u, 0x0u);
    detail::writeGuest<f32>(0x104a9540u, 0.0f);
    detail::writeGuest<f32>(0x104a9544u, 0.5f);
    detail::writeGuest<f32>(0x104a9568u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff9568u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9518u, 1.0f);
    detail::writeGuest<f32>(0x104a9510u, 1.0f);
    detail::writeGuest<f32>(0x104a9578u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff9578u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a954cu, 1.0f);
    detail::writeGuest<f32>(0x104a9550u, 0.0f);
    detail::writeGuest<f32>(0x104a951cu, 1.0f);
    detail::writeGuest<f32>(0x104a9520u, 1.0f);
    detail::writeGuest<f32>(0x104a9508u, 1.0f);
    detail::writeGuest<f32>(0x104a950cu, 1.0f);
    detail::writeGuest<f32>(0x104a9500u, 0.5f);
    detail::writeGuest<f32>(0x104a9554u, 1.0f);
    detail::writeGuest<f32>(0x104a94fcu, 0.5f);
    detail::writeGuest<f32>(0x104a9534u, 1.0f);
    detail::writeGuest<f32>(0x104a9528u, 1.0f);
    detail::writeGuest<f32>(0x104a9530u, 0.0f);
    detail::writeGuest<f32>(0x104a9548u, 0.0f);
    detail::writeGuest<f32>(0x104a952cu, 0.0f);
    detail::writeGuest<f32>(0x104a9558u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff9558u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a9588u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffff9588u);
    detail::writeGuest<f32>(0x104a94f8u, 0.5f);
    detail::writeGuest<f32>(0x104a95d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a95e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a95e8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff95e8u);
    detail::writeGuest<f32>(0x104a95c4u, 0.5f);
    detail::writeGuest<f32>(0x104a9600u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a95b8u, 1.0f);
    detail::writeGuest<f32>(0x104a95bcu, 0.0f);
    detail::writeGuest<f32>(0x104a95c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a95fcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a95f8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a95dcu, 1.0f);
    detail::writeGuest<f32>(0x104a95d8u, 0.0f);
    detail::writeGuest<f32>(0x104a95e4u, 0.5f);
    detail::writeGuest<f32>(0x104a95a4u, 0.5f);
    detail::writeGuest<f32>(0x104a9598u, 1.0f);
    detail::writeGuest<f32>(0x104a959cu, 1.0f);
    detail::writeGuest<f32>(0x104a95a0u, 0.0f);
    detail::writeGuest<f32>(0x104a95d0u, 1.0f);
    detail::writeGuest<f32>(0x104a95ccu, 1.0f);
    detail::writeGuest<f32>(0x104a95c8u, 0.0f);
    detail::writeGuest<f32>(0x104a95b4u, 1.0f);
    detail::writeGuest<f32>(0x104a95a8u, 1.0f);
    detail::writeGuest<f32>(0x104a95b0u, 1.0f);
    detail::writeGuest<f32>(0x104a95acu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021b944c, &action_helper_021b944c);

ksys::act::ai::ActionBase* action_helper_021c073c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a96e8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffff96e8u);
    detail::writeGuest<f32>(0x104a96dcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a96e4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a96d8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a96e0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9708u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffff9708u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a96e5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a96f8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff96f8u);
    detail::writeGuest<f32>(0x104a9724u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9734u, 1.0f);
    detail::writeGuest<f32>(0x104a975cu, 0.0f);
    detail::writeGuest<f32>(0x104a9758u, 1.0f);
    detail::writeGuest<f32>(0x104a9744u, 0.5f);
    detail::writeGuest<u32>(0x104a96d4u, 0x0u);
    detail::writeGuest<f32>(0x104a9760u, 0.0f);
    detail::writeGuest<f32>(0x104a9764u, 0.5f);
    detail::writeGuest<f32>(0x104a9788u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff9788u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9738u, 1.0f);
    detail::writeGuest<f32>(0x104a9730u, 1.0f);
    detail::writeGuest<f32>(0x104a9798u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff9798u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a976cu, 1.0f);
    detail::writeGuest<f32>(0x104a9770u, 0.0f);
    detail::writeGuest<f32>(0x104a973cu, 1.0f);
    detail::writeGuest<f32>(0x104a9740u, 1.0f);
    detail::writeGuest<f32>(0x104a9728u, 1.0f);
    detail::writeGuest<f32>(0x104a972cu, 1.0f);
    detail::writeGuest<f32>(0x104a9720u, 0.5f);
    detail::writeGuest<f32>(0x104a9774u, 1.0f);
    detail::writeGuest<f32>(0x104a971cu, 0.5f);
    detail::writeGuest<f32>(0x104a9754u, 1.0f);
    detail::writeGuest<f32>(0x104a9748u, 1.0f);
    detail::writeGuest<f32>(0x104a9750u, 0.0f);
    detail::writeGuest<f32>(0x104a9768u, 0.0f);
    detail::writeGuest<f32>(0x104a974cu, 0.0f);
    detail::writeGuest<f32>(0x104a9778u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff9778u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a97a8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffff97a8u);
    detail::writeGuest<f32>(0x104a9718u, 0.5f);
    detail::writeGuest<f32>(0x104a97f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9800u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9808u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff9808u);
    detail::writeGuest<f32>(0x104a97e4u, 0.5f);
    detail::writeGuest<f32>(0x104a9820u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a97d8u, 1.0f);
    detail::writeGuest<f32>(0x104a97dcu, 0.0f);
    detail::writeGuest<f32>(0x104a97e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a981cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a9818u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a97fcu, 1.0f);
    detail::writeGuest<f32>(0x104a97f8u, 0.0f);
    detail::writeGuest<f32>(0x104a9804u, 0.5f);
    detail::writeGuest<f32>(0x104a97c4u, 0.5f);
    detail::writeGuest<f32>(0x104a97b8u, 1.0f);
    detail::writeGuest<f32>(0x104a97bcu, 1.0f);
    detail::writeGuest<f32>(0x104a97c0u, 0.0f);
    detail::writeGuest<f32>(0x104a97f0u, 1.0f);
    detail::writeGuest<f32>(0x104a97ecu, 1.0f);
    detail::writeGuest<f32>(0x104a97e8u, 0.0f);
    detail::writeGuest<f32>(0x104a97d4u, 1.0f);
    detail::writeGuest<f32>(0x104a97c8u, 1.0f);
    detail::writeGuest<f32>(0x104a97d0u, 1.0f);
    detail::writeGuest<f32>(0x104a97ccu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021c073c, &action_helper_021c073c);

ksys::act::ai::ActionBase* action_helper_021c4924(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a98c8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffff98c8u);
    detail::writeGuest<f32>(0x104a98bcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a98c4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a98b8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a98c0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a98e8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffff98e8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a98c5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a98d8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff98d8u);
    detail::writeGuest<f32>(0x104a9904u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9914u, 1.0f);
    detail::writeGuest<f32>(0x104a993cu, 0.0f);
    detail::writeGuest<f32>(0x104a9938u, 1.0f);
    detail::writeGuest<f32>(0x104a9924u, 0.5f);
    detail::writeGuest<u32>(0x104a98b4u, 0x0u);
    detail::writeGuest<f32>(0x104a9940u, 0.0f);
    detail::writeGuest<f32>(0x104a9944u, 0.5f);
    detail::writeGuest<f32>(0x104a9968u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff9968u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9918u, 1.0f);
    detail::writeGuest<f32>(0x104a9910u, 1.0f);
    detail::writeGuest<f32>(0x104a9978u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff9978u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a994cu, 1.0f);
    detail::writeGuest<f32>(0x104a9950u, 0.0f);
    detail::writeGuest<f32>(0x104a991cu, 1.0f);
    detail::writeGuest<f32>(0x104a9920u, 1.0f);
    detail::writeGuest<f32>(0x104a9908u, 1.0f);
    detail::writeGuest<f32>(0x104a990cu, 1.0f);
    detail::writeGuest<f32>(0x104a9900u, 0.5f);
    detail::writeGuest<f32>(0x104a9954u, 1.0f);
    detail::writeGuest<f32>(0x104a98fcu, 0.5f);
    detail::writeGuest<f32>(0x104a9934u, 1.0f);
    detail::writeGuest<f32>(0x104a9928u, 1.0f);
    detail::writeGuest<f32>(0x104a9930u, 0.0f);
    detail::writeGuest<f32>(0x104a9948u, 0.0f);
    detail::writeGuest<f32>(0x104a992cu, 0.0f);
    detail::writeGuest<f32>(0x104a9958u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff9958u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a9988u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffff9988u);
    detail::writeGuest<f32>(0x104a98f8u, 0.5f);
    detail::writeGuest<f32>(0x104a99d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a99e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a99e8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff99e8u);
    detail::writeGuest<f32>(0x104a99c4u, 0.5f);
    detail::writeGuest<f32>(0x104a9a00u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a99b8u, 1.0f);
    detail::writeGuest<f32>(0x104a99bcu, 0.0f);
    detail::writeGuest<f32>(0x104a99c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a99fcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a99f8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a99dcu, 1.0f);
    detail::writeGuest<f32>(0x104a99d8u, 0.0f);
    detail::writeGuest<f32>(0x104a99e4u, 0.5f);
    detail::writeGuest<f32>(0x104a99a4u, 0.5f);
    detail::writeGuest<f32>(0x104a9998u, 1.0f);
    detail::writeGuest<f32>(0x104a999cu, 1.0f);
    detail::writeGuest<f32>(0x104a99a0u, 0.0f);
    detail::writeGuest<f32>(0x104a99d0u, 1.0f);
    detail::writeGuest<f32>(0x104a99ccu, 1.0f);
    detail::writeGuest<f32>(0x104a99c8u, 0.0f);
    detail::writeGuest<f32>(0x104a99b4u, 1.0f);
    detail::writeGuest<f32>(0x104a99a8u, 1.0f);
    detail::writeGuest<f32>(0x104a99b0u, 1.0f);
    detail::writeGuest<f32>(0x104a99acu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021c4924, &action_helper_021c4924);

ksys::act::ai::ActionBase* action_helper_021cf2e8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a9c58u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffff9c58u);
    detail::writeGuest<f32>(0x104a9c4cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a9c54u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a9c48u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a9c50u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9c78u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffff9c78u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a9c55u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a9c68u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff9c68u);
    detail::writeGuest<f32>(0x104a9c94u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9ca4u, 1.0f);
    detail::writeGuest<f32>(0x104a9cccu, 0.0f);
    detail::writeGuest<f32>(0x104a9cc8u, 1.0f);
    detail::writeGuest<f32>(0x104a9cb4u, 0.5f);
    detail::writeGuest<u32>(0x104a9c44u, 0x0u);
    detail::writeGuest<f32>(0x104a9cd0u, 0.0f);
    detail::writeGuest<f32>(0x104a9cd4u, 0.5f);
    detail::writeGuest<f32>(0x104a9cf8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff9cf8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9ca8u, 1.0f);
    detail::writeGuest<f32>(0x104a9ca0u, 1.0f);
    detail::writeGuest<f32>(0x104a9d08u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff9d08u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9cdcu, 1.0f);
    detail::writeGuest<f32>(0x104a9ce0u, 0.0f);
    detail::writeGuest<f32>(0x104a9cacu, 1.0f);
    detail::writeGuest<f32>(0x104a9cb0u, 1.0f);
    detail::writeGuest<f32>(0x104a9c98u, 1.0f);
    detail::writeGuest<f32>(0x104a9c9cu, 1.0f);
    detail::writeGuest<f32>(0x104a9c90u, 0.5f);
    detail::writeGuest<f32>(0x104a9ce4u, 1.0f);
    detail::writeGuest<f32>(0x104a9c8cu, 0.5f);
    detail::writeGuest<f32>(0x104a9cc4u, 1.0f);
    detail::writeGuest<f32>(0x104a9cb8u, 1.0f);
    detail::writeGuest<f32>(0x104a9cc0u, 0.0f);
    detail::writeGuest<f32>(0x104a9cd8u, 0.0f);
    detail::writeGuest<f32>(0x104a9cbcu, 0.0f);
    detail::writeGuest<f32>(0x104a9ce8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff9ce8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a9d18u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffff9d18u);
    detail::writeGuest<f32>(0x104a9c88u, 0.5f);
    detail::writeGuest<f32>(0x104a9d64u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9d70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9d78u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff9d78u);
    detail::writeGuest<f32>(0x104a9d54u, 0.5f);
    detail::writeGuest<f32>(0x104a9d90u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a9d48u, 1.0f);
    detail::writeGuest<f32>(0x104a9d4cu, 0.0f);
    detail::writeGuest<f32>(0x104a9d50u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a9d8cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a9d88u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a9d6cu, 1.0f);
    detail::writeGuest<f32>(0x104a9d68u, 0.0f);
    detail::writeGuest<f32>(0x104a9d74u, 0.5f);
    detail::writeGuest<f32>(0x104a9d34u, 0.5f);
    detail::writeGuest<f32>(0x104a9d28u, 1.0f);
    detail::writeGuest<f32>(0x104a9d2cu, 1.0f);
    detail::writeGuest<f32>(0x104a9d30u, 0.0f);
    detail::writeGuest<f32>(0x104a9d60u, 1.0f);
    detail::writeGuest<f32>(0x104a9d5cu, 1.0f);
    detail::writeGuest<f32>(0x104a9d58u, 0.0f);
    detail::writeGuest<f32>(0x104a9d44u, 1.0f);
    detail::writeGuest<f32>(0x104a9d38u, 1.0f);
    detail::writeGuest<f32>(0x104a9d40u, 1.0f);
    detail::writeGuest<f32>(0x104a9d3cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021cf2e8, &action_helper_021cf2e8);

ksys::act::ai::ActionBase* action_helper_021d0088(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a9da8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffff9da8u);
    detail::writeGuest<f32>(0x104a9d9cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a9da4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a9d98u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a9da0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9dc8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffff9dc8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a9da5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a9db8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff9db8u);
    detail::writeGuest<f32>(0x104a9de4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9df4u, 1.0f);
    detail::writeGuest<f32>(0x104a9e1cu, 0.0f);
    detail::writeGuest<f32>(0x104a9e18u, 1.0f);
    detail::writeGuest<f32>(0x104a9e04u, 0.5f);
    detail::writeGuest<u32>(0x104a9d94u, 0x0u);
    detail::writeGuest<f32>(0x104a9e20u, 0.0f);
    detail::writeGuest<f32>(0x104a9e24u, 0.5f);
    detail::writeGuest<f32>(0x104a9e48u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff9e48u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9df8u, 1.0f);
    detail::writeGuest<f32>(0x104a9df0u, 1.0f);
    detail::writeGuest<f32>(0x104a9e58u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff9e58u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9e2cu, 1.0f);
    detail::writeGuest<f32>(0x104a9e30u, 0.0f);
    detail::writeGuest<f32>(0x104a9dfcu, 1.0f);
    detail::writeGuest<f32>(0x104a9e00u, 1.0f);
    detail::writeGuest<f32>(0x104a9de8u, 1.0f);
    detail::writeGuest<f32>(0x104a9decu, 1.0f);
    detail::writeGuest<f32>(0x104a9de0u, 0.5f);
    detail::writeGuest<f32>(0x104a9e34u, 1.0f);
    detail::writeGuest<f32>(0x104a9ddcu, 0.5f);
    detail::writeGuest<f32>(0x104a9e14u, 1.0f);
    detail::writeGuest<f32>(0x104a9e08u, 1.0f);
    detail::writeGuest<f32>(0x104a9e10u, 0.0f);
    detail::writeGuest<f32>(0x104a9e28u, 0.0f);
    detail::writeGuest<f32>(0x104a9e0cu, 0.0f);
    detail::writeGuest<f32>(0x104a9e38u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff9e38u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a9e68u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffff9e68u);
    detail::writeGuest<f32>(0x104a9dd8u, 0.5f);
    detail::writeGuest<f32>(0x104a9eb4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9ec0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9ec8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffff9ec8u);
    detail::writeGuest<f32>(0x104a9ea4u, 0.5f);
    detail::writeGuest<f32>(0x104a9ee0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a9e98u, 1.0f);
    detail::writeGuest<f32>(0x104a9e9cu, 0.0f);
    detail::writeGuest<f32>(0x104a9ea0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104a9edcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104a9ed8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104a9ebcu, 1.0f);
    detail::writeGuest<f32>(0x104a9eb8u, 0.0f);
    detail::writeGuest<f32>(0x104a9ec4u, 0.5f);
    detail::writeGuest<f32>(0x104a9e84u, 0.5f);
    detail::writeGuest<f32>(0x104a9e78u, 1.0f);
    detail::writeGuest<f32>(0x104a9e7cu, 1.0f);
    detail::writeGuest<f32>(0x104a9e80u, 0.0f);
    detail::writeGuest<f32>(0x104a9eb0u, 1.0f);
    detail::writeGuest<f32>(0x104a9eacu, 1.0f);
    detail::writeGuest<f32>(0x104a9ea8u, 0.0f);
    detail::writeGuest<f32>(0x104a9e94u, 1.0f);
    detail::writeGuest<f32>(0x104a9e88u, 1.0f);
    detail::writeGuest<f32>(0x104a9e90u, 1.0f);
    detail::writeGuest<f32>(0x104a9e8cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021d0088, &action_helper_021d0088);

ksys::act::ai::ActionBase* action_helper_021d1ad4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104a9f2cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffff9f2cu);
    detail::writeGuest<f32>(0x104a9f20u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104a9f28u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104a9f1cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104a9f24u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9f4cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffff9f4cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104a9f29u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104a9f3cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffff9f3cu);
    detail::writeGuest<f32>(0x104a9f68u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104a9f78u, 1.0f);
    detail::writeGuest<f32>(0x104a9fa0u, 0.0f);
    detail::writeGuest<f32>(0x104a9f9cu, 1.0f);
    detail::writeGuest<f32>(0x104a9f88u, 0.5f);
    detail::writeGuest<u32>(0x104a9f18u, 0x0u);
    detail::writeGuest<f32>(0x104a9fa4u, 0.0f);
    detail::writeGuest<f32>(0x104a9fa8u, 0.5f);
    detail::writeGuest<f32>(0x104a9fccu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffff9fccu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9f7cu, 1.0f);
    detail::writeGuest<f32>(0x104a9f74u, 1.0f);
    detail::writeGuest<f32>(0x104a9fdcu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffff9fdcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104a9fb0u, 1.0f);
    detail::writeGuest<f32>(0x104a9fb4u, 0.0f);
    detail::writeGuest<f32>(0x104a9f80u, 1.0f);
    detail::writeGuest<f32>(0x104a9f84u, 1.0f);
    detail::writeGuest<f32>(0x104a9f6cu, 1.0f);
    detail::writeGuest<f32>(0x104a9f70u, 1.0f);
    detail::writeGuest<f32>(0x104a9f64u, 0.5f);
    detail::writeGuest<f32>(0x104a9fb8u, 1.0f);
    detail::writeGuest<f32>(0x104a9f60u, 0.5f);
    detail::writeGuest<f32>(0x104a9f98u, 1.0f);
    detail::writeGuest<f32>(0x104a9f8cu, 1.0f);
    detail::writeGuest<f32>(0x104a9f94u, 0.0f);
    detail::writeGuest<f32>(0x104a9facu, 0.0f);
    detail::writeGuest<f32>(0x104a9f90u, 0.0f);
    detail::writeGuest<f32>(0x104a9fbcu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffff9fbcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104a9fecu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffff9fecu);
    detail::writeGuest<f32>(0x104a9f5cu, 0.5f);
    detail::writeGuest<f32>(0x104aa038u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa044u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa04cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffa04cu);
    detail::writeGuest<f32>(0x104aa028u, 0.5f);
    detail::writeGuest<f32>(0x104aa064u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa01cu, 1.0f);
    detail::writeGuest<f32>(0x104aa020u, 0.0f);
    detail::writeGuest<f32>(0x104aa024u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa060u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa05cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aa040u, 1.0f);
    detail::writeGuest<f32>(0x104aa03cu, 0.0f);
    detail::writeGuest<f32>(0x104aa048u, 0.5f);
    detail::writeGuest<f32>(0x104aa008u, 0.5f);
    detail::writeGuest<f32>(0x104a9ffcu, 1.0f);
    detail::writeGuest<f32>(0x104aa000u, 1.0f);
    detail::writeGuest<f32>(0x104aa004u, 0.0f);
    detail::writeGuest<f32>(0x104aa034u, 1.0f);
    detail::writeGuest<f32>(0x104aa030u, 1.0f);
    detail::writeGuest<f32>(0x104aa02cu, 0.0f);
    detail::writeGuest<f32>(0x104aa018u, 1.0f);
    detail::writeGuest<f32>(0x104aa00cu, 1.0f);
    detail::writeGuest<f32>(0x104aa014u, 1.0f);
    detail::writeGuest<f32>(0x104aa010u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021d1ad4, &action_helper_021d1ad4);

ksys::act::ai::ActionBase* action_helper_021d5668(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14), param_u2,
                          detail::addOffset(param_p1, 0x4c));
    f32 fval_2 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_2) * static_cast<f64>(fval_2));
    f32 fval_5 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3), static_cast<f64>(fval_4)));
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_7 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6), static_cast<f64>(fval_5)));
    if (!(!((static_cast<f64>(fval_7) > static_cast<f64>(0.0f))))) {
        f64 dval_8 = (1.0 / std::sqrt(static_cast<f64>(fval_7)));
        f32 fval_9 = static_cast<f32>(dval_8 * dval_8);
        f32 fval_10 = static_cast<f32>(dval_8 * static_cast<f64>(0.5f));
        f32 fval_11 = static_cast<f32>(-std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_7),
                                                 -(static_cast<f64>(3.0f))));
        f32 fval_12 = static_cast<f32>(static_cast<f64>(fval_11) * static_cast<f64>(fval_10));
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 ps0_14 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 ps1_15 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_16 = static_cast<f32>(static_cast<f64>(fval_13) * static_cast<f64>(fval_12));
        f32 ps0_17 = static_cast<f32>(static_cast<f64>(ps0_14) * static_cast<f64>(fval_12));
        f32 ps1_18 = static_cast<f32>(static_cast<f64>(ps1_15) * static_cast<f64>(fval_12));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_16);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_17);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_18);
    }
    f32 fres_19 = botw::abi::call<f32>(0x021d5518u, param_p0);
    f32 ps0_20 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_21 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 ps0_23 = static_cast<f32>(static_cast<f64>(ps0_20) * static_cast<f64>(fres_19));
    f32 ps1_24 = static_cast<f32>(static_cast<f64>(ps1_21) * static_cast<f64>(fres_19));
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, ps0_23);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, ps1_24);
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_22) * static_cast<f64>(fres_19));
    u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    u32 val_28 = detail::readField<u32>(param_p0, 0x68);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_26);
    u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x60, val_27);
    detail::writeField<u32>(stack_buf.ptr(), 0x64, val_29);
    detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_25);
    f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_28), 0x0);
    f32 fval_31 = (-(fval_30));
    f32 ps0_32 = detail::readField<f32>(detail::addOffset(param_p1, 0x4c), 0x0);
    f32 ps1_33 = detail::readField<f32>(detail::addOffset(param_p1, 0x4c), 0x4);
    f32 ps0_34 = static_cast<f32>(static_cast<f64>(ps0_32) * static_cast<f64>(fval_31));
    f32 ps1_35 = static_cast<f32>(static_cast<f64>(ps1_33) * static_cast<f64>(fval_31));
    detail::writeField<f32>(stack_buf.ptr(), 0x38, ps0_34);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, ps1_35);
    f32 fval_36 = detail::readField<f32>(detail::addOffset(param_p1, 0x4c), 0x8);
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    f32 fval_38 = static_cast<f32>(static_cast<f64>(fval_36) * static_cast<f64>(fval_31));
    u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x68, val_37);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_38);
    u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_39);
    detail::writeField<u32>(stack_buf.ptr(), 0x70, val_40);
    botw::abi::call<void>(0x0344a890u, param_p1, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(param_p1, 0x4c));
    u32 val_43 = detail::readField<u32>(param_p0, 0x6c);
    f32 ps0_44 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_45 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_46 = detail::readField<f32>(detail::globalPtr(val_43), 0x0);
    f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 ps0_48 = static_cast<f32>(static_cast<f64>(ps0_44) * static_cast<f64>(fval_46));
    f32 ps1_49 = static_cast<f32>(static_cast<f64>(ps1_45) * static_cast<f64>(fval_46));
    f32 fval_50 = static_cast<f32>(static_cast<f64>(fval_47) * static_cast<f64>(fval_46));
    f32 ps0_51 = detail::readField<f32>(stack_buf.ptr(), 0x68);
    f32 ps1_52 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
    f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x70);
    f32 ps0_54 = static_cast<f32>(static_cast<f64>(ps0_51) * static_cast<f64>(30.0f));
    f32 ps1_55 = static_cast<f32>(static_cast<f64>(ps1_52) * static_cast<f64>(30.0f));
    detail::writeField<f32>(stack_buf.ptr(), 0x44, ps0_54);
    detail::writeField<f32>(stack_buf.ptr(), 0x48, ps1_55);
    f32 fval_56 = static_cast<f32>(static_cast<f64>(fval_53) * static_cast<f64>(30.0f));
    u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    u32 val_58 = detail::readField<u32>(stack_buf.ptr(), 0x48);
    detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_56);
    u32 val_59 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_57);
    f32 ps0_60 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
    f32 ps1_61 = detail::readField<f32>(stack_buf.ptr(), 0x60);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_58);
    f32 ps0_62 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps1_63 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    f32 ps0_64 = static_cast<f32>(static_cast<f64>(ps0_60) * static_cast<f64>(30.0f));
    f32 ps1_65 = static_cast<f32>(static_cast<f64>(ps1_61) * static_cast<f64>(30.0f));
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_59);
    f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x50, ps0_64);
    detail::writeField<f32>(stack_buf.ptr(), 0x54, ps1_65);
    f32 fval_67 = static_cast<f32>(static_cast<f64>(fval_50) + static_cast<f64>(fval_66));
    f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x64);
    f32 ps0_69 = static_cast<f32>(static_cast<f64>(ps0_48) + static_cast<f64>(ps0_62));
    f32 ps1_70 = static_cast<f32>(static_cast<f64>(ps1_49) + static_cast<f64>(ps1_63));
    f32 fval_71 = static_cast<f32>(static_cast<f64>(fval_68) * static_cast<f64>(30.0f));
    u32 val_72 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x50);
    detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_71);
    u32 val_74 = detail::readField<u32>(stack_buf.ptr(), 0x58);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_73);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_74);
    f32 fval_75 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_72);
    f32 fval_76 = static_cast<f32>(static_cast<f64>(fval_67) + static_cast<f64>(fval_75));
    f32 ps0_77 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps1_78 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    f32 ps0_79 = static_cast<f32>(static_cast<f64>(ps0_69) + static_cast<f64>(ps0_77));
    f32 ps1_80 = static_cast<f32>(static_cast<f64>(ps1_70) + static_cast<f64>(ps1_78));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_76);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_79);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_80);
    u32 res_81 =
        botw::abi::call<u32>(0x0344ae90u, param_p1, detail::addOffset(stack_buf.ptr(), 0x8));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_81);
}
BOTW_EXPORT(0x021d5668, &action_helper_021d5668);

ksys::act::ai::ActionBase* action_helper_021d67a8(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x98);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(static_cast<u32>(flag_2)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    detail::writeField<u8>(param_p0, 0xa8, static_cast<u8>(0x1u));
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x021d67a8, &action_helper_021d67a8);

ksys::act::ai::ActionBase* action_helper_021d6f94(void* self, u32 param_1) {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x021d8598u, self, param_1);
}
BOTW_EXPORT(0x021d6f94, &action_helper_021d6f94);

bool action_helper_021d7df0(void* self, void* heap) {
    return botw::abi::call<bool>(0x021d8208u, self, heap);
}
BOTW_EXPORT(0x021d7df0, &action_helper_021d7df0);

void action_helper_021d7ec4(void* self) { botw::abi::call<void>(0x021d8494u, self); }
BOTW_EXPORT(0x021d7ec4, &action_helper_021d7ec4);

ksys::act::ai::ActionBase* action_helper_021d8000(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104886bcu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x104886bcu, 0x1u);
        detail::writeGuest<u32>(0x104886c0u, 0x10047f64u);
    }
    if (!((param_u1 == 0x104886c0u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10488680u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10488680u, 0x1u);
            detail::writeGuest<u32>(0x1048867cu, 0x10047f54u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x1048867cu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x10047f44u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10040000u + 0x7f34u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021d8000, &action_helper_021d8000);

ksys::act::ai::ActionBase* action_helper_021d8210(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    botw::abi::call<void>(0x0359baa8u, val_1, 0x100480f0u, 0x0u);
    u32 val_3 = detail::readField<u32>(param_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    if (!((static_cast<s32>(val_4) == 0))) {
        botw::abi::call<void>(0x03713120u, val_4, 0x42u, 0x11u, 0x0u);
    }
    u32 val_6 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_6), 0x11c);
    detail::vcallAt<void>(param_p0, 0xc, 0x11c);
    u32 val_9 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_9), 0x124);
    u32 res_11 = detail::vcallAt<u32>(param_p0, 0xc, 0x124);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_11);
}
BOTW_EXPORT(0x021d8210, &action_helper_021d8210);

ksys::act::ai::ActionBase* action_helper_021d8ccc(void* self, u32 param_1) {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x021d8598u, self, param_1);
}
BOTW_EXPORT(0x021d8ccc, &action_helper_021d8ccc);

ksys::act::ai::ActionBase* action_helper_021d9824(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aa1c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aa1c4u, 0x0u);
    detail::writeGuest<f32>(0x104aa208u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffffa208u);
    detail::writeGuest<u32>(0x104aa1d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa1d8u, 0.0f);
    u32 val_2 = (0x104b0000u + 0xffffa1d8u);
    detail::writeGuest<f32>(0x104aa1ccu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104aa224u, 1.0f);
    detail::writeGuest<f32>(0x104aa218u, 1.0f);
    detail::writeGuest<f32>(0x104aa240u, 0.0f);
    detail::writeGuest<f32>(0x104aa23cu, 0.0f);
    detail::writeGuest<f32>(0x104aa1f0u, 0.0f);
    detail::writeGuest<f32>(0x104aa230u, 1.0f);
    detail::writeGuest<f32>(0x104aa238u, 1.0f);
    detail::writeGuest<f32>(0x104aa22cu, 1.0f);
    detail::writeGuest<f32>(0x104aa1ecu, 0.0f);
    detail::writeGuest<f32>(0x104aa228u, 1.0f);
    detail::writeGuest<u8>(0x104aa1d5u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104aa220u, 1.0f);
    detail::writeGuest<f32>(0x104aa21cu, 1.0f);
    detail::writeGuest<f32>(0x104aa1e8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104aa1d4u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa204u, 1.0f);
    detail::writeGuest<f32>(0x104aa200u, 0.5f);
    detail::writeGuest<f32>(0x104aa1fcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aa248u, 1.0f);
    u32 val_3 = (0x104b0000u + 0xffffa248u);
    detail::writeGuest<f32>(0x104aa1f8u, 0.5f);
    detail::writeGuest<f32>(0x104aa234u, 0.5f);
    detail::writeGuest<f32>(0x104aa1f4u, 0.5f);
    detail::writeGuest<f32>(0x104aa284u, 1.0f);
    detail::writeGuest<f32>(0x104aa258u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffa258u);
    detail::writeGuest<f32>(0x104aa2a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104aa2b8u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffffa2b8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa244u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa274u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aa268u, 0.0f);
    detail::writeGuest<f32>(0x104aa2e0u, 1.0f);
    detail::writeGuest<f32>(0x104aa2dcu, 1.0f);
    detail::writeGuest<f32>(0x104aa2d8u, 0.0f);
    detail::writeGuest<f32>(0x104aa2e8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffa2e8u);
    detail::writeGuest<f32>(0x104aa2a0u, 0.0f);
    detail::writeGuest<f32>(0x104aa26cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104aa270u, 0.0f);
    detail::writeGuest<f32>(0x104aa294u, 0.5f);
    detail::writeGuest<f32>(0x104aa29cu, 1.0f);
    detail::writeGuest<f32>(0x104aa300u, 0.0f);
    detail::writeGuest<f32>(0x104aa298u, 1.0f);
    detail::writeGuest<f32>(0x104aa278u, 0.0f);
    detail::writeGuest<f32>(0x104aa27cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa2b0u, 0.0f);
    detail::writeGuest<f32>(0x104aa2acu, 1.0f);
    detail::writeGuest<f32>(0x104aa2a8u, 1.0f);
    detail::writeGuest<f32>(0x104aa2b4u, 0.5f);
    detail::writeGuest<f32>(0x104aa280u, 1.0f);
    detail::writeGuest<f32>(0x104aa2fcu, 0.0f);
    detail::writeGuest<f32>(0x104aa2f8u, 0.0f);
    detail::writeGuest<f32>(0x104aa288u, 0.0f);
    detail::writeGuest<f32>(0x104aa290u, 1.0f);
    detail::writeGuest<f32>(0x104aa304u, 0.0f);
    detail::writeGuest<f32>(0x104aa2d4u, 0.5f);
    detail::writeGuest<f32>(0x104aa308u, 3.4028235e+38f);
    u32 val_7 = (0x104b0000u + 0xffffa308u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa28cu, 0.0f);
    detail::writeGuest<f32>(0x104aa2d0u, 1.0f);
    detail::writeGuest<f32>(0x104aa2ccu, 0.0f);
    detail::writeGuest<f32>(0x104aa2c8u, 1.0f);
    detail::writeGuest<f32>(0x104aa2e4u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021d9824, &action_helper_021d9824);

ksys::act::ai::ActionBase* action_helper_021db32c(void* param_p0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_1 = detail::readField<u32>(param_p0, 0x2c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(param_p1, 0x0, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(param_p1, 0x4, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(param_p1, 0x8, val_4);
    u32 val_5 = detail::readField<u32>(param_p0, 0x20);
    f32 fval_6 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    f32 fval_8 = static_cast<f32>(static_cast<f64>(fval_6) + static_cast<f64>(fval_7));
    detail::writeField<f32>(param_p1, 0x4, fval_8);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x021db32c, &action_helper_021db32c);

ksys::act::ai::ActionBase* action_helper_021db778(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104879acu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0xffff8b38u);
        detail::writeGuest<u32>(0x104879acu, 0x1u);
        detail::writeGuest<u32>(0x104879a8u, val_2);
    }
    if (!((param_u1 == 0x104879a8u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x10048b28u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x10048b18u);
            }
            u32 val_8 = (param_u1 ^ 0x10486d38u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021db778, &action_helper_021db778);

ksys::act::ai::ActionBase* action_helper_021dcda0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aa3d8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffa3d8u);
    detail::writeGuest<f32>(0x104aa3ccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aa3d4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aa3c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aa3d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa3f8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffa3f8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aa3d5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aa3e8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffa3e8u);
    detail::writeGuest<f32>(0x104aa414u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa424u, 1.0f);
    detail::writeGuest<f32>(0x104aa44cu, 0.0f);
    detail::writeGuest<f32>(0x104aa448u, 1.0f);
    detail::writeGuest<f32>(0x104aa434u, 0.5f);
    detail::writeGuest<u32>(0x104aa3c4u, 0x0u);
    detail::writeGuest<f32>(0x104aa450u, 0.0f);
    detail::writeGuest<f32>(0x104aa454u, 0.5f);
    detail::writeGuest<f32>(0x104aa478u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffa478u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa428u, 1.0f);
    detail::writeGuest<f32>(0x104aa420u, 1.0f);
    detail::writeGuest<f32>(0x104aa488u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffa488u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa45cu, 1.0f);
    detail::writeGuest<f32>(0x104aa460u, 0.0f);
    detail::writeGuest<f32>(0x104aa42cu, 1.0f);
    detail::writeGuest<f32>(0x104aa430u, 1.0f);
    detail::writeGuest<f32>(0x104aa418u, 1.0f);
    detail::writeGuest<f32>(0x104aa41cu, 1.0f);
    detail::writeGuest<f32>(0x104aa410u, 0.5f);
    detail::writeGuest<f32>(0x104aa464u, 1.0f);
    detail::writeGuest<f32>(0x104aa40cu, 0.5f);
    detail::writeGuest<f32>(0x104aa444u, 1.0f);
    detail::writeGuest<f32>(0x104aa438u, 1.0f);
    detail::writeGuest<f32>(0x104aa440u, 0.0f);
    detail::writeGuest<f32>(0x104aa458u, 0.0f);
    detail::writeGuest<f32>(0x104aa43cu, 0.0f);
    detail::writeGuest<f32>(0x104aa468u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffa468u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104aa498u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffa498u);
    detail::writeGuest<f32>(0x104aa408u, 0.5f);
    detail::writeGuest<f32>(0x104aa4e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa4f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa4f8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffa4f8u);
    detail::writeGuest<f32>(0x104aa4d4u, 0.5f);
    detail::writeGuest<f32>(0x104aa510u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa4c8u, 1.0f);
    detail::writeGuest<f32>(0x104aa4ccu, 0.0f);
    detail::writeGuest<f32>(0x104aa4d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa50cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa508u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aa4ecu, 1.0f);
    detail::writeGuest<f32>(0x104aa4e8u, 0.0f);
    detail::writeGuest<f32>(0x104aa4f4u, 0.5f);
    detail::writeGuest<f32>(0x104aa4b4u, 0.5f);
    detail::writeGuest<f32>(0x104aa4a8u, 1.0f);
    detail::writeGuest<f32>(0x104aa4acu, 1.0f);
    detail::writeGuest<f32>(0x104aa4b0u, 0.0f);
    detail::writeGuest<f32>(0x104aa4e0u, 1.0f);
    detail::writeGuest<f32>(0x104aa4dcu, 1.0f);
    detail::writeGuest<f32>(0x104aa4d8u, 0.0f);
    detail::writeGuest<f32>(0x104aa4c4u, 1.0f);
    detail::writeGuest<f32>(0x104aa4b8u, 1.0f);
    detail::writeGuest<f32>(0x104aa4c0u, 1.0f);
    detail::writeGuest<f32>(0x104aa4bcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021dcda0, &action_helper_021dcda0);

ksys::act::ai::ActionBase* action_helper_021dd510(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104aa528u, 0x0u);
    detail::writeGuest<f32>(0x104aa560u, 0.5f);
    detail::writeGuest<f32>(0x104aa568u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffffa568u);
    detail::writeGuest<f32>(0x104aa55cu, 0.5f);
    detail::writeGuest<f32>(0x104aa530u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa59cu, 0.0f);
    detail::writeGuest<f32>(0x104aa598u, 1.0f);
    detail::writeGuest<f32>(0x104aa5a0u, 0.0f);
    detail::writeGuest<f32>(0x104aa554u, 0.5f);
    detail::writeGuest<f32>(0x104aa558u, 0.5f);
    detail::writeGuest<f32>(0x104aa564u, 1.0f);
    detail::writeGuest<f32>(0x104aa550u, 0.0f);
    detail::writeGuest<f32>(0x104aa548u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa540u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104aa54cu, 0.0f);
    detail::writeGuest<f32>(0x104aa594u, 0.5f);
    detail::writeGuest<f32>(0x104aa52cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104aa538u, 0.0f);
    detail::writeGuest<f32>(0x104aa590u, 1.0f);
    detail::writeGuest<f32>(0x104aa58cu, 1.0f);
    detail::writeGuest<f32>(0x104aa53cu, 0.0f);
    detail::writeGuest<f32>(0x104aa584u, 1.0f);
    detail::writeGuest<f32>(0x104aa5a8u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffffa5a8u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aa544u, 1.0f);
    detail::writeGuest<u32>(0x104aa534u, 0x8004efu);
    detail::writeGuest<f32>(0x104aa578u, 1.0f);
    detail::writeGuest<f32>(0x104aa5b8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffa5b8u);
    detail::writeGuest<f32>(0x104aa588u, 1.0f);
    detail::writeGuest<f32>(0x104aa580u, 1.0f);
    detail::writeGuest<f32>(0x104aa57cu, 1.0f);
    detail::writeGuest<f32>(0x104aa5a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aa62cu, 0.0f);
    detail::writeGuest<f32>(0x104aa628u, 1.0f);
    detail::writeGuest<f32>(0x104aa5e4u, 1.0f);
    detail::writeGuest<f32>(0x104aa5e0u, 1.0f);
    detail::writeGuest<f32>(0x104aa5dcu, 0.0f);
    detail::writeGuest<f32>(0x104aa614u, 0.5f);
    detail::writeGuest<f32>(0x104aa5d8u, 0.0f);
    detail::writeGuest<f32>(0x104aa5f4u, 0.5f);
    detail::writeGuest<f32>(0x104aa5c8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffa5c8u);
    detail::writeGuest<f32>(0x104aa618u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffffa618u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa5e8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa608u, 1.0f);
    detail::writeGuest<f32>(0x104aa60cu, 1.0f);
    detail::writeGuest<f32>(0x104aa610u, 0.0f);
    detail::writeGuest<f32>(0x104aa638u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffa638u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aa5ecu, 0.0f);
    detail::writeGuest<f32>(0x104aa5f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104aa630u, 1.0f);
    detail::writeGuest<f32>(0x104aa658u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffffa658u);
    detail::writeGuest<f32>(0x104aa670u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa66cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa668u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa604u, 1.0f);
    detail::writeGuest<f32>(0x104aa5fcu, 1.0f);
    detail::writeGuest<f32>(0x104aa600u, 0.0f);
    detail::writeGuest<f32>(0x104aa5f8u, 1.0f);
    detail::writeGuest<f32>(0x104aa648u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffa648u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa634u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021dd510, &action_helper_021dd510);

ksys::act::ai::ActionBase* action_helper_021de730(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104aa69cu, 0x0u);
    detail::writeGuest<f32>(0x104aa6d4u, 0.5f);
    detail::writeGuest<f32>(0x104aa6dcu, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffffa6dcu);
    detail::writeGuest<f32>(0x104aa6d0u, 0.5f);
    detail::writeGuest<f32>(0x104aa6a4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa710u, 0.0f);
    detail::writeGuest<f32>(0x104aa70cu, 1.0f);
    detail::writeGuest<f32>(0x104aa714u, 0.0f);
    detail::writeGuest<f32>(0x104aa6c8u, 0.5f);
    detail::writeGuest<f32>(0x104aa6ccu, 0.5f);
    detail::writeGuest<f32>(0x104aa6d8u, 1.0f);
    detail::writeGuest<f32>(0x104aa6c4u, 0.0f);
    detail::writeGuest<f32>(0x104aa6bcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa6b4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104aa6c0u, 0.0f);
    detail::writeGuest<f32>(0x104aa708u, 0.5f);
    detail::writeGuest<f32>(0x104aa6a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104aa6acu, 0.0f);
    detail::writeGuest<f32>(0x104aa704u, 1.0f);
    detail::writeGuest<f32>(0x104aa700u, 1.0f);
    detail::writeGuest<f32>(0x104aa6b0u, 0.0f);
    detail::writeGuest<f32>(0x104aa6f8u, 1.0f);
    detail::writeGuest<f32>(0x104aa71cu, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffffa71cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aa6b8u, 1.0f);
    detail::writeGuest<u32>(0x104aa6a8u, 0x8004efu);
    detail::writeGuest<f32>(0x104aa6ecu, 1.0f);
    detail::writeGuest<f32>(0x104aa72cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffa72cu);
    detail::writeGuest<f32>(0x104aa6fcu, 1.0f);
    detail::writeGuest<f32>(0x104aa6f4u, 1.0f);
    detail::writeGuest<f32>(0x104aa6f0u, 1.0f);
    detail::writeGuest<f32>(0x104aa718u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aa7a0u, 0.0f);
    detail::writeGuest<f32>(0x104aa79cu, 1.0f);
    detail::writeGuest<f32>(0x104aa758u, 1.0f);
    detail::writeGuest<f32>(0x104aa754u, 1.0f);
    detail::writeGuest<f32>(0x104aa750u, 0.0f);
    detail::writeGuest<f32>(0x104aa788u, 0.5f);
    detail::writeGuest<f32>(0x104aa74cu, 0.0f);
    detail::writeGuest<f32>(0x104aa768u, 0.5f);
    detail::writeGuest<f32>(0x104aa73cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffa73cu);
    detail::writeGuest<f32>(0x104aa78cu, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffffa78cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa75cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa77cu, 1.0f);
    detail::writeGuest<f32>(0x104aa780u, 1.0f);
    detail::writeGuest<f32>(0x104aa784u, 0.0f);
    detail::writeGuest<f32>(0x104aa7acu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffa7acu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aa760u, 0.0f);
    detail::writeGuest<f32>(0x104aa764u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104aa7a4u, 1.0f);
    detail::writeGuest<f32>(0x104aa7ccu, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffffa7ccu);
    detail::writeGuest<f32>(0x104aa7e4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa7e0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa7dcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa778u, 1.0f);
    detail::writeGuest<f32>(0x104aa770u, 1.0f);
    detail::writeGuest<f32>(0x104aa774u, 0.0f);
    detail::writeGuest<f32>(0x104aa76cu, 1.0f);
    detail::writeGuest<f32>(0x104aa7bcu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffa7bcu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa7a8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021de730, &action_helper_021de730);

ksys::act::ai::ActionBase* action_helper_021df868(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b50u);
    u32 val_2 = (0x10480000u + 0x7b50u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0xffffa048u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488778u, val_3);
    }
    if (!((param_u1 == 0x10488778u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10049fa8u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021df868, &action_helper_021df868);

ksys::act::ai::ActionBase* action_helper_021df8e0(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b54u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0xffffa078u);
        detail::writeGuest<u32>(0x10487b54u, 0x1u);
        detail::writeGuest<u32>(0x10488774u, val_2);
    }
    if (!((param_u1 == 0x10488774u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487b50u);
        u32 val_4 = (0x10480000u + 0x7b50u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10050000u + 0xffffa048u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488778u, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x10488778u))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10050000u + 0xffff9fa8u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021df8e0, &action_helper_021df8e0);

ksys::act::ai::ActionBase* action_helper_021e01d4(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b50u);
    u32 val_2 = (0x10480000u + 0x7b50u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0xffffa250u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488778u, val_3);
    }
    if (!((param_u1 == 0x10488778u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x1004a1b0u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021e01d4, &action_helper_021e01d4);

ksys::act::ai::ActionBase* action_helper_021e024c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b54u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0xffffa280u);
        detail::writeGuest<u32>(0x10487b54u, 0x1u);
        detail::writeGuest<u32>(0x10488774u, val_2);
    }
    if (!((param_u1 == 0x10488774u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487b50u);
        u32 val_4 = (0x10480000u + 0x7b50u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10050000u + 0xffffa250u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488778u, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x10488778u))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10050000u + 0xffffa1b0u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021e024c, &action_helper_021e024c);

ksys::act::ai::ActionBase* action_helper_021e0a04(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aa850u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffa850u);
    detail::writeGuest<f32>(0x104aa844u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aa84cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aa840u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aa848u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa870u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffa870u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aa84du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aa860u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffa860u);
    detail::writeGuest<f32>(0x104aa88cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa89cu, 1.0f);
    detail::writeGuest<f32>(0x104aa8c4u, 0.0f);
    detail::writeGuest<f32>(0x104aa8c0u, 1.0f);
    detail::writeGuest<f32>(0x104aa8acu, 0.5f);
    detail::writeGuest<u32>(0x104aa83cu, 0x0u);
    detail::writeGuest<f32>(0x104aa8c8u, 0.0f);
    detail::writeGuest<f32>(0x104aa8ccu, 0.5f);
    detail::writeGuest<f32>(0x104aa8f0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffa8f0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa8a0u, 1.0f);
    detail::writeGuest<f32>(0x104aa898u, 1.0f);
    detail::writeGuest<f32>(0x104aa900u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffa900u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa8d4u, 1.0f);
    detail::writeGuest<f32>(0x104aa8d8u, 0.0f);
    detail::writeGuest<f32>(0x104aa8a4u, 1.0f);
    detail::writeGuest<f32>(0x104aa8a8u, 1.0f);
    detail::writeGuest<f32>(0x104aa890u, 1.0f);
    detail::writeGuest<f32>(0x104aa894u, 1.0f);
    detail::writeGuest<f32>(0x104aa888u, 0.5f);
    detail::writeGuest<f32>(0x104aa8dcu, 1.0f);
    detail::writeGuest<f32>(0x104aa884u, 0.5f);
    detail::writeGuest<f32>(0x104aa8bcu, 1.0f);
    detail::writeGuest<f32>(0x104aa8b0u, 1.0f);
    detail::writeGuest<f32>(0x104aa8b8u, 0.0f);
    detail::writeGuest<f32>(0x104aa8d0u, 0.0f);
    detail::writeGuest<f32>(0x104aa8b4u, 0.0f);
    detail::writeGuest<f32>(0x104aa8e0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffa8e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104aa910u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffa910u);
    detail::writeGuest<f32>(0x104aa880u, 0.5f);
    detail::writeGuest<f32>(0x104aa95cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa968u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa970u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffa970u);
    detail::writeGuest<f32>(0x104aa94cu, 0.5f);
    detail::writeGuest<f32>(0x104aa988u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa940u, 1.0f);
    detail::writeGuest<f32>(0x104aa944u, 0.0f);
    detail::writeGuest<f32>(0x104aa948u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aa984u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aa980u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aa964u, 1.0f);
    detail::writeGuest<f32>(0x104aa960u, 0.0f);
    detail::writeGuest<f32>(0x104aa96cu, 0.5f);
    detail::writeGuest<f32>(0x104aa92cu, 0.5f);
    detail::writeGuest<f32>(0x104aa920u, 1.0f);
    detail::writeGuest<f32>(0x104aa924u, 1.0f);
    detail::writeGuest<f32>(0x104aa928u, 0.0f);
    detail::writeGuest<f32>(0x104aa958u, 1.0f);
    detail::writeGuest<f32>(0x104aa954u, 1.0f);
    detail::writeGuest<f32>(0x104aa950u, 0.0f);
    detail::writeGuest<f32>(0x104aa93cu, 1.0f);
    detail::writeGuest<f32>(0x104aa930u, 1.0f);
    detail::writeGuest<f32>(0x104aa938u, 1.0f);
    detail::writeGuest<f32>(0x104aa934u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021e0a04, &action_helper_021e0a04);

ksys::act::ai::ActionBase* action_helper_021e148c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aa9a0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffa9a0u);
    detail::writeGuest<f32>(0x104aa994u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aa99cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aa990u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aa998u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa9c0u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffa9c0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aa99du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aa9b0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffa9b0u);
    detail::writeGuest<f32>(0x104aa9dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aa9ecu, 1.0f);
    detail::writeGuest<f32>(0x104aaa14u, 0.0f);
    detail::writeGuest<f32>(0x104aaa10u, 1.0f);
    detail::writeGuest<f32>(0x104aa9fcu, 0.5f);
    detail::writeGuest<u32>(0x104aa98cu, 0x0u);
    detail::writeGuest<f32>(0x104aaa18u, 0.0f);
    detail::writeGuest<f32>(0x104aaa1cu, 0.5f);
    detail::writeGuest<f32>(0x104aaa40u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffaa40u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aa9f0u, 1.0f);
    detail::writeGuest<f32>(0x104aa9e8u, 1.0f);
    detail::writeGuest<f32>(0x104aaa50u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffaa50u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aaa24u, 1.0f);
    detail::writeGuest<f32>(0x104aaa28u, 0.0f);
    detail::writeGuest<f32>(0x104aa9f4u, 1.0f);
    detail::writeGuest<f32>(0x104aa9f8u, 1.0f);
    detail::writeGuest<f32>(0x104aa9e0u, 1.0f);
    detail::writeGuest<f32>(0x104aa9e4u, 1.0f);
    detail::writeGuest<f32>(0x104aa9d8u, 0.5f);
    detail::writeGuest<f32>(0x104aaa2cu, 1.0f);
    detail::writeGuest<f32>(0x104aa9d4u, 0.5f);
    detail::writeGuest<f32>(0x104aaa0cu, 1.0f);
    detail::writeGuest<f32>(0x104aaa00u, 1.0f);
    detail::writeGuest<f32>(0x104aaa08u, 0.0f);
    detail::writeGuest<f32>(0x104aaa20u, 0.0f);
    detail::writeGuest<f32>(0x104aaa04u, 0.0f);
    detail::writeGuest<f32>(0x104aaa30u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffaa30u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104aaa60u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffaa60u);
    detail::writeGuest<f32>(0x104aa9d0u, 0.5f);
    detail::writeGuest<f32>(0x104aaaacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aaab8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aaac0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffaac0u);
    detail::writeGuest<f32>(0x104aaa9cu, 0.5f);
    detail::writeGuest<f32>(0x104aaad8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aaa90u, 1.0f);
    detail::writeGuest<f32>(0x104aaa94u, 0.0f);
    detail::writeGuest<f32>(0x104aaa98u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aaad4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aaad0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aaab4u, 1.0f);
    detail::writeGuest<f32>(0x104aaab0u, 0.0f);
    detail::writeGuest<f32>(0x104aaabcu, 0.5f);
    detail::writeGuest<f32>(0x104aaa7cu, 0.5f);
    detail::writeGuest<f32>(0x104aaa70u, 1.0f);
    detail::writeGuest<f32>(0x104aaa74u, 1.0f);
    detail::writeGuest<f32>(0x104aaa78u, 0.0f);
    detail::writeGuest<f32>(0x104aaaa8u, 1.0f);
    detail::writeGuest<f32>(0x104aaaa4u, 1.0f);
    detail::writeGuest<f32>(0x104aaaa0u, 0.0f);
    detail::writeGuest<f32>(0x104aaa8cu, 1.0f);
    detail::writeGuest<f32>(0x104aaa80u, 1.0f);
    detail::writeGuest<f32>(0x104aaa88u, 1.0f);
    detail::writeGuest<f32>(0x104aaa84u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021e148c, &action_helper_021e148c);

ksys::act::ai::ActionBase* action_helper_021e49f8(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    detail::writeField<f32>(param_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    detail::writeField<f32>(param_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    f32 fval_5 = static_cast<f32>(static_cast<f64>(fval_4) * static_cast<f64>(fval_4));
    detail::writeField<f32>(param_p1, 0x4, 0.0f);
    f32 fval_6 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2), static_cast<f64>(fval_5)));
    detail::writeField<f32>(param_p1, 0x8, fval_4);
    f32 fmv_7 = fval_6;
    if (!(!((static_cast<f64>(fval_6) > static_cast<f64>(0.0f))))) {
        f64 dval_8 = (1.0 / std::sqrt(static_cast<f64>(fval_6)));
        f32 fval_9 = static_cast<f32>(dval_8 * dval_8);
        f32 fval_10 = static_cast<f32>(dval_8 * static_cast<f64>(0.5f));
        f32 fval_11 = static_cast<f32>(-std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_6),
                                                 -(static_cast<f64>(3.0f))));
        f32 fval_12 = static_cast<f32>(static_cast<f64>(fval_11) * static_cast<f64>(fval_10));
        f32 ps0_13 = detail::readField<f32>(param_p1, 0x0);
        f32 ps1_14 = detail::readField<f32>(param_p1, 0x4);
        f32 fval_15 = detail::readField<f32>(param_p1, 0x8);
        f32 ps0_16 = static_cast<f32>(static_cast<f64>(ps0_13) * static_cast<f64>(fval_12));
        f32 ps1_17 = static_cast<f32>(static_cast<f64>(ps1_14) * static_cast<f64>(fval_12));
        f32 fval_18 = static_cast<f32>(static_cast<f64>(fval_15) * static_cast<f64>(fval_12));
        detail::writeField<f32>(param_p1, 0x0, ps0_16);
        detail::writeField<f32>(param_p1, 0x4, ps1_17);
        f32 fval_19 = static_cast<f32>(static_cast<f64>(fval_6) * static_cast<f64>(fval_12));
        detail::writeField<f32>(param_p1, 0x8, fval_18);
        fmv_7 = fval_19;
    }
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fmv_7)) {
        u32 val_20 = detail::readField<u32>(param_p0, 0x0);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_20), 0x20c);
        if (!((static_cast<f64>(fval_21) < static_cast<f64>(0.0f)))) {
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        }
    } else {
        if (static_cast<f64>(fmv_7) > static_cast<f64>(1.1920929e-07f)) {
            u32 val_22 = detail::readField<u32>(param_p0, 0x0);
            f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x20c);
            if (!((static_cast<f64>(fval_23) < static_cast<f64>(0.0f)))) {
                return static_cast<ksys::act::ai::ActionBase*>(param_p0);
            }
        } else {
            u32 val_24 = detail::readField<u32>(param_p0, 0x0);
            f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x1fc);
            detail::writeField<f32>(param_p1, 0x0, fval_25);
            f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_24), 0x20c);
            detail::writeField<f32>(param_p1, 0x4, fval_26);
            f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_24), 0x21c);
            detail::writeField<f32>(param_p1, 0x8, fval_27);
            if (static_cast<f64>(fval_3) < static_cast<f64>(0.0f)) {
                return static_cast<ksys::act::ai::ActionBase*>(param_p0);
            }
        }
    }
    f32 fval_28 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_29 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_30 = (-(fval_28));
    f32 fval_31 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_32 = (-(fval_29));
    f32 fval_33 = (-(fval_31));
    detail::writeField<f32>(param_p1, 0x0, fval_30);
    detail::writeField<f32>(param_p1, 0x4, fval_32);
    detail::writeField<f32>(param_p1, 0x8, fval_33);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x021e49f8, &action_helper_021e49f8);

ksys::act::ai::ActionBase* action_helper_021e4be4(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b50u);
    u32 val_2 = (0x10480000u + 0x7b50u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0xffffb400u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488778u, val_3);
    }
    if (!((param_u1 == 0x10488778u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x1004b3b0u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021e4be4, &action_helper_021e4be4);

ksys::act::ai::ActionBase* action_helper_021e4c5c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b54u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0xffffb430u);
        detail::writeGuest<u32>(0x10487b54u, 0x1u);
        detail::writeGuest<u32>(0x10488774u, val_2);
    }
    if (!((param_u1 == 0x10488774u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487b50u);
        u32 val_4 = (0x10480000u + 0x7b50u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10050000u + 0xffffb400u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488778u, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x10488778u))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10050000u + 0xffffb3b0u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021e4c5c, &action_helper_021e4c5c);

ksys::act::ai::ActionBase* action_helper_021e5400(void* param_p0, f32 param_f0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b741a4u, val_1, param_f0);
}
BOTW_EXPORT(0x021e5400, &action_helper_021e5400);

bool action_helper_021e7090(void* self, void* heap) {
    return botw::abi::call<bool>(0x02226ed0u, self, heap);
}
BOTW_EXPORT(0x021e7090, &action_helper_021e7090);

void action_helper_021e7094(void* self, void* param_1) {
    botw::abi::call<void>(0x02226ed8u, self, param_1);
}
BOTW_EXPORT(0x021e7094, &action_helper_021e7094);

void action_helper_021e709c(void* self) { botw::abi::call<void>(0x022275acu, self); }
BOTW_EXPORT(0x021e709c, &action_helper_021e709c);

ksys::act::ai::ActionBase* action_helper_021e8844(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x021e8844, &action_helper_021e8844);

ksys::act::ai::ActionBase* action_helper_021e8dc0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x021e8dc0, &action_helper_021e8dc0);

ksys::act::ai::ActionBase* action_helper_021eb398(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048888cu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0xffffcf40u);
        detail::writeGuest<u32>(0x1048888cu, 0x1u);
        detail::writeGuest<u32>(0x10488890u, val_2);
    }
    if (!((param_u1 == 0x10488890u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x1004cf30u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x1004cf20u);
            }
            u32 val_8 = (param_u1 ^ 0x10486d38u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021eb398, &action_helper_021eb398);

ksys::act::ai::ActionBase* action_helper_021eb628(void* param_p0, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(param_p0, 0x34);
    u32 val_2 = detail::readField<u32>(param_p0, 0xc);
    u32 val_3 = detail::readField<u32>(param_p0, 0x0);
    (void)detail::readField<u32>(detail::globalPtr(val_2), 0x104);
    f32 fmv_5 = fval_1;
    if (!(!((static_cast<f64>(fval_1) < static_cast<f64>(1.0f))))) {
        fmv_5 = 1.0f;
    }
    detail::vcallAt<void>(param_p0, 0xc, 0x104, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    f32 mfv_15 = 0.0f;
    if (static_cast<s32>(param_u1) == 0) {
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        mfv_15 = fval_28;
    } else {
        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_29);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_32);
        f32 fval_34 = static_cast<f32>(static_cast<f64>(fval_31) * static_cast<f64>(fval_30));
        u32 val_35 = detail::readField<u32>(param_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_33);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_34);
        u32 val_36 = detail::readField<u32>(detail::globalPtr(val_35), 0x268);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_36);
        u32 val_37 = detail::readField<u32>(detail::globalPtr(val_35), 0x26c);
        f32 ps0_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 ps1_39 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_37);
        f32 ps0_40 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 ps1_41 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 ps0_42 = static_cast<f32>(static_cast<f64>(ps0_38) * static_cast<f64>(fval_30));
        f32 ps1_43 = static_cast<f32>(static_cast<f64>(ps1_39) * static_cast<f64>(fval_30));
        u32 val_44 = detail::readField<u32>(detail::globalPtr(val_35), 0x270);
        f32 ps0_45 = static_cast<f32>(static_cast<f64>(ps0_42) * static_cast<f64>(ps0_40));
        f32 ps1_46 = static_cast<f32>(static_cast<f64>(ps1_43) * static_cast<f64>(ps1_41));
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_44);
        f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 ps0_48 = static_cast<f32>(static_cast<f64>(ps0_45) + static_cast<f64>(ps1_46));
        f32 fval_50 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_34), static_cast<f64>(fval_47), static_cast<f64>(ps0_48)));
        f32 fmv_52 = fval_30;
        if (!(!((static_cast<f64>(fval_50) < static_cast<f64>(0.0f))))) {
            botw::abi::call<void>(0x02b746c0u, val_35, 0.99f);
            f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            fmv_52 = fval_55;
        }
        mfv_15 = fmv_52;
    }
    f32 ps0_56 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    f32 ps1_57 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 fmv_58 = mfv_15;
    if (!(!((static_cast<f64>(fmv_5) > static_cast<f64>(5.0f))))) {
        f32 fval_59 = static_cast<f32>(static_cast<f64>(mfv_15) * static_cast<f64>(1.05f));
        fmv_58 = fval_59;
    }
    f32 fval_60 = static_cast<f32>(static_cast<f64>(fmv_58) / static_cast<f64>(fmv_5));
    f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_60);
    f32 ps0_62 = static_cast<f32>(static_cast<f64>(ps0_56) * static_cast<f64>(fval_60));
    f32 ps1_63 = static_cast<f32>(static_cast<f64>(ps1_57) * static_cast<f64>(fval_60));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps0_62);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, ps1_63);
    u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    f32 fval_65 = static_cast<f32>(static_cast<f64>(fval_61) * static_cast<f64>(fval_60));
    u32 val_66 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_64);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_65);
    u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_66);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_67);
    u32 res_68 = botw::abi::call<u32>(0x0339e1a4u, val_3, detail::addOffset(stack_buf.ptr(), 0x3c));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_68);
}
BOTW_EXPORT(0x021eb628, &action_helper_021eb628);

ksys::act::ai::ActionBase* action_helper_021ecf20(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aadd4u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffadd4u);
    detail::writeGuest<f32>(0x104aadc8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aadd0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aadc4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aadccu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aadf4u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffadf4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aadd1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aade4u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffade4u);
    detail::writeGuest<f32>(0x104aae10u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aae20u, 1.0f);
    detail::writeGuest<f32>(0x104aae48u, 0.0f);
    detail::writeGuest<f32>(0x104aae44u, 1.0f);
    detail::writeGuest<f32>(0x104aae30u, 0.5f);
    detail::writeGuest<u32>(0x104aadc0u, 0x0u);
    detail::writeGuest<f32>(0x104aae4cu, 0.0f);
    detail::writeGuest<f32>(0x104aae50u, 0.5f);
    detail::writeGuest<f32>(0x104aae74u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffae74u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aae24u, 1.0f);
    detail::writeGuest<f32>(0x104aae1cu, 1.0f);
    detail::writeGuest<f32>(0x104aae84u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffae84u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aae58u, 1.0f);
    detail::writeGuest<f32>(0x104aae5cu, 0.0f);
    detail::writeGuest<f32>(0x104aae28u, 1.0f);
    detail::writeGuest<f32>(0x104aae2cu, 1.0f);
    detail::writeGuest<f32>(0x104aae14u, 1.0f);
    detail::writeGuest<f32>(0x104aae18u, 1.0f);
    detail::writeGuest<f32>(0x104aae0cu, 0.5f);
    detail::writeGuest<f32>(0x104aae60u, 1.0f);
    detail::writeGuest<f32>(0x104aae08u, 0.5f);
    detail::writeGuest<f32>(0x104aae40u, 1.0f);
    detail::writeGuest<f32>(0x104aae34u, 1.0f);
    detail::writeGuest<f32>(0x104aae3cu, 0.0f);
    detail::writeGuest<f32>(0x104aae54u, 0.0f);
    detail::writeGuest<f32>(0x104aae38u, 0.0f);
    detail::writeGuest<f32>(0x104aae64u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffae64u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104aae94u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffae94u);
    detail::writeGuest<f32>(0x104aae04u, 0.5f);
    detail::writeGuest<f32>(0x104aaee0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aaeecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aaef4u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffaef4u);
    detail::writeGuest<f32>(0x104aaed0u, 0.5f);
    detail::writeGuest<f32>(0x104aaf0cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aaec4u, 1.0f);
    detail::writeGuest<f32>(0x104aaec8u, 0.0f);
    detail::writeGuest<f32>(0x104aaeccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aaf08u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aaf04u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aaee8u, 1.0f);
    detail::writeGuest<f32>(0x104aaee4u, 0.0f);
    detail::writeGuest<f32>(0x104aaef0u, 0.5f);
    detail::writeGuest<f32>(0x104aaeb0u, 0.5f);
    detail::writeGuest<f32>(0x104aaea4u, 1.0f);
    detail::writeGuest<f32>(0x104aaea8u, 1.0f);
    detail::writeGuest<f32>(0x104aaeacu, 0.0f);
    detail::writeGuest<f32>(0x104aaedcu, 1.0f);
    detail::writeGuest<f32>(0x104aaed8u, 1.0f);
    detail::writeGuest<f32>(0x104aaed4u, 0.0f);
    detail::writeGuest<f32>(0x104aaec0u, 1.0f);
    detail::writeGuest<f32>(0x104aaeb4u, 1.0f);
    detail::writeGuest<f32>(0x104aaebcu, 1.0f);
    detail::writeGuest<f32>(0x104aaeb8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021ecf20, &action_helper_021ecf20);

ksys::act::ai::ActionBase* action_helper_021eea8c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aafa8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffafa8u);
    detail::writeGuest<f32>(0x104aaf9cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aafa4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aaf98u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aafa0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aafc8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffafc8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aafa5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aafb8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffafb8u);
    detail::writeGuest<f32>(0x104aafe4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aaff4u, 1.0f);
    detail::writeGuest<f32>(0x104ab01cu, 0.0f);
    detail::writeGuest<f32>(0x104ab018u, 1.0f);
    detail::writeGuest<f32>(0x104ab004u, 0.5f);
    detail::writeGuest<u32>(0x104aaf94u, 0x0u);
    detail::writeGuest<f32>(0x104ab020u, 0.0f);
    detail::writeGuest<f32>(0x104ab024u, 0.5f);
    detail::writeGuest<f32>(0x104ab048u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffb048u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aaff8u, 1.0f);
    detail::writeGuest<f32>(0x104aaff0u, 1.0f);
    detail::writeGuest<f32>(0x104ab058u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffb058u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab02cu, 1.0f);
    detail::writeGuest<f32>(0x104ab030u, 0.0f);
    detail::writeGuest<f32>(0x104aaffcu, 1.0f);
    detail::writeGuest<f32>(0x104ab000u, 1.0f);
    detail::writeGuest<f32>(0x104aafe8u, 1.0f);
    detail::writeGuest<f32>(0x104aafecu, 1.0f);
    detail::writeGuest<f32>(0x104aafe0u, 0.5f);
    detail::writeGuest<f32>(0x104ab034u, 1.0f);
    detail::writeGuest<f32>(0x104aafdcu, 0.5f);
    detail::writeGuest<f32>(0x104ab014u, 1.0f);
    detail::writeGuest<f32>(0x104ab008u, 1.0f);
    detail::writeGuest<f32>(0x104ab010u, 0.0f);
    detail::writeGuest<f32>(0x104ab028u, 0.0f);
    detail::writeGuest<f32>(0x104ab00cu, 0.0f);
    detail::writeGuest<f32>(0x104ab038u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffb038u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ab068u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffb068u);
    detail::writeGuest<f32>(0x104aafd8u, 0.5f);
    detail::writeGuest<f32>(0x104ab0b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab0c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab0c8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffb0c8u);
    detail::writeGuest<f32>(0x104ab0a4u, 0.5f);
    detail::writeGuest<f32>(0x104ab0e0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab098u, 1.0f);
    detail::writeGuest<f32>(0x104ab09cu, 0.0f);
    detail::writeGuest<f32>(0x104ab0a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ab0dcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab0d8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ab0bcu, 1.0f);
    detail::writeGuest<f32>(0x104ab0b8u, 0.0f);
    detail::writeGuest<f32>(0x104ab0c4u, 0.5f);
    detail::writeGuest<f32>(0x104ab084u, 0.5f);
    detail::writeGuest<f32>(0x104ab078u, 1.0f);
    detail::writeGuest<f32>(0x104ab07cu, 1.0f);
    detail::writeGuest<f32>(0x104ab080u, 0.0f);
    detail::writeGuest<f32>(0x104ab0b0u, 1.0f);
    detail::writeGuest<f32>(0x104ab0acu, 1.0f);
    detail::writeGuest<f32>(0x104ab0a8u, 0.0f);
    detail::writeGuest<f32>(0x104ab094u, 1.0f);
    detail::writeGuest<f32>(0x104ab088u, 1.0f);
    detail::writeGuest<f32>(0x104ab090u, 1.0f);
    detail::writeGuest<f32>(0x104ab08cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021eea8c, &action_helper_021eea8c);

ksys::act::ai::ActionBase* action_helper_021f0308(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    detail::writeGuest<f32>(0x104ab0e8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ab0e4u, 0x0u);
    detail::writeGuest<f32>(0x104ab138u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffffb138u);
    detail::writeGuest<u32>(0x104ab0f0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ab108u, 0.0f);
    u32 val_2 = (0x104b0000u + 0xffffb108u);
    detail::writeGuest<f32>(0x104ab170u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104ab120u, 0.0f);
    detail::writeGuest<f32>(0x104ab154u, 1.0f);
    detail::writeGuest<f32>(0x104ab160u, 1.0f);
    detail::writeGuest<f32>(0x104ab15cu, 1.0f);
    detail::writeGuest<f32>(0x104ab148u, 1.0f);
    detail::writeGuest<f32>(0x104ab16cu, 0.0f);
    detail::writeGuest<f32>(0x104ab168u, 1.0f);
    detail::writeGuest<f32>(0x104ab0ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab158u, 1.0f);
    detail::writeGuest<f32>(0x104ab11cu, 0.0f);
    detail::writeGuest<u8>(0x104ab105u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104ab150u, 1.0f);
    detail::writeGuest<f32>(0x104ab14cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ab118u, 0.0f);
    detail::writeGuest<u8>(0x104ab104u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab124u, 0.5f);
    detail::writeGuest<f32>(0x104ab134u, 1.0f);
    detail::writeGuest<f32>(0x104ab130u, 0.5f);
    detail::writeGuest<f32>(0x104ab164u, 0.5f);
    detail::writeGuest<f32>(0x104ab178u, 1.0f);
    u32 val_3 = (0x104b0000u + 0xffffb178u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ab12cu, 0.5f);
    detail::writeGuest<f32>(0x104ab188u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffb188u);
    detail::writeGuest<f32>(0x104ab128u, 0.5f);
    detail::writeGuest<f32>(0x104ab1b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ab174u, 1.0f);
    detail::writeGuest<f32>(0x104ab1d4u, 1.0f);
    detail::writeGuest<f32>(0x104ab1a4u, 0.5f);
    detail::writeGuest<f32>(0x104ab204u, 0.5f);
    detail::writeGuest<f32>(0x104ab210u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ab218u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffb218u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104ab1e8u, 1.0f);
    u32 val_6 = (0x104b0000u + 0xffffb1e8u);
    detail::writeGuest<f32>(0x104ab20cu, 1.0f);
    detail::writeGuest<f32>(0x104ab208u, 0.0f);
    detail::writeGuest<f32>(0x104ab200u, 1.0f);
    detail::writeGuest<f32>(0x104ab1fcu, 0.0f);
    detail::writeGuest<f32>(0x104ab1d0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ab1c4u, 0.5f);
    detail::writeGuest<f32>(0x104ab198u, 0.0f);
    detail::writeGuest<f32>(0x104ab19cu, 1.0f);
    detail::writeGuest<f32>(0x104ab1a0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ab1e0u, 0.0f);
    detail::writeGuest<f32>(0x104ab1dcu, 1.0f);
    detail::writeGuest<f32>(0x104ab1d8u, 1.0f);
    detail::writeGuest<u32>(0x104ab100u, 0x0u);
    detail::writeGuest<u32>(0x104ab0f8u, 0x0u);
    detail::writeGuest<f32>(0x104ab238u, 3.4028235e+38f);
    u32 val_7 = (0x104b0000u + 0xffffb238u);
    detail::writeGuest<u32>(0x104ab0fcu, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104ab0f4u, 0x0u);
    detail::writeGuest<f32>(0x104ab214u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104ab1e4u, 0.5f);
    detail::writeGuest<f32>(0x104ab1bcu, 0.0f);
    detail::writeGuest<f32>(0x104ab1c0u, 1.0f);
    detail::writeGuest<f32>(0x104ab230u, 0.0f);
    detail::writeGuest<f32>(0x104ab22cu, 0.0f);
    detail::writeGuest<f32>(0x104ab228u, 0.0f);
    detail::writeGuest<f32>(0x104ab234u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab1a8u, 0.0f);
    detail::writeGuest<f32>(0x104ab1b0u, 1.0f);
    detail::writeGuest<f32>(0x104ab1acu, 0.0f);
    detail::writeGuest<f32>(0x104ab1ccu, 1.0f);
    detail::writeGuest<f32>(0x104ab1c8u, 1.0f);
    detail::writeGuest<f32>(0x104ab1b8u, 0.0f);
    detail::writeGuest<f32>(0x104ab1f8u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104ab1b8u);
}
BOTW_EXPORT(0x021f0308, &action_helper_021f0308);

ksys::act::ai::ActionBase* action_helper_021f15cc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ab280u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffb280u);
    detail::writeGuest<f32>(0x104ab274u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ab27cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ab270u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ab278u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab2a0u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffb2a0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ab27du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ab290u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffb290u);
    detail::writeGuest<f32>(0x104ab2bcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab2ccu, 1.0f);
    detail::writeGuest<f32>(0x104ab2f4u, 0.0f);
    detail::writeGuest<f32>(0x104ab2f0u, 1.0f);
    detail::writeGuest<f32>(0x104ab2dcu, 0.5f);
    detail::writeGuest<u32>(0x104ab26cu, 0x0u);
    detail::writeGuest<f32>(0x104ab2f8u, 0.0f);
    detail::writeGuest<f32>(0x104ab2fcu, 0.5f);
    detail::writeGuest<f32>(0x104ab320u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffb320u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab2d0u, 1.0f);
    detail::writeGuest<f32>(0x104ab2c8u, 1.0f);
    detail::writeGuest<f32>(0x104ab330u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffb330u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab304u, 1.0f);
    detail::writeGuest<f32>(0x104ab308u, 0.0f);
    detail::writeGuest<f32>(0x104ab2d4u, 1.0f);
    detail::writeGuest<f32>(0x104ab2d8u, 1.0f);
    detail::writeGuest<f32>(0x104ab2c0u, 1.0f);
    detail::writeGuest<f32>(0x104ab2c4u, 1.0f);
    detail::writeGuest<f32>(0x104ab2b8u, 0.5f);
    detail::writeGuest<f32>(0x104ab30cu, 1.0f);
    detail::writeGuest<f32>(0x104ab2b4u, 0.5f);
    detail::writeGuest<f32>(0x104ab2ecu, 1.0f);
    detail::writeGuest<f32>(0x104ab2e0u, 1.0f);
    detail::writeGuest<f32>(0x104ab2e8u, 0.0f);
    detail::writeGuest<f32>(0x104ab300u, 0.0f);
    detail::writeGuest<f32>(0x104ab2e4u, 0.0f);
    detail::writeGuest<f32>(0x104ab310u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffb310u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ab340u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffb340u);
    detail::writeGuest<f32>(0x104ab2b0u, 0.5f);
    detail::writeGuest<f32>(0x104ab38cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab398u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab3a0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffb3a0u);
    detail::writeGuest<f32>(0x104ab37cu, 0.5f);
    detail::writeGuest<f32>(0x104ab3b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab370u, 1.0f);
    detail::writeGuest<f32>(0x104ab374u, 0.0f);
    detail::writeGuest<f32>(0x104ab378u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ab3b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab3b0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ab394u, 1.0f);
    detail::writeGuest<f32>(0x104ab390u, 0.0f);
    detail::writeGuest<f32>(0x104ab39cu, 0.5f);
    detail::writeGuest<f32>(0x104ab35cu, 0.5f);
    detail::writeGuest<f32>(0x104ab350u, 1.0f);
    detail::writeGuest<f32>(0x104ab354u, 1.0f);
    detail::writeGuest<f32>(0x104ab358u, 0.0f);
    detail::writeGuest<f32>(0x104ab388u, 1.0f);
    detail::writeGuest<f32>(0x104ab384u, 1.0f);
    detail::writeGuest<f32>(0x104ab380u, 0.0f);
    detail::writeGuest<f32>(0x104ab36cu, 1.0f);
    detail::writeGuest<f32>(0x104ab360u, 1.0f);
    detail::writeGuest<f32>(0x104ab368u, 1.0f);
    detail::writeGuest<f32>(0x104ab364u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021f15cc, &action_helper_021f15cc);

ksys::act::ai::ActionBase* action_helper_021f205c(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ab3e0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffb3e0u);
    detail::writeGuest<f32>(0x104ab3d4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ab3dcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ab3d0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ab3d8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab400u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffb400u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ab3ddu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104ab41cu, 0.5f);
    detail::writeGuest<f32>(0x104ab3f0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffb3f0u);
    detail::writeGuest<f32>(0x104ab42cu, 1.0f);
    detail::writeGuest<f32>(0x104ab454u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104ab43cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ab450u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104ab3bcu, 0x0u);
    detail::writeGuest<f32>(0x104ab430u, 1.0f);
    detail::writeGuest<f32>(0x104ab470u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffb470u);
    detail::writeGuest<f32>(0x104ab464u, 1.0f);
    detail::writeGuest<f32>(0x104ab468u, 0.0f);
    detail::writeGuest<f32>(0x104ab46cu, 1.0f);
    detail::writeGuest<f32>(0x104ab458u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ab480u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffb480u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ab434u, 1.0f);
    detail::writeGuest<f32>(0x104ab438u, 1.0f);
    detail::writeGuest<f32>(0x104ab490u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffb490u);
    detail::writeGuest<f32>(0x104ab428u, 1.0f);
    detail::writeGuest<f32>(0x104ab45cu, 0.5f);
    detail::writeGuest<f32>(0x104ab420u, 1.0f);
    detail::writeGuest<f32>(0x104ab424u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab460u, 0.0f);
    detail::writeGuest<f32>(0x104ab418u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab44cu, 1.0f);
    detail::writeGuest<f32>(0x104ab4a0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffb4a0u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab414u, 0.5f);
    detail::writeGuest<f32>(0x104ab440u, 1.0f);
    detail::writeGuest<f32>(0x104ab448u, 0.0f);
    detail::writeGuest<f32>(0x104ab444u, 0.0f);
    detail::writeGuest<f32>(0x104ab4bcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ab4ecu, 1.0f);
    detail::writeGuest<f32>(0x104ab410u, 0.5f);
    detail::writeGuest<f32>(0x104ab4dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab500u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffb500u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ab4ccu, 1.0f);
    detail::writeGuest<f32>(0x104ab4f8u, 1.0f);
    detail::writeGuest<u32>(0x104ab3c8u, 0x0u);
    detail::writeGuest<f32>(0x104ab518u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104ab3c4u, 0x0u);
    detail::writeGuest<f32>(0x104ab514u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104ab3c0u, 0x0u);
    detail::writeGuest<f32>(0x104ab4e8u, 1.0f);
    detail::writeGuest<f32>(0x104ab4f4u, 1.0f);
    detail::writeGuest<f32>(0x104ab4fcu, 0.5f);
    detail::writeGuest<f32>(0x104ab4c8u, 1.0f);
    detail::writeGuest<f32>(0x104ab4c4u, 0.0f);
    detail::writeGuest<f32>(0x104ab4d0u, 1.0f);
    detail::writeGuest<f32>(0x104ab4d4u, 0.0f);
    detail::writeGuest<f32>(0x104ab4d8u, 1.0f);
    detail::writeGuest<f32>(0x104ab4e4u, 1.0f);
    detail::writeGuest<f32>(0x104ab4e0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ab4b0u, 1.0f);
    detail::writeGuest<f32>(0x104ab4b4u, 1.0f);
    detail::writeGuest<f32>(0x104ab4b8u, 0.0f);
    detail::writeGuest<f32>(0x104ab510u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab4f0u, 0.0f);
    detail::writeGuest<u32>(0x104ab3ccu, 0x0u);
    detail::writeGuest<f32>(0x104ab4c0u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x021f205c, &action_helper_021f205c);

ksys::act::ai::ActionBase* action_helper_021f25a4(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    u32 val_3 = detail::readField<u32>(param_p0, 0x1c);
    u8 gflag_4 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    f32 mfv_6 = 0.0f;
    f32 mfv_7 = 0.0f;
    f32 mfv_8 = 0.0f;
    f32 mfv_9 = 0.0f;
    f32 mfv_10 = 0.0f;
    f32 mfv_11 = 0.0f;
    if (static_cast<u32>(flag_5) == static_cast<u32>(gflag_4)) {
        u32 val_27 = (val_1 + 0x1f8u);
        f32 fres_28 =
            botw::abi::call<f32>(0x03c6fe5cu, val_27, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_29 = detail::readField<u32>(param_p0, 0x24);
        u32 val_30 = detail::readField<u32>(detail::globalPtr(val_29), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_30);
        u32 val_31 = detail::readField<u32>(detail::globalPtr(val_29), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_31);
        u32 val_32 = detail::readField<u32>(detail::globalPtr(val_29), 0x8);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_32);
        f32 fval_34 = static_cast<f32>(static_cast<f64>(fval_33) * static_cast<f64>(fval_33));
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_37 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_35), static_cast<f64>(fval_35), static_cast<f64>(fval_34)));
        f32 fval_38 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_36), static_cast<f64>(fval_36), static_cast<f64>(fval_37)));
        if (static_cast<f64>(fval_38) > static_cast<f64>(0.0f)) {
            f64 dval_44 = (1.0 / std::sqrt(static_cast<f64>(fval_38)));
            f32 fval_45 = static_cast<f32>(dval_44 * dval_44);
            f32 fval_46 = static_cast<f32>(dval_44 * static_cast<f64>(0.5f));
            f32 fval_47 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_45), static_cast<f64>(fval_38), -(static_cast<f64>(3.0f))));
            f32 fval_48 = static_cast<f32>(static_cast<f64>(fval_47) * static_cast<f64>(fval_46));
            f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_50 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_51 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_52 = static_cast<f32>(static_cast<f64>(fval_49) * static_cast<f64>(fval_48));
            f32 ps0_53 = static_cast<f32>(static_cast<f64>(ps0_50) * static_cast<f64>(fval_48));
            f32 ps1_54 = static_cast<f32>(static_cast<f64>(ps1_51) * static_cast<f64>(fval_48));
            f32 ps0_55 = static_cast<f32>(static_cast<f64>(ps0_53) * static_cast<f64>(100.0f));
            f32 ps1_56 = static_cast<f32>(static_cast<f64>(ps1_54) * static_cast<f64>(100.0f));
            f32 fval_57 = static_cast<f32>(static_cast<f64>(fval_52) * static_cast<f64>(100.0f));
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_55);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_56);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_57);
        } else {
            f32 ps0_58 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_59 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_60 = static_cast<f32>(static_cast<f64>(fval_36) * static_cast<f64>(100.0f));
            f32 ps0_61 = static_cast<f32>(static_cast<f64>(ps0_58) * static_cast<f64>(100.0f));
            f32 ps1_62 = static_cast<f32>(static_cast<f64>(ps1_59) * static_cast<f64>(100.0f));
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_61);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_62);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_60);
        }
        mfv_6 = fres_28;
    } else {
        f32 mfv_63 = 0.0f;
        f32 mfv_64 = 0.0f;
        f32 mfv_65 = 0.0f;
        f32 mfv_66 = 0.0f;
        f32 mfv_67 = 0.0f;
        f32 mfv_68 = 0.0f;
        if (static_cast<s32>(val_2) == 0) {
            u32 val_84 = (val_1 + 0x1f8u);
            f32 fres_85 =
                botw::abi::call<f32>(0x03c6fe5cu, val_84, detail::addOffset(stack_buf.ptr(), 0x14));
            u32 val_86 = detail::readField<u32>(param_p0, 0x24);
            u32 val_87 = detail::readField<u32>(detail::globalPtr(val_86), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_87);
            u32 val_88 = detail::readField<u32>(detail::globalPtr(val_86), 0x4);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_88);
            u32 val_89 = detail::readField<u32>(detail::globalPtr(val_86), 0x8);
            f32 fval_90 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_89);
            f32 fval_91 = static_cast<f32>(static_cast<f64>(fval_90) * static_cast<f64>(fval_90));
            f32 fval_92 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_93 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_94 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_92), static_cast<f64>(fval_92), static_cast<f64>(fval_91)));
            f32 fval_95 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_93), static_cast<f64>(fval_93), static_cast<f64>(fval_94)));
            if (static_cast<f64>(fval_95) > static_cast<f64>(0.0f)) {
                f64 dval_101 = (1.0 / std::sqrt(static_cast<f64>(fval_95)));
                f32 fval_102 = static_cast<f32>(dval_101 * dval_101);
                f32 fval_103 = static_cast<f32>(dval_101 * static_cast<f64>(0.5f));
                f32 fval_104 = static_cast<f32>(-std::fma(static_cast<f64>(fval_102),
                                                          static_cast<f64>(fval_95),
                                                          -(static_cast<f64>(3.0f))));
                f32 fval_105 =
                    static_cast<f32>(static_cast<f64>(fval_104) * static_cast<f64>(fval_103));
                f32 fval_106 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 ps0_107 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_108 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_109 =
                    static_cast<f32>(static_cast<f64>(fval_106) * static_cast<f64>(fval_105));
                f32 ps0_110 =
                    static_cast<f32>(static_cast<f64>(ps0_107) * static_cast<f64>(fval_105));
                f32 ps1_111 =
                    static_cast<f32>(static_cast<f64>(ps1_108) * static_cast<f64>(fval_105));
                f32 ps0_112 =
                    static_cast<f32>(static_cast<f64>(ps0_110) * static_cast<f64>(100.0f));
                f32 ps1_113 =
                    static_cast<f32>(static_cast<f64>(ps1_111) * static_cast<f64>(100.0f));
                f32 fval_114 =
                    static_cast<f32>(static_cast<f64>(fval_109) * static_cast<f64>(100.0f));
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_112);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_113);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_114);
            } else {
                f32 ps0_115 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_116 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_117 =
                    static_cast<f32>(static_cast<f64>(fval_93) * static_cast<f64>(100.0f));
                f32 ps0_118 =
                    static_cast<f32>(static_cast<f64>(ps0_115) * static_cast<f64>(100.0f));
                f32 ps1_119 =
                    static_cast<f32>(static_cast<f64>(ps1_116) * static_cast<f64>(100.0f));
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_118);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_119);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_117);
            }
            mfv_63 = fres_85;
        } else {
            u32 res_120 =
                botw::abi::call<u32>(0x03985f28u, val_2, detail::addOffset(param_p0, 0x1c));
            u32 val_121 = static_cast<u32>(static_cast<s32>(res_120) >> 16);
            f32 mfv_122 = 0.0f;
            f32 mfv_123 = 0.0f;
            f32 mfv_124 = 0.0f;
            f32 mfv_125 = 0.0f;
            f32 mfv_126 = 0.0f;
            f32 mfv_127 = 0.0f;
            if (static_cast<s32>(val_121) == -1) {
                u32 val_143 = detail::readField<u32>(param_p0, 0x0);
                u32 val_144 = (val_143 + 0x1f8u);
                f32 fres_145 = botw::abi::call<f32>(0x03c6fe5cu, val_144,
                                                    detail::addOffset(stack_buf.ptr(), 0x14));
                u32 val_146 = detail::readField<u32>(param_p0, 0x24);
                u32 val_147 = detail::readField<u32>(detail::globalPtr(val_146), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_147);
                u32 val_148 = detail::readField<u32>(detail::globalPtr(val_146), 0x4);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_148);
                u32 val_149 = detail::readField<u32>(detail::globalPtr(val_146), 0x8);
                f32 fval_150 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_149);
                f32 fval_151 =
                    static_cast<f32>(static_cast<f64>(fval_150) * static_cast<f64>(fval_150));
                f32 fval_152 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_153 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_154 = static_cast<f32>(std::fma(static_cast<f64>(fval_152),
                                                         static_cast<f64>(fval_152),
                                                         static_cast<f64>(fval_151)));
                f32 fval_155 = static_cast<f32>(std::fma(static_cast<f64>(fval_153),
                                                         static_cast<f64>(fval_153),
                                                         static_cast<f64>(fval_154)));
                if (static_cast<f64>(fval_155) > static_cast<f64>(0.0f)) {
                    f64 dval_161 = (1.0 / std::sqrt(static_cast<f64>(fval_155)));
                    f32 fval_162 = static_cast<f32>(dval_161 * dval_161);
                    f32 fval_163 = static_cast<f32>(dval_161 * static_cast<f64>(0.5f));
                    f32 fval_164 = static_cast<f32>(-std::fma(static_cast<f64>(fval_162),
                                                              static_cast<f64>(fval_155),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_165 =
                        static_cast<f32>(static_cast<f64>(fval_164) * static_cast<f64>(fval_163));
                    f32 fval_166 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 ps0_167 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_168 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_169 =
                        static_cast<f32>(static_cast<f64>(fval_166) * static_cast<f64>(fval_165));
                    f32 ps0_170 =
                        static_cast<f32>(static_cast<f64>(ps0_167) * static_cast<f64>(fval_165));
                    f32 ps1_171 =
                        static_cast<f32>(static_cast<f64>(ps1_168) * static_cast<f64>(fval_165));
                    f32 ps0_172 =
                        static_cast<f32>(static_cast<f64>(ps0_170) * static_cast<f64>(100.0f));
                    f32 ps1_173 =
                        static_cast<f32>(static_cast<f64>(ps1_171) * static_cast<f64>(100.0f));
                    f32 fval_174 =
                        static_cast<f32>(static_cast<f64>(fval_169) * static_cast<f64>(100.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_172);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_173);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_174);
                } else {
                    f32 ps0_175 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_176 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_177 =
                        static_cast<f32>(static_cast<f64>(fval_153) * static_cast<f64>(100.0f));
                    f32 ps0_178 =
                        static_cast<f32>(static_cast<f64>(ps0_175) * static_cast<f64>(100.0f));
                    f32 ps1_179 =
                        static_cast<f32>(static_cast<f64>(ps1_176) * static_cast<f64>(100.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_178);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_179);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_177);
                }
                mfv_122 = fres_145;
            } else {
                u32 val_180 = static_cast<u32>(static_cast<s32>(static_cast<s16>(res_120)));
                f32 mfv_181 = 0.0f;
                f32 mfv_182 = 0.0f;
                f32 mfv_183 = 0.0f;
                f32 mfv_184 = 0.0f;
                f32 mfv_185 = 0.0f;
                f32 mfv_186 = 0.0f;
                if (static_cast<s32>(val_180) == -1) {
                    u32 val_202 = detail::readField<u32>(param_p0, 0x0);
                    u32 val_203 = (val_202 + 0x1f8u);
                    f32 fres_204 = botw::abi::call<f32>(0x03c6fe5cu, val_203,
                                                        detail::addOffset(stack_buf.ptr(), 0x14));
                    u32 val_205 = detail::readField<u32>(param_p0, 0x24);
                    u32 val_206 = detail::readField<u32>(detail::globalPtr(val_205), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_206);
                    u32 val_207 = detail::readField<u32>(detail::globalPtr(val_205), 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_207);
                    u32 val_208 = detail::readField<u32>(detail::globalPtr(val_205), 0x8);
                    f32 fval_209 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_208);
                    f32 fval_210 =
                        static_cast<f32>(static_cast<f64>(fval_209) * static_cast<f64>(fval_209));
                    f32 fval_211 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_212 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_213 = static_cast<f32>(std::fma(static_cast<f64>(fval_211),
                                                             static_cast<f64>(fval_211),
                                                             static_cast<f64>(fval_210)));
                    f32 fval_214 = static_cast<f32>(std::fma(static_cast<f64>(fval_212),
                                                             static_cast<f64>(fval_212),
                                                             static_cast<f64>(fval_213)));
                    if (static_cast<f64>(fval_214) > static_cast<f64>(0.0f)) {
                        f64 dval_220 = (1.0 / std::sqrt(static_cast<f64>(fval_214)));
                        f32 fval_221 = static_cast<f32>(dval_220 * dval_220);
                        f32 fval_222 = static_cast<f32>(dval_220 * static_cast<f64>(0.5f));
                        f32 fval_223 = static_cast<f32>(-std::fma(static_cast<f64>(fval_221),
                                                                  static_cast<f64>(fval_214),
                                                                  -(static_cast<f64>(3.0f))));
                        f32 fval_224 = static_cast<f32>(static_cast<f64>(fval_223) *
                                                        static_cast<f64>(fval_222));
                        f32 fval_225 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 ps0_226 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_227 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_228 = static_cast<f32>(static_cast<f64>(fval_225) *
                                                        static_cast<f64>(fval_224));
                        f32 ps0_229 = static_cast<f32>(static_cast<f64>(ps0_226) *
                                                       static_cast<f64>(fval_224));
                        f32 ps1_230 = static_cast<f32>(static_cast<f64>(ps1_227) *
                                                       static_cast<f64>(fval_224));
                        f32 ps0_231 =
                            static_cast<f32>(static_cast<f64>(ps0_229) * static_cast<f64>(100.0f));
                        f32 ps1_232 =
                            static_cast<f32>(static_cast<f64>(ps1_230) * static_cast<f64>(100.0f));
                        f32 fval_233 =
                            static_cast<f32>(static_cast<f64>(fval_228) * static_cast<f64>(100.0f));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_231);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_232);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_233);
                    } else {
                        f32 ps0_234 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_235 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_236 =
                            static_cast<f32>(static_cast<f64>(fval_212) * static_cast<f64>(100.0f));
                        f32 ps0_237 =
                            static_cast<f32>(static_cast<f64>(ps0_234) * static_cast<f64>(100.0f));
                        f32 ps1_238 =
                            static_cast<f32>(static_cast<f64>(ps1_235) * static_cast<f64>(100.0f));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_237);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_238);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_236);
                    }
                    mfv_181 = fres_204;
                } else {
                    u32 val_239 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                    u32 val_240 = static_cast<u32>(static_cast<s32>(res_120) >> 16);
                    u32 mval_241 = 0x0u;
                    if (!(!((val_240 < val_239)))) {
                        u32 val_242 = detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                        u32 val_243 = (val_240 << 2u);
                        u32 val_244 = detail::readGuest<u32>((val_243 + val_242));
                        mval_241 = val_244;
                    }
                    u32 val_245 = detail::readField<u32>(detail::globalPtr(mval_241), 0x0);
                    u32 val_246 = detail::readField<u32>(detail::globalPtr(val_245), 0x74);
                    u32 val_247 = detail::readField<u32>(detail::globalPtr(val_246), 0x74);
                    u32 val_248 = static_cast<u32>(static_cast<s32>(static_cast<s16>(res_120)));
                    f32 fres_249 = botw::abi::call<f32>(
                        val_247, val_245, detail::addOffset(stack_buf.ptr(), 0x14), val_248);
                    u32 val_250 = detail::readField<u32>(param_p0, 0x24);
                    u32 val_251 = detail::readField<u32>(detail::globalPtr(val_250), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_251);
                    u32 val_252 = detail::readField<u32>(detail::globalPtr(val_250), 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_252);
                    u32 val_253 = detail::readField<u32>(detail::globalPtr(val_250), 0x8);
                    f32 fval_254 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_253);
                    f32 fval_255 =
                        static_cast<f32>(static_cast<f64>(fval_254) * static_cast<f64>(fval_254));
                    f32 fval_256 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_257 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_258 = static_cast<f32>(std::fma(static_cast<f64>(fval_256),
                                                             static_cast<f64>(fval_256),
                                                             static_cast<f64>(fval_255)));
                    f32 fval_259 = static_cast<f32>(std::fma(static_cast<f64>(fval_257),
                                                             static_cast<f64>(fval_257),
                                                             static_cast<f64>(fval_258)));
                    if (!((static_cast<f64>(fval_259) > static_cast<f64>(0.0f)))) {
                        f32 ps0_265 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_266 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_267 =
                            static_cast<f32>(static_cast<f64>(fval_257) * static_cast<f64>(100.0f));
                        f32 ps0_268 =
                            static_cast<f32>(static_cast<f64>(ps0_265) * static_cast<f64>(100.0f));
                        f32 ps1_269 =
                            static_cast<f32>(static_cast<f64>(ps1_266) * static_cast<f64>(100.0f));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_268);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_269);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_267);
                    } else {
                        f64 dval_270 = (1.0 / std::sqrt(static_cast<f64>(fval_259)));
                        f32 fval_271 = static_cast<f32>(dval_270 * dval_270);
                        f32 fval_272 = static_cast<f32>(dval_270 * static_cast<f64>(0.5f));
                        f32 fval_273 = static_cast<f32>(-std::fma(static_cast<f64>(fval_271),
                                                                  static_cast<f64>(fval_259),
                                                                  -(static_cast<f64>(3.0f))));
                        f32 fval_274 = static_cast<f32>(static_cast<f64>(fval_273) *
                                                        static_cast<f64>(fval_272));
                        f32 fval_275 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 ps0_276 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_277 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_278 = static_cast<f32>(static_cast<f64>(fval_275) *
                                                        static_cast<f64>(fval_274));
                        f32 ps0_279 = static_cast<f32>(static_cast<f64>(ps0_276) *
                                                       static_cast<f64>(fval_274));
                        f32 ps1_280 = static_cast<f32>(static_cast<f64>(ps1_277) *
                                                       static_cast<f64>(fval_274));
                        f32 ps0_281 =
                            static_cast<f32>(static_cast<f64>(ps0_279) * static_cast<f64>(100.0f));
                        f32 ps1_282 =
                            static_cast<f32>(static_cast<f64>(ps1_280) * static_cast<f64>(100.0f));
                        f32 fval_283 =
                            static_cast<f32>(static_cast<f64>(fval_278) * static_cast<f64>(100.0f));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_281);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_282);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_283);
                    }
                    mfv_181 = fres_249;
                }
                mfv_122 = mfv_181;
                mfv_123 = mfv_182;
                mfv_124 = mfv_183;
                mfv_125 = mfv_184;
                mfv_126 = mfv_185;
                mfv_127 = mfv_186;
            }
            mfv_63 = mfv_122;
            mfv_64 = mfv_123;
            mfv_65 = mfv_124;
            mfv_66 = mfv_125;
            mfv_67 = mfv_126;
            mfv_68 = mfv_127;
        }
        mfv_6 = mfv_63;
        mfv_7 = mfv_64;
        mfv_8 = mfv_65;
        mfv_9 = mfv_66;
        mfv_10 = mfv_67;
        mfv_11 = mfv_68;
    }
    u32 res_284 = botw::abi::call<u32>(0x03c6fdb4u, detail::addOffset(stack_buf.ptr(), 0x14),
                                       detail::addOffset(stack_buf.ptr(), 0x8), param_u1, mfv_6,
                                       mfv_7, mfv_8, mfv_9, mfv_10, mfv_11);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_284);
}
BOTW_EXPORT(0x021f25a4, &action_helper_021f25a4);

ksys::act::ai::ActionBase* action_helper_021f2ca0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ab530u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffb530u);
    detail::writeGuest<f32>(0x104ab524u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ab52cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ab520u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ab528u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab550u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffb550u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ab52du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ab540u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffb540u);
    detail::writeGuest<f32>(0x104ab56cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab57cu, 1.0f);
    detail::writeGuest<f32>(0x104ab5a4u, 0.0f);
    detail::writeGuest<f32>(0x104ab5a0u, 1.0f);
    detail::writeGuest<f32>(0x104ab58cu, 0.5f);
    detail::writeGuest<u32>(0x104ab51cu, 0x0u);
    detail::writeGuest<f32>(0x104ab5a8u, 0.0f);
    detail::writeGuest<f32>(0x104ab5acu, 0.5f);
    detail::writeGuest<f32>(0x104ab5d0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffb5d0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab580u, 1.0f);
    detail::writeGuest<f32>(0x104ab578u, 1.0f);
    detail::writeGuest<f32>(0x104ab5e0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffb5e0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab5b4u, 1.0f);
    detail::writeGuest<f32>(0x104ab5b8u, 0.0f);
    detail::writeGuest<f32>(0x104ab584u, 1.0f);
    detail::writeGuest<f32>(0x104ab588u, 1.0f);
    detail::writeGuest<f32>(0x104ab570u, 1.0f);
    detail::writeGuest<f32>(0x104ab574u, 1.0f);
    detail::writeGuest<f32>(0x104ab568u, 0.5f);
    detail::writeGuest<f32>(0x104ab5bcu, 1.0f);
    detail::writeGuest<f32>(0x104ab564u, 0.5f);
    detail::writeGuest<f32>(0x104ab59cu, 1.0f);
    detail::writeGuest<f32>(0x104ab590u, 1.0f);
    detail::writeGuest<f32>(0x104ab598u, 0.0f);
    detail::writeGuest<f32>(0x104ab5b0u, 0.0f);
    detail::writeGuest<f32>(0x104ab594u, 0.0f);
    detail::writeGuest<f32>(0x104ab5c0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffb5c0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ab5f0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffb5f0u);
    detail::writeGuest<f32>(0x104ab560u, 0.5f);
    detail::writeGuest<f32>(0x104ab63cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab648u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab650u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffb650u);
    detail::writeGuest<f32>(0x104ab62cu, 0.5f);
    detail::writeGuest<f32>(0x104ab668u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab620u, 1.0f);
    detail::writeGuest<f32>(0x104ab624u, 0.0f);
    detail::writeGuest<f32>(0x104ab628u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ab664u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab660u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ab644u, 1.0f);
    detail::writeGuest<f32>(0x104ab640u, 0.0f);
    detail::writeGuest<f32>(0x104ab64cu, 0.5f);
    detail::writeGuest<f32>(0x104ab60cu, 0.5f);
    detail::writeGuest<f32>(0x104ab600u, 1.0f);
    detail::writeGuest<f32>(0x104ab604u, 1.0f);
    detail::writeGuest<f32>(0x104ab608u, 0.0f);
    detail::writeGuest<f32>(0x104ab638u, 1.0f);
    detail::writeGuest<f32>(0x104ab634u, 1.0f);
    detail::writeGuest<f32>(0x104ab630u, 0.0f);
    detail::writeGuest<f32>(0x104ab61cu, 1.0f);
    detail::writeGuest<f32>(0x104ab610u, 1.0f);
    detail::writeGuest<f32>(0x104ab618u, 1.0f);
    detail::writeGuest<f32>(0x104ab614u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021f2ca0, &action_helper_021f2ca0);

ksys::act::ai::ActionBase* action_helper_021f5104(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b50u);
    u32 val_2 = (0x10480000u + 0x7b50u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0xffffebb8u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488778u, val_3);
    }
    if (!((param_u1 == 0x10488778u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x1004eb68u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021f5104, &action_helper_021f5104);

ksys::act::ai::ActionBase* action_helper_021f517c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b54u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0xffffebe8u);
        detail::writeGuest<u32>(0x10487b54u, 0x1u);
        detail::writeGuest<u32>(0x10488774u, val_2);
    }
    if (!((param_u1 == 0x10488774u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487b50u);
        u32 val_4 = (0x10480000u + 0x7b50u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10050000u + 0xffffebb8u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488778u, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x10488778u))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10050000u + 0xffffeb68u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021f517c, &action_helper_021f517c);

ksys::act::ai::ActionBase* action_helper_021f57d8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ab6b8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffb6b8u);
    detail::writeGuest<f32>(0x104ab6acu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ab6b4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ab6a8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ab6b0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab6d8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffb6d8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ab6b5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ab6c8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffb6c8u);
    detail::writeGuest<f32>(0x104ab6f4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab704u, 1.0f);
    detail::writeGuest<f32>(0x104ab72cu, 0.0f);
    detail::writeGuest<f32>(0x104ab728u, 1.0f);
    detail::writeGuest<f32>(0x104ab714u, 0.5f);
    detail::writeGuest<u32>(0x104ab6a4u, 0x0u);
    detail::writeGuest<f32>(0x104ab730u, 0.0f);
    detail::writeGuest<f32>(0x104ab734u, 0.5f);
    detail::writeGuest<f32>(0x104ab758u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffb758u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab708u, 1.0f);
    detail::writeGuest<f32>(0x104ab700u, 1.0f);
    detail::writeGuest<f32>(0x104ab768u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffb768u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab73cu, 1.0f);
    detail::writeGuest<f32>(0x104ab740u, 0.0f);
    detail::writeGuest<f32>(0x104ab70cu, 1.0f);
    detail::writeGuest<f32>(0x104ab710u, 1.0f);
    detail::writeGuest<f32>(0x104ab6f8u, 1.0f);
    detail::writeGuest<f32>(0x104ab6fcu, 1.0f);
    detail::writeGuest<f32>(0x104ab6f0u, 0.5f);
    detail::writeGuest<f32>(0x104ab744u, 1.0f);
    detail::writeGuest<f32>(0x104ab6ecu, 0.5f);
    detail::writeGuest<f32>(0x104ab724u, 1.0f);
    detail::writeGuest<f32>(0x104ab718u, 1.0f);
    detail::writeGuest<f32>(0x104ab720u, 0.0f);
    detail::writeGuest<f32>(0x104ab738u, 0.0f);
    detail::writeGuest<f32>(0x104ab71cu, 0.0f);
    detail::writeGuest<f32>(0x104ab748u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffb748u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ab778u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffb778u);
    detail::writeGuest<f32>(0x104ab6e8u, 0.5f);
    detail::writeGuest<f32>(0x104ab7c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab7d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab7d8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffb7d8u);
    detail::writeGuest<f32>(0x104ab7b4u, 0.5f);
    detail::writeGuest<f32>(0x104ab7f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab7a8u, 1.0f);
    detail::writeGuest<f32>(0x104ab7acu, 0.0f);
    detail::writeGuest<f32>(0x104ab7b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ab7ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab7e8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ab7ccu, 1.0f);
    detail::writeGuest<f32>(0x104ab7c8u, 0.0f);
    detail::writeGuest<f32>(0x104ab7d4u, 0.5f);
    detail::writeGuest<f32>(0x104ab794u, 0.5f);
    detail::writeGuest<f32>(0x104ab788u, 1.0f);
    detail::writeGuest<f32>(0x104ab78cu, 1.0f);
    detail::writeGuest<f32>(0x104ab790u, 0.0f);
    detail::writeGuest<f32>(0x104ab7c0u, 1.0f);
    detail::writeGuest<f32>(0x104ab7bcu, 1.0f);
    detail::writeGuest<f32>(0x104ab7b8u, 0.0f);
    detail::writeGuest<f32>(0x104ab7a4u, 1.0f);
    detail::writeGuest<f32>(0x104ab798u, 1.0f);
    detail::writeGuest<f32>(0x104ab7a0u, 1.0f);
    detail::writeGuest<f32>(0x104ab79cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021f57d8, &action_helper_021f57d8);

ksys::act::ai::ActionBase* action_helper_021f5d68(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x10486444u);
    u32 val_2 = (0x10480000u + 0x6444u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488034u, 0x1004ee64u);
    }
    if (!((param_u1 == 0x10488034u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048634cu);
        u32 val_4 = (0x10480000u + 0x634cu);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10050000u + 0xffffed94u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488030u, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10488030u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021f5d68, &action_helper_021f5d68);

ksys::act::ai::ActionBase* action_helper_021f6e48(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ab840u, 1.0f);
    u32 val_1 = (0x104b0000u + 0xffffb840u);
    detail::writeGuest<f32>(0x104ab834u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x20, 1.0f);
    detail::writeGuest<u32>(0x104ab814u, 0x0u);
    detail::writeGuest<f32>(0x104ab818u, 0.008726646f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab830u, detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(val_1), 0x14, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x18, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x38, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x44, -1.0f);
    detail::writeGuest<u8>(0x104ab83du, static_cast<u8>(0xfeu));
    detail::writeGuest<u32>(0x104ab828u, 0x0u);
    detail::writeGuest<u32>(0x104ab824u, 0x0u);
    detail::writeGuest<u32>(0x104ab820u, 0x0u);
    detail::writeGuest<u8>(0x104ab83cu, static_cast<u8>(0x0u));
    detail::writeGuest<u32>(0x104ab838u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x3c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x24, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x40, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x10, 1.0f);
    detail::writeGuest<u32>(0x104ab82cu, 0x0u);
    detail::writeGuest<f32>(0x104ab81cu, 2.7925267f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021f6e48, &action_helper_021f6e48);

ksys::act::ai::ActionBase* action_helper_021f8b1c(void* param_p0, void* param_p1, void* param_p2) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x03c6fc8cu, param_p1, param_p2,
                          detail::addOffset(stack_buf.ptr(), 0x18));
    f32 ps0_2 = detail::readField<f32>(param_p2, 0x0);
    f32 ps1_3 = detail::readField<f32>(param_p2, 0x4);
    f32 ps0_4 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_5 = detail::readField<f32>(param_p1, 0x4);
    f32 ps0_6 = static_cast<f32>(static_cast<f64>(ps0_4) * static_cast<f64>(ps0_2));
    f32 ps1_7 = static_cast<f32>(static_cast<f64>(ps1_5) * static_cast<f64>(ps1_3));
    f32 fval_8 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_9 = static_cast<f32>(static_cast<f64>(ps0_6) + static_cast<f64>(ps1_7));
    f32 fval_11 = detail::readField<f32>(param_p2, 0x8);
    f32 fval_12 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_11), static_cast<f64>(ps0_9)));
    f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_12) + static_cast<f64>(1.0f));
    if (!((static_cast<f64>(fval_13) > static_cast<f64>(1.1920929e-06f)))) {
        detail::writeField<f32>(param_p0, 0x0, 1.0f);
        detail::writeField<f32>(param_p0, 0x4, 0.0f);
        detail::writeField<f32>(param_p0, 0x10, 1.0f);
        detail::writeField<f32>(param_p0, 0x14, 0.0f);
        detail::writeField<f32>(param_p0, 0x18, 0.0f);
        detail::writeField<f32>(param_p0, 0x1c, 0.0f);
        detail::writeField<f32>(param_p0, 0x20, 1.0f);
        detail::writeField<f32>(param_p0, 0x8, 0.0f);
        detail::writeField<f32>(param_p0, 0xc, 0.0f);
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        f32 fval_14 = static_cast<f32>(static_cast<f64>(fval_13) + static_cast<f64>(fval_13));
        f32 fmv_15 = 0.0f;
        if (!(!((static_cast<f64>(fval_14) > static_cast<f64>(0.0f))))) {
            f64 dval_17 = (1.0 / std::sqrt(static_cast<f64>(fval_14)));
            f32 fval_18 = static_cast<f32>(dval_17 * dval_17);
            f32 fval_19 = static_cast<f32>(dval_17 * static_cast<f64>(0.5f));
            f32 fval_20 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_18), static_cast<f64>(fval_14), -(static_cast<f64>(3.0f))));
            f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_20) * static_cast<f64>(fval_19));
            fmv_15 = fval_21;
        }
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_23 = static_cast<f32>(static_cast<f64>(fval_14) * static_cast<f64>(fmv_15));
        f32 ps0_24 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 ps1_25 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_22) * static_cast<f64>(fmv_15));
        f32 ps0_27 = static_cast<f32>(static_cast<f64>(ps0_24) * static_cast<f64>(fmv_15));
        f32 ps1_28 = static_cast<f32>(static_cast<f64>(ps1_25) * static_cast<f64>(fmv_15));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_26);
        f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_23) * static_cast<f64>(0.5f));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_27);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_28);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_29);
        botw::abi::call<void>(0x0203d48cu, param_p0, detail::addOffset(stack_buf.ptr(), 0x8));
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x021f8b1c, &action_helper_021f8b1c);

ksys::act::ai::ActionBase* action_helper_021f90a8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ab908u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffb908u);
    detail::writeGuest<f32>(0x104ab8fcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ab904u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ab8f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ab900u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab928u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffb928u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ab905u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ab918u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffb918u);
    detail::writeGuest<f32>(0x104ab944u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ab954u, 1.0f);
    detail::writeGuest<f32>(0x104ab97cu, 0.0f);
    detail::writeGuest<f32>(0x104ab978u, 1.0f);
    detail::writeGuest<f32>(0x104ab964u, 0.5f);
    detail::writeGuest<u32>(0x104ab8f4u, 0x0u);
    detail::writeGuest<f32>(0x104ab980u, 0.0f);
    detail::writeGuest<f32>(0x104ab984u, 0.5f);
    detail::writeGuest<f32>(0x104ab9a8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffb9a8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab958u, 1.0f);
    detail::writeGuest<f32>(0x104ab950u, 1.0f);
    detail::writeGuest<f32>(0x104ab9b8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffb9b8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ab98cu, 1.0f);
    detail::writeGuest<f32>(0x104ab990u, 0.0f);
    detail::writeGuest<f32>(0x104ab95cu, 1.0f);
    detail::writeGuest<f32>(0x104ab960u, 1.0f);
    detail::writeGuest<f32>(0x104ab948u, 1.0f);
    detail::writeGuest<f32>(0x104ab94cu, 1.0f);
    detail::writeGuest<f32>(0x104ab940u, 0.5f);
    detail::writeGuest<f32>(0x104ab994u, 1.0f);
    detail::writeGuest<f32>(0x104ab93cu, 0.5f);
    detail::writeGuest<f32>(0x104ab974u, 1.0f);
    detail::writeGuest<f32>(0x104ab968u, 1.0f);
    detail::writeGuest<f32>(0x104ab970u, 0.0f);
    detail::writeGuest<f32>(0x104ab988u, 0.0f);
    detail::writeGuest<f32>(0x104ab96cu, 0.0f);
    detail::writeGuest<f32>(0x104ab998u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffb998u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ab9c8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffb9c8u);
    detail::writeGuest<f32>(0x104ab938u, 0.5f);
    detail::writeGuest<f32>(0x104aba14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aba20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aba28u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffba28u);
    detail::writeGuest<f32>(0x104aba04u, 0.5f);
    detail::writeGuest<f32>(0x104aba40u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ab9f8u, 1.0f);
    detail::writeGuest<f32>(0x104ab9fcu, 0.0f);
    detail::writeGuest<f32>(0x104aba00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aba3cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aba38u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aba1cu, 1.0f);
    detail::writeGuest<f32>(0x104aba18u, 0.0f);
    detail::writeGuest<f32>(0x104aba24u, 0.5f);
    detail::writeGuest<f32>(0x104ab9e4u, 0.5f);
    detail::writeGuest<f32>(0x104ab9d8u, 1.0f);
    detail::writeGuest<f32>(0x104ab9dcu, 1.0f);
    detail::writeGuest<f32>(0x104ab9e0u, 0.0f);
    detail::writeGuest<f32>(0x104aba10u, 1.0f);
    detail::writeGuest<f32>(0x104aba0cu, 1.0f);
    detail::writeGuest<f32>(0x104aba08u, 0.0f);
    detail::writeGuest<f32>(0x104ab9f4u, 1.0f);
    detail::writeGuest<f32>(0x104ab9e8u, 1.0f);
    detail::writeGuest<f32>(0x104ab9f0u, 1.0f);
    detail::writeGuest<f32>(0x104ab9ecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021f90a8, &action_helper_021f90a8);

ksys::act::ai::ActionBase* action_helper_021fce84(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104abb0cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffbb0cu);
    detail::writeGuest<f32>(0x104abb00u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104abb08u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104abafcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104abb04u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abb2cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffbb2cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104abb09u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104abb1cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffbb1cu);
    detail::writeGuest<f32>(0x104abb48u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abb58u, 1.0f);
    detail::writeGuest<f32>(0x104abb80u, 0.0f);
    detail::writeGuest<f32>(0x104abb7cu, 1.0f);
    detail::writeGuest<f32>(0x104abb68u, 0.5f);
    detail::writeGuest<u32>(0x104abaf8u, 0x0u);
    detail::writeGuest<f32>(0x104abb84u, 0.0f);
    detail::writeGuest<f32>(0x104abb88u, 0.5f);
    detail::writeGuest<f32>(0x104abbacu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffbbacu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abb5cu, 1.0f);
    detail::writeGuest<f32>(0x104abb54u, 1.0f);
    detail::writeGuest<f32>(0x104abbbcu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffbbbcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abb90u, 1.0f);
    detail::writeGuest<f32>(0x104abb94u, 0.0f);
    detail::writeGuest<f32>(0x104abb60u, 1.0f);
    detail::writeGuest<f32>(0x104abb64u, 1.0f);
    detail::writeGuest<f32>(0x104abb4cu, 1.0f);
    detail::writeGuest<f32>(0x104abb50u, 1.0f);
    detail::writeGuest<f32>(0x104abb44u, 0.5f);
    detail::writeGuest<f32>(0x104abb98u, 1.0f);
    detail::writeGuest<f32>(0x104abb40u, 0.5f);
    detail::writeGuest<f32>(0x104abb78u, 1.0f);
    detail::writeGuest<f32>(0x104abb6cu, 1.0f);
    detail::writeGuest<f32>(0x104abb74u, 0.0f);
    detail::writeGuest<f32>(0x104abb8cu, 0.0f);
    detail::writeGuest<f32>(0x104abb70u, 0.0f);
    detail::writeGuest<f32>(0x104abb9cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffbb9cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104abbccu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffbbccu);
    detail::writeGuest<f32>(0x104abb3cu, 0.5f);
    detail::writeGuest<f32>(0x104abc18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abc24u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abc2cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffbc2cu);
    detail::writeGuest<f32>(0x104abc08u, 0.5f);
    detail::writeGuest<f32>(0x104abc44u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104abbfcu, 1.0f);
    detail::writeGuest<f32>(0x104abc00u, 0.0f);
    detail::writeGuest<f32>(0x104abc04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104abc40u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104abc3cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104abc20u, 1.0f);
    detail::writeGuest<f32>(0x104abc1cu, 0.0f);
    detail::writeGuest<f32>(0x104abc28u, 0.5f);
    detail::writeGuest<f32>(0x104abbe8u, 0.5f);
    detail::writeGuest<f32>(0x104abbdcu, 1.0f);
    detail::writeGuest<f32>(0x104abbe0u, 1.0f);
    detail::writeGuest<f32>(0x104abbe4u, 0.0f);
    detail::writeGuest<f32>(0x104abc14u, 1.0f);
    detail::writeGuest<f32>(0x104abc10u, 1.0f);
    detail::writeGuest<f32>(0x104abc0cu, 0.0f);
    detail::writeGuest<f32>(0x104abbf8u, 1.0f);
    detail::writeGuest<f32>(0x104abbecu, 1.0f);
    detail::writeGuest<f32>(0x104abbf4u, 1.0f);
    detail::writeGuest<f32>(0x104abbf0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021fce84, &action_helper_021fce84);

ksys::act::ai::ActionBase* action_helper_021fe334(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104abdccu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffbdccu);
    detail::writeGuest<f32>(0x104abdc0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104abdc8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104abdbcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104abdc4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abdecu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffbdecu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104abdc9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104abddcu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffbddcu);
    detail::writeGuest<f32>(0x104abe08u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abe18u, 1.0f);
    detail::writeGuest<f32>(0x104abe40u, 0.0f);
    detail::writeGuest<f32>(0x104abe3cu, 1.0f);
    detail::writeGuest<f32>(0x104abe28u, 0.5f);
    detail::writeGuest<u32>(0x104abdb8u, 0x0u);
    detail::writeGuest<f32>(0x104abe44u, 0.0f);
    detail::writeGuest<f32>(0x104abe48u, 0.5f);
    detail::writeGuest<f32>(0x104abe6cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffbe6cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abe1cu, 1.0f);
    detail::writeGuest<f32>(0x104abe14u, 1.0f);
    detail::writeGuest<f32>(0x104abe7cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffbe7cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abe50u, 1.0f);
    detail::writeGuest<f32>(0x104abe54u, 0.0f);
    detail::writeGuest<f32>(0x104abe20u, 1.0f);
    detail::writeGuest<f32>(0x104abe24u, 1.0f);
    detail::writeGuest<f32>(0x104abe0cu, 1.0f);
    detail::writeGuest<f32>(0x104abe10u, 1.0f);
    detail::writeGuest<f32>(0x104abe04u, 0.5f);
    detail::writeGuest<f32>(0x104abe58u, 1.0f);
    detail::writeGuest<f32>(0x104abe00u, 0.5f);
    detail::writeGuest<f32>(0x104abe38u, 1.0f);
    detail::writeGuest<f32>(0x104abe2cu, 1.0f);
    detail::writeGuest<f32>(0x104abe34u, 0.0f);
    detail::writeGuest<f32>(0x104abe4cu, 0.0f);
    detail::writeGuest<f32>(0x104abe30u, 0.0f);
    detail::writeGuest<f32>(0x104abe5cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffbe5cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104abe8cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffbe8cu);
    detail::writeGuest<f32>(0x104abdfcu, 0.5f);
    detail::writeGuest<f32>(0x104abed8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abee4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abeecu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffbeecu);
    detail::writeGuest<f32>(0x104abec8u, 0.5f);
    detail::writeGuest<f32>(0x104abf04u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104abebcu, 1.0f);
    detail::writeGuest<f32>(0x104abec0u, 0.0f);
    detail::writeGuest<f32>(0x104abec4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104abf00u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104abefcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104abee0u, 1.0f);
    detail::writeGuest<f32>(0x104abedcu, 0.0f);
    detail::writeGuest<f32>(0x104abee8u, 0.5f);
    detail::writeGuest<f32>(0x104abea8u, 0.5f);
    detail::writeGuest<f32>(0x104abe9cu, 1.0f);
    detail::writeGuest<f32>(0x104abea0u, 1.0f);
    detail::writeGuest<f32>(0x104abea4u, 0.0f);
    detail::writeGuest<f32>(0x104abed4u, 1.0f);
    detail::writeGuest<f32>(0x104abed0u, 1.0f);
    detail::writeGuest<f32>(0x104abeccu, 0.0f);
    detail::writeGuest<f32>(0x104abeb8u, 1.0f);
    detail::writeGuest<f32>(0x104abeacu, 1.0f);
    detail::writeGuest<f32>(0x104abeb4u, 1.0f);
    detail::writeGuest<f32>(0x104abeb0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021fe334, &action_helper_021fe334);

ksys::act::ai::ActionBase* action_helper_021ff5a8(void* param_p0, void* param_p1, void* param_p2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_p2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0294d734u, val_1, 0x0u);
    if (static_cast<s32>(res_2) == 0) {
        f32 gfval_18 = detail::readGlobal<f32>(0x204u);
        f32 gfval_19 = detail::readGlobal<f32>(0x214u);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_18);
        u32 val_20 = detail::readField<u32>(param_p0, 0x0);
        f32 gfval_21 = detail::readGlobal<f32>(0x224u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_19);
        u32 val_22 = (val_20 + 0x1f8u);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_21);
        botw::abi::call<void>(0x03c6fe5cu, val_22, param_p1);
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_25);
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_25);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_26);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_26);
    } else {
        botw::abi::call<void>(0x024a02b8u, res_2, detail::addOffset(stack_buf.ptr(), 0x38));
        u32 val_28 = (res_2 + 0x1f8u);
        botw::abi::call<void>(0x03c6fdb4u, val_28, detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_30 = detail::readField<u32>(param_p0, 0x0);
        u32 val_31 = (val_30 + 0x1f8u);
        botw::abi::call<void>(0x03c6fe5cu, val_31, param_p1);
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_33);
        u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_34);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_35);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_33);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_35);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_34);
    }
    f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_37 = static_cast<f32>(static_cast<f64>(fval_36) - static_cast<f64>(1.0f));
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    u32 val_39 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_40 = static_cast<f32>(static_cast<f64>(fval_38) + static_cast<f64>(1.0f));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_37);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_40);
    u32 res_41 = botw::abi::call<u32>(0x02b67a70u, detail::addOffset(stack_buf.ptr(), 0x20),
                                      detail::addOffset(stack_buf.ptr(), 0x14), 0x0u, val_39,
                                      detail::addOffset(stack_buf.ptr(), 0x2c), 0x0u, 0x0u, 0.0f);
    if (static_cast<s32>(res_41) == 0) {
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(param_p1, 0xc, fval_42);
        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(param_p1, 0x1c, fval_43);
        detail::writeField<f32>(param_p1, 0x2c, fval_44);
    } else {
        f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(param_p1, 0xc, fval_45);
        f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(param_p1, 0x1c, fval_46);
        detail::writeField<f32>(param_p1, 0x2c, fval_47);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_41);
}
BOTW_EXPORT(0x021ff5a8, &action_helper_021ff5a8);

ksys::act::ai::ActionBase* action_helper_021ff7c8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104abf40u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffbf40u);
    detail::writeGuest<f32>(0x104abf34u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104abf3cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104abf30u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104abf38u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abf60u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffbf60u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104abf3du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104abf50u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffbf50u);
    detail::writeGuest<f32>(0x104abf7cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104abf8cu, 1.0f);
    detail::writeGuest<f32>(0x104abfb4u, 0.0f);
    detail::writeGuest<f32>(0x104abfb0u, 1.0f);
    detail::writeGuest<f32>(0x104abf9cu, 0.5f);
    detail::writeGuest<u32>(0x104abf2cu, 0x0u);
    detail::writeGuest<f32>(0x104abfb8u, 0.0f);
    detail::writeGuest<f32>(0x104abfbcu, 0.5f);
    detail::writeGuest<f32>(0x104abfe0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffbfe0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abf90u, 1.0f);
    detail::writeGuest<f32>(0x104abf88u, 1.0f);
    detail::writeGuest<f32>(0x104abff0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffbff0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104abfc4u, 1.0f);
    detail::writeGuest<f32>(0x104abfc8u, 0.0f);
    detail::writeGuest<f32>(0x104abf94u, 1.0f);
    detail::writeGuest<f32>(0x104abf98u, 1.0f);
    detail::writeGuest<f32>(0x104abf80u, 1.0f);
    detail::writeGuest<f32>(0x104abf84u, 1.0f);
    detail::writeGuest<f32>(0x104abf78u, 0.5f);
    detail::writeGuest<f32>(0x104abfccu, 1.0f);
    detail::writeGuest<f32>(0x104abf74u, 0.5f);
    detail::writeGuest<f32>(0x104abfacu, 1.0f);
    detail::writeGuest<f32>(0x104abfa0u, 1.0f);
    detail::writeGuest<f32>(0x104abfa8u, 0.0f);
    detail::writeGuest<f32>(0x104abfc0u, 0.0f);
    detail::writeGuest<f32>(0x104abfa4u, 0.0f);
    detail::writeGuest<f32>(0x104abfd0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffbfd0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ac000u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffc000u);
    detail::writeGuest<f32>(0x104abf70u, 0.5f);
    detail::writeGuest<f32>(0x104ac04cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac058u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac060u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffc060u);
    detail::writeGuest<f32>(0x104ac03cu, 0.5f);
    detail::writeGuest<f32>(0x104ac078u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac030u, 1.0f);
    detail::writeGuest<f32>(0x104ac034u, 0.0f);
    detail::writeGuest<f32>(0x104ac038u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac074u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac070u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ac054u, 1.0f);
    detail::writeGuest<f32>(0x104ac050u, 0.0f);
    detail::writeGuest<f32>(0x104ac05cu, 0.5f);
    detail::writeGuest<f32>(0x104ac01cu, 0.5f);
    detail::writeGuest<f32>(0x104ac010u, 1.0f);
    detail::writeGuest<f32>(0x104ac014u, 1.0f);
    detail::writeGuest<f32>(0x104ac018u, 0.0f);
    detail::writeGuest<f32>(0x104ac048u, 1.0f);
    detail::writeGuest<f32>(0x104ac044u, 1.0f);
    detail::writeGuest<f32>(0x104ac040u, 0.0f);
    detail::writeGuest<f32>(0x104ac02cu, 1.0f);
    detail::writeGuest<f32>(0x104ac020u, 1.0f);
    detail::writeGuest<f32>(0x104ac028u, 1.0f);
    detail::writeGuest<f32>(0x104ac024u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x021ff7c8, &action_helper_021ff7c8);

ksys::act::ai::ActionBase* action_helper_02200568(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ac0a0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffc0a0u);
    detail::writeGuest<f32>(0x104ac094u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ac09cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ac090u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ac098u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac0c0u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffc0c0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ac09du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ac0b0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffc0b0u);
    detail::writeGuest<f32>(0x104ac0dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac0ecu, 1.0f);
    detail::writeGuest<f32>(0x104ac114u, 0.0f);
    detail::writeGuest<f32>(0x104ac110u, 1.0f);
    detail::writeGuest<f32>(0x104ac0fcu, 0.5f);
    detail::writeGuest<u32>(0x104ac08cu, 0x0u);
    detail::writeGuest<f32>(0x104ac118u, 0.0f);
    detail::writeGuest<f32>(0x104ac11cu, 0.5f);
    detail::writeGuest<f32>(0x104ac140u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffc140u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac0f0u, 1.0f);
    detail::writeGuest<f32>(0x104ac0e8u, 1.0f);
    detail::writeGuest<f32>(0x104ac150u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffc150u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac124u, 1.0f);
    detail::writeGuest<f32>(0x104ac128u, 0.0f);
    detail::writeGuest<f32>(0x104ac0f4u, 1.0f);
    detail::writeGuest<f32>(0x104ac0f8u, 1.0f);
    detail::writeGuest<f32>(0x104ac0e0u, 1.0f);
    detail::writeGuest<f32>(0x104ac0e4u, 1.0f);
    detail::writeGuest<f32>(0x104ac0d8u, 0.5f);
    detail::writeGuest<f32>(0x104ac12cu, 1.0f);
    detail::writeGuest<f32>(0x104ac0d4u, 0.5f);
    detail::writeGuest<f32>(0x104ac10cu, 1.0f);
    detail::writeGuest<f32>(0x104ac100u, 1.0f);
    detail::writeGuest<f32>(0x104ac108u, 0.0f);
    detail::writeGuest<f32>(0x104ac120u, 0.0f);
    detail::writeGuest<f32>(0x104ac104u, 0.0f);
    detail::writeGuest<f32>(0x104ac130u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffc130u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ac160u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffc160u);
    detail::writeGuest<f32>(0x104ac0d0u, 0.5f);
    detail::writeGuest<f32>(0x104ac1acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac1b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac1c0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffc1c0u);
    detail::writeGuest<f32>(0x104ac19cu, 0.5f);
    detail::writeGuest<f32>(0x104ac1d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac190u, 1.0f);
    detail::writeGuest<f32>(0x104ac194u, 0.0f);
    detail::writeGuest<f32>(0x104ac198u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac1d4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac1d0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ac1b4u, 1.0f);
    detail::writeGuest<f32>(0x104ac1b0u, 0.0f);
    detail::writeGuest<f32>(0x104ac1bcu, 0.5f);
    detail::writeGuest<f32>(0x104ac17cu, 0.5f);
    detail::writeGuest<f32>(0x104ac170u, 1.0f);
    detail::writeGuest<f32>(0x104ac174u, 1.0f);
    detail::writeGuest<f32>(0x104ac178u, 0.0f);
    detail::writeGuest<f32>(0x104ac1a8u, 1.0f);
    detail::writeGuest<f32>(0x104ac1a4u, 1.0f);
    detail::writeGuest<f32>(0x104ac1a0u, 0.0f);
    detail::writeGuest<f32>(0x104ac18cu, 1.0f);
    detail::writeGuest<f32>(0x104ac180u, 1.0f);
    detail::writeGuest<f32>(0x104ac188u, 1.0f);
    detail::writeGuest<f32>(0x104ac184u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02200568, &action_helper_02200568);

ksys::act::ai::ActionBase* action_helper_022021d4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ac204u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffc204u);
    detail::writeGuest<f32>(0x104ac1f8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ac200u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ac1f4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ac1fcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac224u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffc224u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ac201u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ac214u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffc214u);
    detail::writeGuest<f32>(0x104ac240u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac250u, 1.0f);
    detail::writeGuest<f32>(0x104ac278u, 0.0f);
    detail::writeGuest<f32>(0x104ac274u, 1.0f);
    detail::writeGuest<f32>(0x104ac260u, 0.5f);
    detail::writeGuest<u32>(0x104ac1f0u, 0x0u);
    detail::writeGuest<f32>(0x104ac27cu, 0.0f);
    detail::writeGuest<f32>(0x104ac280u, 0.5f);
    detail::writeGuest<f32>(0x104ac2a4u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffc2a4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac254u, 1.0f);
    detail::writeGuest<f32>(0x104ac24cu, 1.0f);
    detail::writeGuest<f32>(0x104ac2b4u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffc2b4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac288u, 1.0f);
    detail::writeGuest<f32>(0x104ac28cu, 0.0f);
    detail::writeGuest<f32>(0x104ac258u, 1.0f);
    detail::writeGuest<f32>(0x104ac25cu, 1.0f);
    detail::writeGuest<f32>(0x104ac244u, 1.0f);
    detail::writeGuest<f32>(0x104ac248u, 1.0f);
    detail::writeGuest<f32>(0x104ac23cu, 0.5f);
    detail::writeGuest<f32>(0x104ac290u, 1.0f);
    detail::writeGuest<f32>(0x104ac238u, 0.5f);
    detail::writeGuest<f32>(0x104ac270u, 1.0f);
    detail::writeGuest<f32>(0x104ac264u, 1.0f);
    detail::writeGuest<f32>(0x104ac26cu, 0.0f);
    detail::writeGuest<f32>(0x104ac284u, 0.0f);
    detail::writeGuest<f32>(0x104ac268u, 0.0f);
    detail::writeGuest<f32>(0x104ac294u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffc294u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ac2c4u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffc2c4u);
    detail::writeGuest<f32>(0x104ac234u, 0.5f);
    detail::writeGuest<f32>(0x104ac310u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac31cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac324u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffc324u);
    detail::writeGuest<f32>(0x104ac300u, 0.5f);
    detail::writeGuest<f32>(0x104ac33cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac2f4u, 1.0f);
    detail::writeGuest<f32>(0x104ac2f8u, 0.0f);
    detail::writeGuest<f32>(0x104ac2fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac338u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac334u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ac318u, 1.0f);
    detail::writeGuest<f32>(0x104ac314u, 0.0f);
    detail::writeGuest<f32>(0x104ac320u, 0.5f);
    detail::writeGuest<f32>(0x104ac2e0u, 0.5f);
    detail::writeGuest<f32>(0x104ac2d4u, 1.0f);
    detail::writeGuest<f32>(0x104ac2d8u, 1.0f);
    detail::writeGuest<f32>(0x104ac2dcu, 0.0f);
    detail::writeGuest<f32>(0x104ac30cu, 1.0f);
    detail::writeGuest<f32>(0x104ac308u, 1.0f);
    detail::writeGuest<f32>(0x104ac304u, 0.0f);
    detail::writeGuest<f32>(0x104ac2f0u, 1.0f);
    detail::writeGuest<f32>(0x104ac2e4u, 1.0f);
    detail::writeGuest<f32>(0x104ac2ecu, 1.0f);
    detail::writeGuest<f32>(0x104ac2e8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022021d4, &action_helper_022021d4);

ksys::act::ai::ActionBase* action_helper_02206d84(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10488ae0u);
    u32 val_2 = (0x10490000u + 0xffff8ae0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0x2c58u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488ae4u, val_3);
    }
    if (!((param_u1 == 0x10488ae4u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10052c08u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02206d84, &action_helper_02206d84);

ksys::act::ai::ActionBase* action_helper_02207cb4(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104ac464u, 0x8004efu);
    detail::writeGuest<f32>(0x104ac460u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac494u, 0.0f);
    detail::writeGuest<u32>(0x104ac474u, 0x0u);
    detail::writeGuest<u32>(0x104ac470u, 0x0u);
    detail::writeGuest<f32>(0x104ac488u, 1.0f);
    detail::writeGuest<u32>(0x104ac458u, 0x0u);
    detail::writeGuest<u8>(0x104ac479u, static_cast<u8>(0xfeu));
    detail::writeGuest<u32>(0x104ac46cu, 0x0u);
    detail::writeGuest<f32>(0x104ac4b8u, 0.5f);
    detail::writeGuest<f32>(0x104ac45cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104ac4c8u, 1.0f);
    detail::writeGuest<f32>(0x104ac4a8u, 1.0f);
    detail::writeGuest<f32>(0x104ac490u, 0.0f);
    detail::writeGuest<f32>(0x104ac4dcu, 1.0f);
    u32 val_1 = (0x104b0000u + 0xffffc4dcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac4d4u, 1.0f);
    detail::writeGuest<f32>(0x104ac49cu, 0.5f);
    detail::writeGuest<u8>(0x104ac478u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac4f8u, 0.5f);
    detail::writeGuest<f32>(0x104ac4c4u, 1.0f);
    detail::writeGuest<f32>(0x104ac504u, 0.0f);
    detail::writeGuest<f32>(0x104ac500u, 1.0f);
    detail::writeGuest<f32>(0x104ac4c0u, 1.0f);
    detail::writeGuest<f32>(0x104ac48cu, 0.0f);
    detail::writeGuest<f32>(0x104ac4fcu, 0.0f);
    detail::writeGuest<f32>(0x104ac510u, 1.0f);
    detail::writeGuest<f32>(0x104ac50cu, 0.0f);
    detail::writeGuest<f32>(0x104ac514u, 0.0f);
    detail::writeGuest<f32>(0x104ac518u, 0.5f);
    detail::writeGuest<f32>(0x104ac47cu, 0.0f);
    detail::writeGuest<f32>(0x104ac4d0u, 1.0f);
    detail::writeGuest<f32>(0x104ac4a0u, 0.5f);
    detail::writeGuest<f32>(0x104ac4ccu, 1.0f);
    detail::writeGuest<u32>(0x104ac468u, 0x0u);
    detail::writeGuest<f32>(0x104ac528u, 1.0f);
    detail::writeGuest<f32>(0x104ac4bcu, 1.0f);
    detail::writeGuest<f32>(0x104ac4f4u, 0.0f);
    detail::writeGuest<f32>(0x104ac55cu, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffffc55cu);
    detail::writeGuest<f32>(0x104ac538u, 0.5f);
    detail::writeGuest<f32>(0x104ac4f0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac4ecu, 1.0f);
    detail::writeGuest<f32>(0x104ac4a4u, 0.5f);
    detail::writeGuest<f32>(0x104ac4d8u, 0.5f);
    detail::writeGuest<f32>(0x104ac548u, 1.0f);
    detail::writeGuest<f32>(0x104ac584u, 1.0f);
    detail::writeGuest<f32>(0x104ac484u, 0.0f);
    detail::writeGuest<f32>(0x104ac508u, 1.0f);
    detail::writeGuest<f32>(0x104ac580u, 1.0f);
    detail::writeGuest<f32>(0x104ac57cu, 0.0f);
    detail::writeGuest<f32>(0x104ac498u, 0.5f);
    detail::writeGuest<f32>(0x104ac544u, 0.0f);
    detail::writeGuest<f32>(0x104ac5acu, 3.4028235e+38f);
    u32 val_3 = (0x104b0000u + 0xffffc5acu);
    detail::writeGuest<f32>(0x104ac540u, 1.0f);
    detail::writeGuest<f32>(0x104ac53cu, 1.0f);
    detail::writeGuest<f32>(0x104ac4b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac4b0u, 0.5f);
    detail::writeGuest<f32>(0x104ac4acu, 0.5f);
    detail::writeGuest<f32>(0x104ac554u, 0.0f);
    detail::writeGuest<f32>(0x104ac550u, 1.0f);
    detail::writeGuest<f32>(0x104ac54cu, 1.0f);
    detail::writeGuest<f32>(0x104ac578u, 0.5f);
    detail::writeGuest<f32>(0x104ac574u, 1.0f);
    detail::writeGuest<f32>(0x104ac570u, 0.0f);
    detail::writeGuest<f32>(0x104ac56cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac534u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac58cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffc58cu);
    detail::writeGuest<f32>(0x104ac5a4u, 0.0f);
    detail::writeGuest<f32>(0x104ac5a0u, 0.0f);
    detail::writeGuest<f32>(0x104ac59cu, 0.0f);
    detail::writeGuest<f32>(0x104ac5a8u, 0.0f);
    detail::writeGuest<f32>(0x104ac480u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104ac558u, 0.5f);
    detail::writeGuest<f32>(0x104ac51cu, 0.0f);
    detail::writeGuest<f32>(0x104ac524u, 1.0f);
    detail::writeGuest<f32>(0x104ac520u, 0.0f);
    detail::writeGuest<f32>(0x104ac530u, 0.0f);
    detail::writeGuest<f32>(0x104ac588u, 1.0f);
    detail::writeGuest<f32>(0x104ac52cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104ac51cu);
}
BOTW_EXPORT(0x02207cb4, &action_helper_02207cb4);

ksys::act::ai::ActionBase* action_helper_02208dbc(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ac5f4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104ac600u, 0x0u);
    detail::writeGuest<u32>(0x104ac5fcu, 0x0u);
    detail::writeGuest<u32>(0x104ac604u, 0x0u);
    detail::writeGuest<f32>(0x104ac610u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffc610u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104ac60cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ac5f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u8>(0x104ac60du, static_cast<u8>(0xfeu));
    detail::writeGuest<u32>(0x104ac5f8u, 0x8004efu);
    detail::writeGuest<f32>(0x104ac62cu, 0.5f);
    detail::writeGuest<f32>(0x104ac624u, 0.0f);
    detail::writeGuest<u32>(0x104ac5ecu, 0x0u);
    detail::writeGuest<f32>(0x104ac64cu, 0.5f);
    detail::writeGuest<f32>(0x104ac664u, 1.0f);
    detail::writeGuest<u32>(0x104ac608u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac650u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xffffc650u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ac640u, 0.5f);
    detail::writeGuest<f32>(0x104ac63cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac638u, 0.5f);
    detail::writeGuest<f32>(0x104ac634u, 0.5f);
    detail::writeGuest<f32>(0x104ac644u, 0.5f);
    detail::writeGuest<f32>(0x104ac648u, 0.5f);
    detail::writeGuest<f32>(0x104ac628u, 0.0f);
    detail::writeGuest<f32>(0x104ac620u, 0.0f);
    detail::writeGuest<f32>(0x104ac6c0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffc6c0u);
    detail::writeGuest<f32>(0x104ac6acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac68cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac6b8u, 1.0f);
    detail::writeGuest<f32>(0x104ac6b0u, 0.0f);
    detail::writeGuest<f32>(0x104ac630u, 0.5f);
    detail::writeGuest<f32>(0x104ac670u, 1.0f);
    u32 val_4 = (0x104b0000u + 0xffffc670u);
    detail::writeGuest<f32>(0x104ac69cu, 1.0f);
    detail::writeGuest<f32>(0x104ac6f4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac6f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac6dcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104ac660u, 1.0f);
    detail::writeGuest<f32>(0x104ac668u, 1.0f);
    detail::writeGuest<f32>(0x104ac6b4u, 0.0f);
    detail::writeGuest<f32>(0x104ac6f8u, 1.0f);
    detail::writeGuest<f32>(0x104ac6e8u, 0.0f);
    detail::writeGuest<f32>(0x104ac6fcu, 1.0f);
    detail::writeGuest<f32>(0x104ac66cu, 0.5f);
    detail::writeGuest<f32>(0x104ac6e4u, 1.0f);
    detail::writeGuest<f32>(0x104ac6a8u, 0.0f);
    detail::writeGuest<f32>(0x104ac6e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac6d8u, 0.0f);
    detail::writeGuest<f32>(0x104ac6a4u, 1.0f);
    detail::writeGuest<f32>(0x104ac6d4u, 1.0f);
    detail::writeGuest<f32>(0x104ac6ecu, 0.5f);
    detail::writeGuest<f32>(0x104ac690u, 0.0f);
    detail::writeGuest<f32>(0x104ac680u, 1.0f);
    detail::writeGuest<f32>(0x104ac684u, 0.0f);
    detail::writeGuest<f32>(0x104ac72cu, 0.5f);
    detail::writeGuest<f32>(0x104ac738u, 0.0f);
    detail::writeGuest<f32>(0x104ac720u, 0.0f);
    detail::writeGuest<f32>(0x104ac724u, 1.0f);
    detail::writeGuest<f32>(0x104ac6d0u, 1.0f);
    detail::writeGuest<f32>(0x104ac734u, 0.0f);
    detail::writeGuest<f32>(0x104ac740u, 3.4028235e+38f);
    u32 val_5 = (0x104b0000u + 0xffffc740u);
    detail::writeGuest<f32>(0x104ac698u, 0.0f);
    detail::writeGuest<f32>(0x104ac71cu, 1.0f);
    detail::writeGuest<f32>(0x104ac6a0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac70cu, 0.5f);
    detail::writeGuest<f32>(0x104ac688u, 0.0f);
    detail::writeGuest<f32>(0x104ac694u, 1.0f);
    detail::writeGuest<f32>(0x104ac728u, 1.0f);
    detail::writeGuest<f32>(0x104ac6bcu, 1.0f);
    detail::writeGuest<f32>(0x104ac730u, 0.0f);
    detail::writeGuest<f32>(0x104ac73cu, 0.0f);
    detail::writeGuest<f32>(0x104ac710u, 0.0f);
    detail::writeGuest<f32>(0x104ac708u, 1.0f);
    detail::writeGuest<f32>(0x104ac704u, 0.0f);
    detail::writeGuest<f32>(0x104ac700u, 1.0f);
    detail::writeGuest<f32>(0x104ac718u, 1.0f);
    detail::writeGuest<f32>(0x104ac714u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 3.4028235e+38f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104ac680u);
}
BOTW_EXPORT(0x02208dbc, &action_helper_02208dbc);

ksys::act::ai::ActionBase* action_helper_0220b51c(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    detail::writeGuest<f32>(0x104ac774u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ac770u, 0x0u);
    detail::writeGuest<f32>(0x104ac7c4u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xffffc7c4u);
    detail::writeGuest<u32>(0x104ac77cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ac794u, 0.0f);
    u32 val_2 = (0x104b0000u + 0xffffc794u);
    detail::writeGuest<f32>(0x104ac7fcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104ac7acu, 0.0f);
    detail::writeGuest<f32>(0x104ac7e0u, 1.0f);
    detail::writeGuest<f32>(0x104ac7ecu, 1.0f);
    detail::writeGuest<f32>(0x104ac7e8u, 1.0f);
    detail::writeGuest<f32>(0x104ac7d4u, 1.0f);
    detail::writeGuest<f32>(0x104ac7f8u, 0.0f);
    detail::writeGuest<f32>(0x104ac7f4u, 1.0f);
    detail::writeGuest<f32>(0x104ac778u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac7e4u, 1.0f);
    detail::writeGuest<f32>(0x104ac7a8u, 0.0f);
    detail::writeGuest<u8>(0x104ac791u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104ac7dcu, 1.0f);
    detail::writeGuest<f32>(0x104ac7d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac7a4u, 0.0f);
    detail::writeGuest<u8>(0x104ac790u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac7b0u, 0.5f);
    detail::writeGuest<f32>(0x104ac7c0u, 1.0f);
    detail::writeGuest<f32>(0x104ac7bcu, 0.5f);
    detail::writeGuest<f32>(0x104ac7f0u, 0.5f);
    detail::writeGuest<f32>(0x104ac804u, 1.0f);
    u32 val_3 = (0x104b0000u + 0xffffc804u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac7b8u, 0.5f);
    detail::writeGuest<f32>(0x104ac814u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffc814u);
    detail::writeGuest<f32>(0x104ac7b4u, 0.5f);
    detail::writeGuest<f32>(0x104ac840u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac800u, 1.0f);
    detail::writeGuest<f32>(0x104ac860u, 1.0f);
    detail::writeGuest<f32>(0x104ac830u, 0.5f);
    detail::writeGuest<f32>(0x104ac890u, 0.5f);
    detail::writeGuest<f32>(0x104ac89cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ac8a4u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffc8a4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104ac874u, 1.0f);
    u32 val_6 = (0x104b0000u + 0xffffc874u);
    detail::writeGuest<f32>(0x104ac898u, 1.0f);
    detail::writeGuest<f32>(0x104ac894u, 0.0f);
    detail::writeGuest<f32>(0x104ac88cu, 1.0f);
    detail::writeGuest<f32>(0x104ac888u, 0.0f);
    detail::writeGuest<f32>(0x104ac85cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ac850u, 0.5f);
    detail::writeGuest<f32>(0x104ac824u, 0.0f);
    detail::writeGuest<f32>(0x104ac828u, 1.0f);
    detail::writeGuest<f32>(0x104ac82cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ac86cu, 0.0f);
    detail::writeGuest<f32>(0x104ac868u, 1.0f);
    detail::writeGuest<f32>(0x104ac864u, 1.0f);
    detail::writeGuest<u32>(0x104ac78cu, 0x0u);
    detail::writeGuest<u32>(0x104ac784u, 0x0u);
    detail::writeGuest<f32>(0x104ac8c4u, 3.4028235e+38f);
    u32 val_7 = (0x104b0000u + 0xffffc8c4u);
    detail::writeGuest<u32>(0x104ac788u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104ac780u, 0x0u);
    detail::writeGuest<f32>(0x104ac8a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104ac870u, 0.5f);
    detail::writeGuest<f32>(0x104ac848u, 0.0f);
    detail::writeGuest<f32>(0x104ac84cu, 1.0f);
    detail::writeGuest<f32>(0x104ac8bcu, 0.0f);
    detail::writeGuest<f32>(0x104ac8b8u, 0.0f);
    detail::writeGuest<f32>(0x104ac8b4u, 0.0f);
    detail::writeGuest<f32>(0x104ac8c0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac834u, 0.0f);
    detail::writeGuest<f32>(0x104ac83cu, 1.0f);
    detail::writeGuest<f32>(0x104ac838u, 0.0f);
    detail::writeGuest<f32>(0x104ac858u, 1.0f);
    detail::writeGuest<f32>(0x104ac854u, 1.0f);
    detail::writeGuest<f32>(0x104ac844u, 0.0f);
    detail::writeGuest<f32>(0x104ac884u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104ac844u);
}
BOTW_EXPORT(0x0220b51c, &action_helper_0220b51c);

ksys::act::ai::ActionBase* action_helper_0220ba64(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10488b28u);
    u32 val_2 = (0x10490000u + 0xffff8b28u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0x3a40u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488b2cu, val_3);
    }
    if (!((param_u1 == 0x10488b2cu))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10053870u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0220ba64, &action_helper_0220ba64);

ksys::act::ai::ActionBase* action_helper_0220badc(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10488b20u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0x3970u);
        detail::writeGuest<u32>(0x10488b20u, 0x1u);
        detail::writeGuest<u32>(0x10488b24u, val_2);
    }
    if (!((param_u1 == 0x10488b24u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10488b28u);
        u32 val_4 = (0x10490000u + 0xffff8b28u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488b2cu, 0x10053a40u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10488b2cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_7 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, 0x10053870u);
            }
            u32 val_8 = (param_u1 ^ 0x10487120u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0220badc, &action_helper_0220badc);

ksys::act::ai::ActionBase* action_helper_0220bb98(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x104887ccu);
    u32 val_2 = (0x10490000u + 0xffff87ccu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0x3a40u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x104887d0u, val_3);
    }
    if (!((param_u1 == 0x104887d0u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10053870u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0220bb98, &action_helper_0220bb98);

ksys::act::ai::ActionBase* action_helper_0220bc10(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104887c4u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10050000u + 0x39c0u);
        detail::writeGuest<u32>(0x104887c4u, 0x1u);
        detail::writeGuest<u32>(0x104887c8u, val_2);
    }
    if (!((param_u1 == 0x104887c8u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x104887ccu);
        u32 val_4 = (0x10490000u + 0xffff87ccu);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x104887d0u, 0x10053a40u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x104887d0u))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_7 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, 0x10053870u);
            }
            u32 val_8 = (param_u1 ^ 0x10487120u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0220bc10, &action_helper_0220bc10);

ksys::act::ai::ActionBase* action_helper_0220bd88(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10488b44u);
    u32 val_2 = (0x10490000u + 0xffff8b44u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10050000u + 0x3a40u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488b40u, val_3);
    }
    if (!((param_u1 == 0x10488b40u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10053870u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0220bd88, &action_helper_0220bd88);

ksys::act::ai::ActionBase* action_helper_0220bf94(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b2a140u, val_1);
}
BOTW_EXPORT(0x0220bf94, &action_helper_0220bf94);

ksys::act::ai::ActionBase* action_helper_0220c39c(void* param_p0, u32 arg_u1, u32 arg_u2) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b2a98cu, val_1, arg_u1, arg_u2);
}
BOTW_EXPORT(0x0220c39c, &action_helper_0220c39c);

ksys::act::ai::ActionBase* action_helper_0220c7b0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ac904u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffc904u);
    detail::writeGuest<f32>(0x104ac8f8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ac900u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ac8f4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ac8fcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac924u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffc924u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ac901u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ac914u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffc914u);
    detail::writeGuest<f32>(0x104ac940u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ac950u, 1.0f);
    detail::writeGuest<f32>(0x104ac978u, 0.0f);
    detail::writeGuest<f32>(0x104ac974u, 1.0f);
    detail::writeGuest<f32>(0x104ac960u, 0.5f);
    detail::writeGuest<u32>(0x104ac8f0u, 0x0u);
    detail::writeGuest<f32>(0x104ac97cu, 0.0f);
    detail::writeGuest<f32>(0x104ac980u, 0.5f);
    detail::writeGuest<f32>(0x104ac9a4u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffc9a4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac954u, 1.0f);
    detail::writeGuest<f32>(0x104ac94cu, 1.0f);
    detail::writeGuest<f32>(0x104ac9b4u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffc9b4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ac988u, 1.0f);
    detail::writeGuest<f32>(0x104ac98cu, 0.0f);
    detail::writeGuest<f32>(0x104ac958u, 1.0f);
    detail::writeGuest<f32>(0x104ac95cu, 1.0f);
    detail::writeGuest<f32>(0x104ac944u, 1.0f);
    detail::writeGuest<f32>(0x104ac948u, 1.0f);
    detail::writeGuest<f32>(0x104ac93cu, 0.5f);
    detail::writeGuest<f32>(0x104ac990u, 1.0f);
    detail::writeGuest<f32>(0x104ac938u, 0.5f);
    detail::writeGuest<f32>(0x104ac970u, 1.0f);
    detail::writeGuest<f32>(0x104ac964u, 1.0f);
    detail::writeGuest<f32>(0x104ac96cu, 0.0f);
    detail::writeGuest<f32>(0x104ac984u, 0.0f);
    detail::writeGuest<f32>(0x104ac968u, 0.0f);
    detail::writeGuest<f32>(0x104ac994u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffc994u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ac9c4u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffc9c4u);
    detail::writeGuest<f32>(0x104ac934u, 0.5f);
    detail::writeGuest<f32>(0x104aca10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aca1cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aca24u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffca24u);
    detail::writeGuest<f32>(0x104aca00u, 0.5f);
    detail::writeGuest<f32>(0x104aca3cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ac9f4u, 1.0f);
    detail::writeGuest<f32>(0x104ac9f8u, 0.0f);
    detail::writeGuest<f32>(0x104ac9fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aca38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aca34u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aca18u, 1.0f);
    detail::writeGuest<f32>(0x104aca14u, 0.0f);
    detail::writeGuest<f32>(0x104aca20u, 0.5f);
    detail::writeGuest<f32>(0x104ac9e0u, 0.5f);
    detail::writeGuest<f32>(0x104ac9d4u, 1.0f);
    detail::writeGuest<f32>(0x104ac9d8u, 1.0f);
    detail::writeGuest<f32>(0x104ac9dcu, 0.0f);
    detail::writeGuest<f32>(0x104aca0cu, 1.0f);
    detail::writeGuest<f32>(0x104aca08u, 1.0f);
    detail::writeGuest<f32>(0x104aca04u, 0.0f);
    detail::writeGuest<f32>(0x104ac9f0u, 1.0f);
    detail::writeGuest<f32>(0x104ac9e4u, 1.0f);
    detail::writeGuest<f32>(0x104ac9ecu, 1.0f);
    detail::writeGuest<f32>(0x104ac9e8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0220c7b0, &action_helper_0220c7b0);

ksys::act::ai::ActionBase* action_helper_02212418(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104acd00u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffcd00u);
    detail::writeGuest<f32>(0x104accf4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104accfcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104accf0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104accf8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104acd20u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffcd20u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104accfdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104acd10u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffcd10u);
    detail::writeGuest<f32>(0x104acd3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104acd4cu, 1.0f);
    detail::writeGuest<f32>(0x104acd74u, 0.0f);
    detail::writeGuest<f32>(0x104acd70u, 1.0f);
    detail::writeGuest<f32>(0x104acd5cu, 0.5f);
    detail::writeGuest<u32>(0x104accecu, 0x0u);
    detail::writeGuest<f32>(0x104acd78u, 0.0f);
    detail::writeGuest<f32>(0x104acd7cu, 0.5f);
    detail::writeGuest<f32>(0x104acda0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffcda0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104acd50u, 1.0f);
    detail::writeGuest<f32>(0x104acd48u, 1.0f);
    detail::writeGuest<f32>(0x104acdb0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffcdb0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104acd84u, 1.0f);
    detail::writeGuest<f32>(0x104acd88u, 0.0f);
    detail::writeGuest<f32>(0x104acd54u, 1.0f);
    detail::writeGuest<f32>(0x104acd58u, 1.0f);
    detail::writeGuest<f32>(0x104acd40u, 1.0f);
    detail::writeGuest<f32>(0x104acd44u, 1.0f);
    detail::writeGuest<f32>(0x104acd38u, 0.5f);
    detail::writeGuest<f32>(0x104acd8cu, 1.0f);
    detail::writeGuest<f32>(0x104acd34u, 0.5f);
    detail::writeGuest<f32>(0x104acd6cu, 1.0f);
    detail::writeGuest<f32>(0x104acd60u, 1.0f);
    detail::writeGuest<f32>(0x104acd68u, 0.0f);
    detail::writeGuest<f32>(0x104acd80u, 0.0f);
    detail::writeGuest<f32>(0x104acd64u, 0.0f);
    detail::writeGuest<f32>(0x104acd90u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffcd90u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104acdc0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffcdc0u);
    detail::writeGuest<f32>(0x104acd30u, 0.5f);
    detail::writeGuest<f32>(0x104ace0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ace18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ace20u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffce20u);
    detail::writeGuest<f32>(0x104acdfcu, 0.5f);
    detail::writeGuest<f32>(0x104ace38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104acdf0u, 1.0f);
    detail::writeGuest<f32>(0x104acdf4u, 0.0f);
    detail::writeGuest<f32>(0x104acdf8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ace34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ace30u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ace14u, 1.0f);
    detail::writeGuest<f32>(0x104ace10u, 0.0f);
    detail::writeGuest<f32>(0x104ace1cu, 0.5f);
    detail::writeGuest<f32>(0x104acddcu, 0.5f);
    detail::writeGuest<f32>(0x104acdd0u, 1.0f);
    detail::writeGuest<f32>(0x104acdd4u, 1.0f);
    detail::writeGuest<f32>(0x104acdd8u, 0.0f);
    detail::writeGuest<f32>(0x104ace08u, 1.0f);
    detail::writeGuest<f32>(0x104ace04u, 1.0f);
    detail::writeGuest<f32>(0x104ace00u, 0.0f);
    detail::writeGuest<f32>(0x104acdecu, 1.0f);
    detail::writeGuest<f32>(0x104acde0u, 1.0f);
    detail::writeGuest<f32>(0x104acde8u, 1.0f);
    detail::writeGuest<f32>(0x104acde4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02212418, &action_helper_02212418);

ksys::act::ai::ActionBase* action_helper_02214078(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aceb4u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffceb4u);
    detail::writeGuest<f32>(0x104acea8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aceb0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104acea4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aceacu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aced4u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffced4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aceb1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104acec4u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffcec4u);
    detail::writeGuest<f32>(0x104acef0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104acf00u, 1.0f);
    detail::writeGuest<f32>(0x104acf28u, 0.0f);
    detail::writeGuest<f32>(0x104acf24u, 1.0f);
    detail::writeGuest<f32>(0x104acf10u, 0.5f);
    detail::writeGuest<u32>(0x104acea0u, 0x0u);
    detail::writeGuest<f32>(0x104acf2cu, 0.0f);
    detail::writeGuest<f32>(0x104acf30u, 0.5f);
    detail::writeGuest<f32>(0x104acf54u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffcf54u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104acf04u, 1.0f);
    detail::writeGuest<f32>(0x104acefcu, 1.0f);
    detail::writeGuest<f32>(0x104acf64u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffcf64u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104acf38u, 1.0f);
    detail::writeGuest<f32>(0x104acf3cu, 0.0f);
    detail::writeGuest<f32>(0x104acf08u, 1.0f);
    detail::writeGuest<f32>(0x104acf0cu, 1.0f);
    detail::writeGuest<f32>(0x104acef4u, 1.0f);
    detail::writeGuest<f32>(0x104acef8u, 1.0f);
    detail::writeGuest<f32>(0x104aceecu, 0.5f);
    detail::writeGuest<f32>(0x104acf40u, 1.0f);
    detail::writeGuest<f32>(0x104acee8u, 0.5f);
    detail::writeGuest<f32>(0x104acf20u, 1.0f);
    detail::writeGuest<f32>(0x104acf14u, 1.0f);
    detail::writeGuest<f32>(0x104acf1cu, 0.0f);
    detail::writeGuest<f32>(0x104acf34u, 0.0f);
    detail::writeGuest<f32>(0x104acf18u, 0.0f);
    detail::writeGuest<f32>(0x104acf44u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffcf44u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104acf74u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffcf74u);
    detail::writeGuest<f32>(0x104acee4u, 0.5f);
    detail::writeGuest<f32>(0x104acfc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104acfccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104acfd4u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffcfd4u);
    detail::writeGuest<f32>(0x104acfb0u, 0.5f);
    detail::writeGuest<f32>(0x104acfecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104acfa4u, 1.0f);
    detail::writeGuest<f32>(0x104acfa8u, 0.0f);
    detail::writeGuest<f32>(0x104acfacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104acfe8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104acfe4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104acfc8u, 1.0f);
    detail::writeGuest<f32>(0x104acfc4u, 0.0f);
    detail::writeGuest<f32>(0x104acfd0u, 0.5f);
    detail::writeGuest<f32>(0x104acf90u, 0.5f);
    detail::writeGuest<f32>(0x104acf84u, 1.0f);
    detail::writeGuest<f32>(0x104acf88u, 1.0f);
    detail::writeGuest<f32>(0x104acf8cu, 0.0f);
    detail::writeGuest<f32>(0x104acfbcu, 1.0f);
    detail::writeGuest<f32>(0x104acfb8u, 1.0f);
    detail::writeGuest<f32>(0x104acfb4u, 0.0f);
    detail::writeGuest<f32>(0x104acfa0u, 1.0f);
    detail::writeGuest<f32>(0x104acf94u, 1.0f);
    detail::writeGuest<f32>(0x104acf9cu, 1.0f);
    detail::writeGuest<f32>(0x104acf98u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02214078, &action_helper_02214078);

ksys::act::ai::ActionBase* action_helper_02218a24(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ad210u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffd210u);
    detail::writeGuest<f32>(0x104ad204u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ad20cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ad200u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ad208u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad230u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffd230u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ad20du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ad220u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffd220u);
    detail::writeGuest<f32>(0x104ad24cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad25cu, 1.0f);
    detail::writeGuest<f32>(0x104ad284u, 0.0f);
    detail::writeGuest<f32>(0x104ad280u, 1.0f);
    detail::writeGuest<f32>(0x104ad26cu, 0.5f);
    detail::writeGuest<u32>(0x104ad1fcu, 0x0u);
    detail::writeGuest<f32>(0x104ad288u, 0.0f);
    detail::writeGuest<f32>(0x104ad28cu, 0.5f);
    detail::writeGuest<f32>(0x104ad2b0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffd2b0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad260u, 1.0f);
    detail::writeGuest<f32>(0x104ad258u, 1.0f);
    detail::writeGuest<f32>(0x104ad2c0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffd2c0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad294u, 1.0f);
    detail::writeGuest<f32>(0x104ad298u, 0.0f);
    detail::writeGuest<f32>(0x104ad264u, 1.0f);
    detail::writeGuest<f32>(0x104ad268u, 1.0f);
    detail::writeGuest<f32>(0x104ad250u, 1.0f);
    detail::writeGuest<f32>(0x104ad254u, 1.0f);
    detail::writeGuest<f32>(0x104ad248u, 0.5f);
    detail::writeGuest<f32>(0x104ad29cu, 1.0f);
    detail::writeGuest<f32>(0x104ad244u, 0.5f);
    detail::writeGuest<f32>(0x104ad27cu, 1.0f);
    detail::writeGuest<f32>(0x104ad270u, 1.0f);
    detail::writeGuest<f32>(0x104ad278u, 0.0f);
    detail::writeGuest<f32>(0x104ad290u, 0.0f);
    detail::writeGuest<f32>(0x104ad274u, 0.0f);
    detail::writeGuest<f32>(0x104ad2a0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffd2a0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ad2d0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffd2d0u);
    detail::writeGuest<f32>(0x104ad240u, 0.5f);
    detail::writeGuest<f32>(0x104ad31cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad328u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad330u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffd330u);
    detail::writeGuest<f32>(0x104ad30cu, 0.5f);
    detail::writeGuest<f32>(0x104ad348u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ad300u, 1.0f);
    detail::writeGuest<f32>(0x104ad304u, 0.0f);
    detail::writeGuest<f32>(0x104ad308u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ad344u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ad340u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ad324u, 1.0f);
    detail::writeGuest<f32>(0x104ad320u, 0.0f);
    detail::writeGuest<f32>(0x104ad32cu, 0.5f);
    detail::writeGuest<f32>(0x104ad2ecu, 0.5f);
    detail::writeGuest<f32>(0x104ad2e0u, 1.0f);
    detail::writeGuest<f32>(0x104ad2e4u, 1.0f);
    detail::writeGuest<f32>(0x104ad2e8u, 0.0f);
    detail::writeGuest<f32>(0x104ad318u, 1.0f);
    detail::writeGuest<f32>(0x104ad314u, 1.0f);
    detail::writeGuest<f32>(0x104ad310u, 0.0f);
    detail::writeGuest<f32>(0x104ad2fcu, 1.0f);
    detail::writeGuest<f32>(0x104ad2f0u, 1.0f);
    detail::writeGuest<f32>(0x104ad2f8u, 1.0f);
    detail::writeGuest<f32>(0x104ad2f4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02218a24, &action_helper_02218a24);

ksys::act::ai::ActionBase* action_helper_0221a6b0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ad40cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffd40cu);
    detail::writeGuest<f32>(0x104ad400u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ad408u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ad3fcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ad404u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad42cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffd42cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ad409u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ad41cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffd41cu);
    detail::writeGuest<f32>(0x104ad448u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad458u, 1.0f);
    detail::writeGuest<f32>(0x104ad480u, 0.0f);
    detail::writeGuest<f32>(0x104ad47cu, 1.0f);
    detail::writeGuest<f32>(0x104ad468u, 0.5f);
    detail::writeGuest<u32>(0x104ad3f8u, 0x0u);
    detail::writeGuest<f32>(0x104ad484u, 0.0f);
    detail::writeGuest<f32>(0x104ad488u, 0.5f);
    detail::writeGuest<f32>(0x104ad4acu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffd4acu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad45cu, 1.0f);
    detail::writeGuest<f32>(0x104ad454u, 1.0f);
    detail::writeGuest<f32>(0x104ad4bcu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffd4bcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad490u, 1.0f);
    detail::writeGuest<f32>(0x104ad494u, 0.0f);
    detail::writeGuest<f32>(0x104ad460u, 1.0f);
    detail::writeGuest<f32>(0x104ad464u, 1.0f);
    detail::writeGuest<f32>(0x104ad44cu, 1.0f);
    detail::writeGuest<f32>(0x104ad450u, 1.0f);
    detail::writeGuest<f32>(0x104ad444u, 0.5f);
    detail::writeGuest<f32>(0x104ad498u, 1.0f);
    detail::writeGuest<f32>(0x104ad440u, 0.5f);
    detail::writeGuest<f32>(0x104ad478u, 1.0f);
    detail::writeGuest<f32>(0x104ad46cu, 1.0f);
    detail::writeGuest<f32>(0x104ad474u, 0.0f);
    detail::writeGuest<f32>(0x104ad48cu, 0.0f);
    detail::writeGuest<f32>(0x104ad470u, 0.0f);
    detail::writeGuest<f32>(0x104ad49cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffd49cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ad4ccu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffd4ccu);
    detail::writeGuest<f32>(0x104ad43cu, 0.5f);
    detail::writeGuest<f32>(0x104ad518u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad524u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad52cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffd52cu);
    detail::writeGuest<f32>(0x104ad508u, 0.5f);
    detail::writeGuest<f32>(0x104ad544u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ad4fcu, 1.0f);
    detail::writeGuest<f32>(0x104ad500u, 0.0f);
    detail::writeGuest<f32>(0x104ad504u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ad540u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ad53cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ad520u, 1.0f);
    detail::writeGuest<f32>(0x104ad51cu, 0.0f);
    detail::writeGuest<f32>(0x104ad528u, 0.5f);
    detail::writeGuest<f32>(0x104ad4e8u, 0.5f);
    detail::writeGuest<f32>(0x104ad4dcu, 1.0f);
    detail::writeGuest<f32>(0x104ad4e0u, 1.0f);
    detail::writeGuest<f32>(0x104ad4e4u, 0.0f);
    detail::writeGuest<f32>(0x104ad514u, 1.0f);
    detail::writeGuest<f32>(0x104ad510u, 1.0f);
    detail::writeGuest<f32>(0x104ad50cu, 0.0f);
    detail::writeGuest<f32>(0x104ad4f8u, 1.0f);
    detail::writeGuest<f32>(0x104ad4ecu, 1.0f);
    detail::writeGuest<f32>(0x104ad4f4u, 1.0f);
    detail::writeGuest<f32>(0x104ad4f0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0221a6b0, &action_helper_0221a6b0);

ksys::act::ai::ActionBase* action_helper_0221b4dc(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b50u);
    u32 val_2 = (0x10480000u + 0x7b50u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10060000u + 0xffff8378u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488778u, val_3);
    }
    if (!((param_u1 == 0x10488778u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10058308u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0221b4dc, &action_helper_0221b4dc);

ksys::act::ai::ActionBase* action_helper_0221b554(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b54u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10060000u + 0xffff83a8u);
        detail::writeGuest<u32>(0x10487b54u, 0x1u);
        detail::writeGuest<u32>(0x10488774u, val_2);
    }
    if (!((param_u1 == 0x10488774u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487b50u);
        u32 val_4 = (0x10480000u + 0x7b50u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10060000u + 0xffff8378u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488778u, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x10488778u))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10060000u + 0xffff8308u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0221b554, &action_helper_0221b554);

ksys::act::ai::ActionBase* action_helper_0221b988(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ad59cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffd59cu);
    detail::writeGuest<f32>(0x104ad590u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ad598u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ad58cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ad594u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad5bcu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffd5bcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ad599u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ad5acu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffd5acu);
    detail::writeGuest<f32>(0x104ad5d8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad5e8u, 1.0f);
    detail::writeGuest<f32>(0x104ad610u, 0.0f);
    detail::writeGuest<f32>(0x104ad60cu, 1.0f);
    detail::writeGuest<f32>(0x104ad5f8u, 0.5f);
    detail::writeGuest<u32>(0x104ad588u, 0x0u);
    detail::writeGuest<f32>(0x104ad614u, 0.0f);
    detail::writeGuest<f32>(0x104ad618u, 0.5f);
    detail::writeGuest<f32>(0x104ad63cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffd63cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad5ecu, 1.0f);
    detail::writeGuest<f32>(0x104ad5e4u, 1.0f);
    detail::writeGuest<f32>(0x104ad64cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffd64cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad620u, 1.0f);
    detail::writeGuest<f32>(0x104ad624u, 0.0f);
    detail::writeGuest<f32>(0x104ad5f0u, 1.0f);
    detail::writeGuest<f32>(0x104ad5f4u, 1.0f);
    detail::writeGuest<f32>(0x104ad5dcu, 1.0f);
    detail::writeGuest<f32>(0x104ad5e0u, 1.0f);
    detail::writeGuest<f32>(0x104ad5d4u, 0.5f);
    detail::writeGuest<f32>(0x104ad628u, 1.0f);
    detail::writeGuest<f32>(0x104ad5d0u, 0.5f);
    detail::writeGuest<f32>(0x104ad608u, 1.0f);
    detail::writeGuest<f32>(0x104ad5fcu, 1.0f);
    detail::writeGuest<f32>(0x104ad604u, 0.0f);
    detail::writeGuest<f32>(0x104ad61cu, 0.0f);
    detail::writeGuest<f32>(0x104ad600u, 0.0f);
    detail::writeGuest<f32>(0x104ad62cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffd62cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ad65cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffd65cu);
    detail::writeGuest<f32>(0x104ad5ccu, 0.5f);
    detail::writeGuest<f32>(0x104ad6a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad6b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad6bcu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffd6bcu);
    detail::writeGuest<f32>(0x104ad698u, 0.5f);
    detail::writeGuest<f32>(0x104ad6d4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ad68cu, 1.0f);
    detail::writeGuest<f32>(0x104ad690u, 0.0f);
    detail::writeGuest<f32>(0x104ad694u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ad6d0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ad6ccu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ad6b0u, 1.0f);
    detail::writeGuest<f32>(0x104ad6acu, 0.0f);
    detail::writeGuest<f32>(0x104ad6b8u, 0.5f);
    detail::writeGuest<f32>(0x104ad678u, 0.5f);
    detail::writeGuest<f32>(0x104ad66cu, 1.0f);
    detail::writeGuest<f32>(0x104ad670u, 1.0f);
    detail::writeGuest<f32>(0x104ad674u, 0.0f);
    detail::writeGuest<f32>(0x104ad6a4u, 1.0f);
    detail::writeGuest<f32>(0x104ad6a0u, 1.0f);
    detail::writeGuest<f32>(0x104ad69cu, 0.0f);
    detail::writeGuest<f32>(0x104ad688u, 1.0f);
    detail::writeGuest<f32>(0x104ad67cu, 1.0f);
    detail::writeGuest<f32>(0x104ad684u, 1.0f);
    detail::writeGuest<f32>(0x104ad680u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0221b988, &action_helper_0221b988);

ksys::act::ai::ActionBase* action_helper_0221cf80(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ad770u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffd770u);
    detail::writeGuest<f32>(0x104ad764u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ad76cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ad760u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ad768u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad790u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffd790u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ad76du, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104ad7acu, 0.5f);
    detail::writeGuest<f32>(0x104ad780u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffd780u);
    detail::writeGuest<f32>(0x104ad7bcu, 1.0f);
    detail::writeGuest<f32>(0x104ad7e4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104ad7ccu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ad7e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104ad74cu, 0x0u);
    detail::writeGuest<f32>(0x104ad7c0u, 1.0f);
    detail::writeGuest<f32>(0x104ad800u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffd800u);
    detail::writeGuest<f32>(0x104ad7f4u, 1.0f);
    detail::writeGuest<f32>(0x104ad7f8u, 0.0f);
    detail::writeGuest<f32>(0x104ad7fcu, 1.0f);
    detail::writeGuest<f32>(0x104ad7e8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ad810u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffd810u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ad7c4u, 1.0f);
    detail::writeGuest<f32>(0x104ad7c8u, 1.0f);
    detail::writeGuest<f32>(0x104ad820u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffd820u);
    detail::writeGuest<f32>(0x104ad7b8u, 1.0f);
    detail::writeGuest<f32>(0x104ad7ecu, 0.5f);
    detail::writeGuest<f32>(0x104ad7b0u, 1.0f);
    detail::writeGuest<f32>(0x104ad7b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad7f0u, 0.0f);
    detail::writeGuest<f32>(0x104ad7a8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad7dcu, 1.0f);
    detail::writeGuest<f32>(0x104ad830u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffd830u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad7a4u, 0.5f);
    detail::writeGuest<f32>(0x104ad7d0u, 1.0f);
    detail::writeGuest<f32>(0x104ad7d8u, 0.0f);
    detail::writeGuest<f32>(0x104ad7d4u, 0.0f);
    detail::writeGuest<f32>(0x104ad84cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104ad87cu, 1.0f);
    detail::writeGuest<f32>(0x104ad7a0u, 0.5f);
    detail::writeGuest<f32>(0x104ad86cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad890u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffd890u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ad85cu, 1.0f);
    detail::writeGuest<f32>(0x104ad888u, 1.0f);
    detail::writeGuest<u32>(0x104ad758u, 0x0u);
    detail::writeGuest<f32>(0x104ad8a8u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104ad754u, 0x0u);
    detail::writeGuest<f32>(0x104ad8a4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104ad750u, 0x0u);
    detail::writeGuest<f32>(0x104ad878u, 1.0f);
    detail::writeGuest<f32>(0x104ad884u, 1.0f);
    detail::writeGuest<f32>(0x104ad88cu, 0.5f);
    detail::writeGuest<f32>(0x104ad858u, 1.0f);
    detail::writeGuest<f32>(0x104ad854u, 0.0f);
    detail::writeGuest<f32>(0x104ad860u, 1.0f);
    detail::writeGuest<f32>(0x104ad864u, 0.0f);
    detail::writeGuest<f32>(0x104ad868u, 1.0f);
    detail::writeGuest<f32>(0x104ad874u, 1.0f);
    detail::writeGuest<f32>(0x104ad870u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ad840u, 1.0f);
    detail::writeGuest<f32>(0x104ad844u, 1.0f);
    detail::writeGuest<f32>(0x104ad848u, 0.0f);
    detail::writeGuest<f32>(0x104ad8a0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad880u, 0.0f);
    detail::writeGuest<u32>(0x104ad75cu, 0x0u);
    detail::writeGuest<f32>(0x104ad850u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x0221cf80, &action_helper_0221cf80);

ksys::act::ai::ActionBase* action_helper_0221e1c0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ad900u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffd900u);
    detail::writeGuest<f32>(0x104ad8f4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ad8fcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ad8f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ad8f8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad920u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffd920u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ad8fdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ad910u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffd910u);
    detail::writeGuest<f32>(0x104ad93cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ad94cu, 1.0f);
    detail::writeGuest<f32>(0x104ad974u, 0.0f);
    detail::writeGuest<f32>(0x104ad970u, 1.0f);
    detail::writeGuest<f32>(0x104ad95cu, 0.5f);
    detail::writeGuest<u32>(0x104ad8ecu, 0x0u);
    detail::writeGuest<f32>(0x104ad978u, 0.0f);
    detail::writeGuest<f32>(0x104ad97cu, 0.5f);
    detail::writeGuest<f32>(0x104ad9a0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffd9a0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad950u, 1.0f);
    detail::writeGuest<f32>(0x104ad948u, 1.0f);
    detail::writeGuest<f32>(0x104ad9b0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffd9b0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ad984u, 1.0f);
    detail::writeGuest<f32>(0x104ad988u, 0.0f);
    detail::writeGuest<f32>(0x104ad954u, 1.0f);
    detail::writeGuest<f32>(0x104ad958u, 1.0f);
    detail::writeGuest<f32>(0x104ad940u, 1.0f);
    detail::writeGuest<f32>(0x104ad944u, 1.0f);
    detail::writeGuest<f32>(0x104ad938u, 0.5f);
    detail::writeGuest<f32>(0x104ad98cu, 1.0f);
    detail::writeGuest<f32>(0x104ad934u, 0.5f);
    detail::writeGuest<f32>(0x104ad96cu, 1.0f);
    detail::writeGuest<f32>(0x104ad960u, 1.0f);
    detail::writeGuest<f32>(0x104ad968u, 0.0f);
    detail::writeGuest<f32>(0x104ad980u, 0.0f);
    detail::writeGuest<f32>(0x104ad964u, 0.0f);
    detail::writeGuest<f32>(0x104ad990u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffd990u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ad9c0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffd9c0u);
    detail::writeGuest<f32>(0x104ad930u, 0.5f);
    detail::writeGuest<f32>(0x104ada0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ada18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ada20u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffda20u);
    detail::writeGuest<f32>(0x104ad9fcu, 0.5f);
    detail::writeGuest<f32>(0x104ada38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ad9f0u, 1.0f);
    detail::writeGuest<f32>(0x104ad9f4u, 0.0f);
    detail::writeGuest<f32>(0x104ad9f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ada34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ada30u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ada14u, 1.0f);
    detail::writeGuest<f32>(0x104ada10u, 0.0f);
    detail::writeGuest<f32>(0x104ada1cu, 0.5f);
    detail::writeGuest<f32>(0x104ad9dcu, 0.5f);
    detail::writeGuest<f32>(0x104ad9d0u, 1.0f);
    detail::writeGuest<f32>(0x104ad9d4u, 1.0f);
    detail::writeGuest<f32>(0x104ad9d8u, 0.0f);
    detail::writeGuest<f32>(0x104ada08u, 1.0f);
    detail::writeGuest<f32>(0x104ada04u, 1.0f);
    detail::writeGuest<f32>(0x104ada00u, 0.0f);
    detail::writeGuest<f32>(0x104ad9ecu, 1.0f);
    detail::writeGuest<f32>(0x104ad9e0u, 1.0f);
    detail::writeGuest<f32>(0x104ad9e8u, 1.0f);
    detail::writeGuest<f32>(0x104ad9e4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0221e1c0, &action_helper_0221e1c0);

ksys::act::ai::ActionBase* action_helper_0221e9c0(void* param_p0, u32 param_u1, u32 param_u2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    if (static_cast<s32>(val_2) == 0) {
        u32 val_3 = (val_1 + 0x1f8u);
        u32 res_4 = botw::abi::call<u32>(0x03c6fe5cu, val_3, param_u1);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
    } else {
        u32 val_5 = detail::readField<u32>(param_p0, 0x3c);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
        u8 gflag_7 = detail::readGlobal<u8>(0x10263a00u);
        u32 val_8 = (0x10260000u + 0x3a00u);
        if (static_cast<u32>(flag_6) == static_cast<u32>(gflag_7)) {
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_9);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
            f32 fval_11 = static_cast<f32>(static_cast<f64>(fval_10) * static_cast<f64>(fval_10));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
            f32 fval_13 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_9), static_cast<f64>(fval_9), static_cast<f64>(fval_11)));
            f32 fval_14 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_12), static_cast<f64>(fval_12), static_cast<f64>(fval_13)));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
            u32 mval_15 = static_cast<u32>(gflag_7);
            if (!(!((static_cast<f64>(fval_14) > static_cast<f64>(0.0f))))) {
                f64 dval_16 = (1.0 / std::sqrt(static_cast<f64>(fval_14)));
                f32 fval_17 = static_cast<f32>(dval_16 * dval_16);
                f32 fval_18 = static_cast<f32>(dval_16 * static_cast<f64>(0.5f));
                f32 fval_19 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_14),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_20 =
                    static_cast<f32>(static_cast<f64>(fval_19) * static_cast<f64>(fval_18));
                f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 ps0_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_24 =
                    static_cast<f32>(static_cast<f64>(fval_21) * static_cast<f64>(fval_20));
                u8 flag_25 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
                f32 ps0_26 = static_cast<f32>(static_cast<f64>(ps0_22) * static_cast<f64>(fval_20));
                f32 ps1_27 = static_cast<f32>(static_cast<f64>(ps1_23) * static_cast<f64>(fval_20));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_24);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_26);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_27);
                mval_15 = static_cast<u32>(flag_25);
            }
            u32 val_28 = detail::readField<u32>(param_p0, 0x34);
            u8 flag_29 = detail::readField<u8>(detail::globalPtr(val_28), 0x0);
            if (static_cast<u32>(flag_29) == mval_15) {
                f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_30);
                f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_31);
                f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_32);
                u32 res_33 = botw::abi::call<u32>(
                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u,
                    detail::addOffset(stack_buf.ptr(), 0x14));
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_33);
            } else {
                u32 res_34 =
                    botw::abi::call<u32>(0x03985f28u, val_2, detail::addOffset(param_p0, 0x34));
                u32 val_35 = static_cast<u32>(static_cast<s32>(res_34) >> 16);
                if (static_cast<s32>(val_35) == -1) {
                    f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_36);
                    f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_37);
                    f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_38);
                    u32 res_39 = botw::abi::call<u32>(
                        0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u,
                        detail::addOffset(stack_buf.ptr(), 0x14));
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_39);
                } else {
                    u32 val_40 = static_cast<u32>(static_cast<s32>(static_cast<s16>(res_34)));
                    if (static_cast<s32>(val_40) == -1) {
                        f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_41);
                        f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_42);
                        f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_43);
                        u32 res_44 = botw::abi::call<u32>(
                            0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                            0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_44);
                    } else {
                        u32 val_45 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                        u32 val_46 = static_cast<u32>(static_cast<s32>(res_34) >> 16);
                        u32 mval_47 = 0x0u;
                        if (!(!((val_46 < val_45)))) {
                            u32 val_48 = detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                            u32 val_49 = (val_46 << 2u);
                            u32 val_50 = detail::readGuest<u32>((val_49 + val_48));
                            mval_47 = val_50;
                        }
                        u32 val_51 = detail::readField<u32>(detail::globalPtr(mval_47), 0x0);
                        u32 val_52 = detail::readField<u32>(detail::globalPtr(val_51), 0x74);
                        u32 val_53 = detail::readField<u32>(detail::globalPtr(val_52), 0x74);
                        u32 val_54 = static_cast<u32>(static_cast<s32>(static_cast<s16>(res_34)));
                        botw::abi::call<void>(val_53, val_51,
                                              detail::addOffset(stack_buf.ptr(), 0x20), val_54);
                        f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                        f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                        f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_56);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_58);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_57);
                        u32 res_59 = botw::abi::call<u32>(
                            0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                            0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_59);
                    }
                }
            }
        } else {
            u32 res_60 =
                botw::abi::call<u32>(0x03985f28u, val_2, detail::addOffset(param_p0, 0x3c));
            u32 val_61 = static_cast<u32>(static_cast<s32>(res_60) >> 16);
            if (static_cast<s32>(val_61) == -1) {
                f32 fval_62 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_62);
                f32 fval_63 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
                f32 fval_64 =
                    static_cast<f32>(static_cast<f64>(fval_63) * static_cast<f64>(fval_63));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_63);
                f32 fval_65 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
                f32 fval_66 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                              static_cast<f64>(fval_64)));
                f32 fval_67 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                              static_cast<f64>(fval_66)));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_65);
                if (!((static_cast<f64>(fval_67) > static_cast<f64>(0.0f)))) {
                    u32 val_68 = detail::readField<u32>(param_p0, 0x34);
                    u8 flag_69 = detail::readField<u8>(detail::globalPtr(val_68), 0x0);
                    if (static_cast<u32>(flag_69) == static_cast<u32>(gflag_7)) {
                        f32 fval_70 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_70);
                        f32 fval_71 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_71);
                        f32 fval_72 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_72);
                        u32 res_73 = botw::abi::call<u32>(
                            0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                            0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_73);
                    } else {
                        u32 res_74 = botw::abi::call<u32>(0x03985f28u, val_2,
                                                          detail::addOffset(param_p0, 0x34));
                        u32 val_75 = static_cast<u32>(static_cast<s32>(res_74) >> 16);
                        if (static_cast<s32>(val_75) == -1) {
                            f32 fval_76 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_76);
                            f32 fval_77 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_77);
                            f32 fval_78 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_78);
                            u32 res_79 = botw::abi::call<u32>(
                                0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                            return detail::globalPtr<ksys::act::ai::ActionBase>(res_79);
                        } else {
                            u32 val_80 =
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_74)));
                            if (static_cast<s32>(val_80) == -1) {
                                f32 fval_81 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_81);
                                f32 fval_82 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_82);
                                f32 fval_83 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_83);
                                u32 res_84 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_84);
                            } else {
                                u32 val_85 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                                u32 val_86 = static_cast<u32>(static_cast<s32>(res_74) >> 16);
                                u32 mval_87 = 0x0u;
                                if (!(!((val_86 < val_85)))) {
                                    u32 val_88 =
                                        detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                                    u32 val_89 = (val_86 << 2u);
                                    u32 val_90 = detail::readGuest<u32>((val_89 + val_88));
                                    mval_87 = val_90;
                                }
                                u32 val_91 =
                                    detail::readField<u32>(detail::globalPtr(mval_87), 0x0);
                                u32 val_92 =
                                    detail::readField<u32>(detail::globalPtr(val_91), 0x74);
                                u32 val_93 =
                                    detail::readField<u32>(detail::globalPtr(val_92), 0x74);
                                u32 val_94 =
                                    static_cast<u32>(static_cast<s32>(static_cast<s16>(res_74)));
                                botw::abi::call<void>(val_93, val_91,
                                                      detail::addOffset(stack_buf.ptr(), 0x20),
                                                      val_94);
                                f32 fval_96 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                                f32 fval_97 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                                f32 fval_98 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_96);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_98);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_97);
                                u32 res_99 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_99);
                            }
                        }
                    }
                } else {
                    f64 dval_100 = (1.0 / std::sqrt(static_cast<f64>(fval_67)));
                    f32 fval_101 = static_cast<f32>(dval_100 * dval_100);
                    f32 fval_102 = static_cast<f32>(dval_100 * static_cast<f64>(0.5f));
                    f32 fval_103 = static_cast<f32>(-std::fma(static_cast<f64>(fval_101),
                                                              static_cast<f64>(fval_67),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_104 =
                        static_cast<f32>(static_cast<f64>(fval_103) * static_cast<f64>(fval_102));
                    f32 fval_105 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    u8 flag_106 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
                    f32 fval_107 =
                        static_cast<f32>(static_cast<f64>(fval_105) * static_cast<f64>(fval_104));
                    f32 ps0_108 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_109 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    u32 val_110 = detail::readField<u32>(param_p0, 0x34);
                    f32 ps0_111 =
                        static_cast<f32>(static_cast<f64>(ps0_108) * static_cast<f64>(fval_104));
                    f32 ps1_112 =
                        static_cast<f32>(static_cast<f64>(ps1_109) * static_cast<f64>(fval_104));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_107);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_111);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_112);
                    u8 flag_113 = detail::readField<u8>(detail::globalPtr(val_110), 0x0);
                    if (static_cast<u32>(flag_113) == static_cast<u32>(flag_106)) {
                        f32 fval_114 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_114);
                        f32 fval_115 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_115);
                        f32 fval_116 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_116);
                        u32 res_117 = botw::abi::call<u32>(
                            0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                            0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_117);
                    } else {
                        u32 res_118 = botw::abi::call<u32>(0x03985f28u, val_2,
                                                           detail::addOffset(param_p0, 0x34));
                        u32 val_119 = static_cast<u32>(static_cast<s32>(res_118) >> 16);
                        if (static_cast<s32>(val_119) == -1) {
                            f32 fval_120 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_120);
                            f32 fval_121 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_121);
                            f32 fval_122 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_122);
                            u32 res_123 = botw::abi::call<u32>(
                                0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                            return detail::globalPtr<ksys::act::ai::ActionBase>(res_123);
                        } else {
                            u32 val_124 =
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_118)));
                            if (static_cast<s32>(val_124) == -1) {
                                f32 fval_125 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_125);
                                f32 fval_126 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_126);
                                f32 fval_127 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_127);
                                u32 res_128 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_128);
                            } else {
                                u32 val_129 =
                                    detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                                u32 val_130 = static_cast<u32>(static_cast<s32>(res_118) >> 16);
                                u32 mval_131 = 0x0u;
                                if (!(!((val_130 < val_129)))) {
                                    u32 val_132 =
                                        detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                                    u32 val_133 = (val_130 << 2u);
                                    u32 val_134 = detail::readGuest<u32>((val_133 + val_132));
                                    mval_131 = val_134;
                                }
                                u32 val_135 =
                                    detail::readField<u32>(detail::globalPtr(mval_131), 0x0);
                                u32 val_136 =
                                    detail::readField<u32>(detail::globalPtr(val_135), 0x74);
                                u32 val_137 =
                                    detail::readField<u32>(detail::globalPtr(val_136), 0x74);
                                u32 val_138 =
                                    static_cast<u32>(static_cast<s32>(static_cast<s16>(res_118)));
                                botw::abi::call<void>(val_137, val_135,
                                                      detail::addOffset(stack_buf.ptr(), 0x20),
                                                      val_138);
                                f32 fval_140 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                                f32 fval_141 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                                f32 fval_142 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_140);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_142);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_141);
                                u32 res_143 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_143);
                            }
                        }
                    }
                }
            } else {
                u32 val_144 = static_cast<u32>(static_cast<s32>(static_cast<s16>(res_60)));
                if (static_cast<s32>(val_144) == -1) {
                    f32 fval_145 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_145);
                    f32 fval_146 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
                    f32 fval_147 =
                        static_cast<f32>(static_cast<f64>(fval_146) * static_cast<f64>(fval_146));
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_146);
                    f32 fval_148 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
                    f32 fval_149 = static_cast<f32>(std::fma(static_cast<f64>(fval_145),
                                                             static_cast<f64>(fval_145),
                                                             static_cast<f64>(fval_147)));
                    f32 fval_150 = static_cast<f32>(std::fma(static_cast<f64>(fval_148),
                                                             static_cast<f64>(fval_148),
                                                             static_cast<f64>(fval_149)));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_148);
                    if (!((static_cast<f64>(fval_150) > static_cast<f64>(0.0f)))) {
                        u32 val_151 = detail::readField<u32>(param_p0, 0x34);
                        u8 flag_152 = detail::readField<u8>(detail::globalPtr(val_151), 0x0);
                        if (static_cast<u32>(flag_152) == static_cast<u32>(gflag_7)) {
                            f32 fval_153 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_153);
                            f32 fval_154 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_154);
                            f32 fval_155 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_155);
                            u32 res_156 = botw::abi::call<u32>(
                                0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                            return detail::globalPtr<ksys::act::ai::ActionBase>(res_156);
                        } else {
                            u32 res_157 = botw::abi::call<u32>(0x03985f28u, val_2,
                                                               detail::addOffset(param_p0, 0x34));
                            u32 val_158 = static_cast<u32>(static_cast<s32>(res_157) >> 16);
                            if (static_cast<s32>(val_158) == -1) {
                                f32 fval_159 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_159);
                                f32 fval_160 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_160);
                                f32 fval_161 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_161);
                                u32 res_162 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_162);
                            } else {
                                u32 val_163 =
                                    static_cast<u32>(static_cast<s32>(static_cast<s16>(res_157)));
                                if (static_cast<s32>(val_163) == -1) {
                                    f32 fval_164 =
                                        detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_164);
                                    f32 fval_165 =
                                        detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_165);
                                    f32 fval_166 =
                                        detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_166);
                                    u32 res_167 = botw::abi::call<u32>(
                                        0x037d02b4u, param_u1,
                                        detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u,
                                        detail::addOffset(stack_buf.ptr(), 0x14));
                                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_167);
                                } else {
                                    u32 val_168 =
                                        detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                                    u32 val_169 = static_cast<u32>(static_cast<s32>(res_157) >> 16);
                                    u32 mval_170 = 0x0u;
                                    if (!(!((val_169 < val_168)))) {
                                        u32 val_171 =
                                            detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                                        u32 val_172 = (val_169 << 2u);
                                        u32 val_173 = detail::readGuest<u32>((val_172 + val_171));
                                        mval_170 = val_173;
                                    }
                                    u32 val_174 =
                                        detail::readField<u32>(detail::globalPtr(mval_170), 0x0);
                                    u32 val_175 =
                                        detail::readField<u32>(detail::globalPtr(val_174), 0x74);
                                    u32 val_176 =
                                        detail::readField<u32>(detail::globalPtr(val_175), 0x74);
                                    u32 val_177 = static_cast<u32>(
                                        static_cast<s32>(static_cast<s16>(res_157)));
                                    botw::abi::call<void>(val_176, val_174,
                                                          detail::addOffset(stack_buf.ptr(), 0x20),
                                                          val_177);
                                    f32 fval_179 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                                    f32 fval_180 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                                    f32 fval_181 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_179);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_181);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_180);
                                    u32 res_182 = botw::abi::call<u32>(
                                        0x037d02b4u, param_u1,
                                        detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u,
                                        detail::addOffset(stack_buf.ptr(), 0x14));
                                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_182);
                                }
                            }
                        }
                    } else {
                        f64 dval_183 = (1.0 / std::sqrt(static_cast<f64>(fval_150)));
                        f32 fval_184 = static_cast<f32>(dval_183 * dval_183);
                        f32 fval_185 = static_cast<f32>(dval_183 * static_cast<f64>(0.5f));
                        f32 fval_186 = static_cast<f32>(-std::fma(static_cast<f64>(fval_184),
                                                                  static_cast<f64>(fval_150),
                                                                  -(static_cast<f64>(3.0f))));
                        f32 fval_187 = static_cast<f32>(static_cast<f64>(fval_186) *
                                                        static_cast<f64>(fval_185));
                        f32 fval_188 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        u8 flag_189 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
                        f32 fval_190 = static_cast<f32>(static_cast<f64>(fval_188) *
                                                        static_cast<f64>(fval_187));
                        f32 ps0_191 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_192 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        u32 val_193 = detail::readField<u32>(param_p0, 0x34);
                        f32 ps0_194 = static_cast<f32>(static_cast<f64>(ps0_191) *
                                                       static_cast<f64>(fval_187));
                        f32 ps1_195 = static_cast<f32>(static_cast<f64>(ps1_192) *
                                                       static_cast<f64>(fval_187));
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_190);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_194);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_195);
                        u8 flag_196 = detail::readField<u8>(detail::globalPtr(val_193), 0x0);
                        if (static_cast<u32>(flag_196) == static_cast<u32>(flag_189)) {
                            f32 fval_197 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_197);
                            f32 fval_198 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_198);
                            f32 fval_199 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_199);
                            u32 res_200 = botw::abi::call<u32>(
                                0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                            return detail::globalPtr<ksys::act::ai::ActionBase>(res_200);
                        } else {
                            u32 res_201 = botw::abi::call<u32>(0x03985f28u, val_2,
                                                               detail::addOffset(param_p0, 0x34));
                            u32 val_202 = static_cast<u32>(static_cast<s32>(res_201) >> 16);
                            if (static_cast<s32>(val_202) == -1) {
                                f32 fval_203 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_203);
                                f32 fval_204 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_204);
                                f32 fval_205 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_205);
                                u32 res_206 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_206);
                            } else {
                                u32 val_207 =
                                    static_cast<u32>(static_cast<s32>(static_cast<s16>(res_201)));
                                if (static_cast<s32>(val_207) == -1) {
                                    f32 fval_208 =
                                        detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_208);
                                    f32 fval_209 =
                                        detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_209);
                                    f32 fval_210 =
                                        detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_210);
                                    u32 res_211 = botw::abi::call<u32>(
                                        0x037d02b4u, param_u1,
                                        detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u,
                                        detail::addOffset(stack_buf.ptr(), 0x14));
                                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_211);
                                } else {
                                    u32 val_212 =
                                        detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                                    u32 val_213 = static_cast<u32>(static_cast<s32>(res_201) >> 16);
                                    u32 mval_214 = 0x0u;
                                    if (!(!((val_213 < val_212)))) {
                                        u32 val_215 =
                                            detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                                        u32 val_216 = (val_213 << 2u);
                                        u32 val_217 = detail::readGuest<u32>((val_216 + val_215));
                                        mval_214 = val_217;
                                    }
                                    u32 val_218 =
                                        detail::readField<u32>(detail::globalPtr(mval_214), 0x0);
                                    u32 val_219 =
                                        detail::readField<u32>(detail::globalPtr(val_218), 0x74);
                                    u32 val_220 =
                                        detail::readField<u32>(detail::globalPtr(val_219), 0x74);
                                    u32 val_221 = static_cast<u32>(
                                        static_cast<s32>(static_cast<s16>(res_201)));
                                    botw::abi::call<void>(val_220, val_218,
                                                          detail::addOffset(stack_buf.ptr(), 0x20),
                                                          val_221);
                                    f32 fval_223 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                                    f32 fval_224 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                                    f32 fval_225 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_223);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_225);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_224);
                                    u32 res_226 = botw::abi::call<u32>(
                                        0x037d02b4u, param_u1,
                                        detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u,
                                        detail::addOffset(stack_buf.ptr(), 0x14));
                                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_226);
                                }
                            }
                        }
                    }
                } else {
                    u32 val_227 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                    u32 val_228 = static_cast<u32>(static_cast<s32>(res_60) >> 16);
                    u32 mval_229 = 0x0u;
                    if (!(!((val_228 < val_227)))) {
                        u32 val_230 = detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                        u32 val_231 = (val_228 << 2u);
                        u32 val_232 = detail::readGuest<u32>((val_231 + val_230));
                        mval_229 = val_232;
                    }
                    u32 val_233 = detail::readField<u32>(detail::globalPtr(mval_229), 0x0);
                    u32 val_234 = detail::readField<u32>(detail::globalPtr(val_233), 0x74);
                    u32 val_235 = detail::readField<u32>(detail::globalPtr(val_234), 0x74);
                    u32 val_236 = static_cast<u32>(static_cast<s32>(static_cast<s16>(res_60)));
                    botw::abi::call<void>(val_235, val_233,
                                          detail::addOffset(stack_buf.ptr(), 0x20), val_236,
                                          val_234);
                    botw::abi::call<void>(0x0221e8f8u, param_p0,
                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                          detail::addOffset(stack_buf.ptr(), 0x20));
                    u32 val_239 = detail::readField<u32>(param_p0, 0x34);
                    u8 flag_240 = detail::readField<u8>(detail::globalPtr(val_239), 0x0);
                    if (!((static_cast<u32>(flag_240) == static_cast<u32>(gflag_7)))) {
                        u32 res_241 = botw::abi::call<u32>(0x03985f28u, val_2,
                                                           detail::addOffset(param_p0, 0x34));
                        u32 val_242 = static_cast<u32>(static_cast<s32>(res_241) >> 16);
                        if (static_cast<s32>(val_242) == -1) {
                            f32 fval_243 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_243);
                            f32 fval_244 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_244);
                            f32 fval_245 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_245);
                            u32 res_246 = botw::abi::call<u32>(
                                0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                            return detail::globalPtr<ksys::act::ai::ActionBase>(res_246);
                        } else {
                            u32 val_247 =
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_241)));
                            if (static_cast<s32>(val_247) == -1) {
                                f32 fval_248 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_248);
                                f32 fval_249 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_249);
                                f32 fval_250 =
                                    detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_250);
                                u32 res_251 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_251);
                            } else {
                                u32 val_252 =
                                    detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                                u32 val_253 = static_cast<u32>(static_cast<s32>(res_241) >> 16);
                                u32 mval_254 = 0x0u;
                                if (!(!((val_253 < val_252)))) {
                                    u32 val_255 =
                                        detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                                    u32 val_256 = (val_253 << 2u);
                                    u32 val_257 = detail::readGuest<u32>((val_256 + val_255));
                                    mval_254 = val_257;
                                }
                                u32 val_258 =
                                    detail::readField<u32>(detail::globalPtr(mval_254), 0x0);
                                u32 val_259 =
                                    detail::readField<u32>(detail::globalPtr(val_258), 0x74);
                                u32 val_260 =
                                    detail::readField<u32>(detail::globalPtr(val_259), 0x74);
                                u32 val_261 =
                                    static_cast<u32>(static_cast<s32>(static_cast<s16>(res_241)));
                                botw::abi::call<void>(val_260, val_258,
                                                      detail::addOffset(stack_buf.ptr(), 0x20),
                                                      val_261);
                                f32 fval_263 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                                f32 fval_264 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                                f32 fval_265 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_263);
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_265);
                                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_264);
                                u32 res_266 = botw::abi::call<u32>(
                                    0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                                    0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                                return detail::globalPtr<ksys::act::ai::ActionBase>(res_266);
                            }
                        }
                    } else {
                        f32 fval_267 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_267);
                        f32 fval_268 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_268);
                        f32 fval_269 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_269);
                        u32 res_270 = botw::abi::call<u32>(
                            0x037d02b4u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                            0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x14));
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_270);
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0221e9c0, &action_helper_0221e9c0);

ksys::act::ai::ActionBase* action_helper_0221f408(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ada64u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffda64u);
    detail::writeGuest<f32>(0x104ada58u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ada60u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ada54u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ada5cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ada84u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffda84u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ada61u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ada74u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffda74u);
    detail::writeGuest<f32>(0x104adaa0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104adab0u, 1.0f);
    detail::writeGuest<f32>(0x104adad8u, 0.0f);
    detail::writeGuest<f32>(0x104adad4u, 1.0f);
    detail::writeGuest<f32>(0x104adac0u, 0.5f);
    detail::writeGuest<u32>(0x104ada50u, 0x0u);
    detail::writeGuest<f32>(0x104adadcu, 0.0f);
    detail::writeGuest<f32>(0x104adae0u, 0.5f);
    detail::writeGuest<f32>(0x104adb04u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffdb04u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104adab4u, 1.0f);
    detail::writeGuest<f32>(0x104adaacu, 1.0f);
    detail::writeGuest<f32>(0x104adb14u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffdb14u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104adae8u, 1.0f);
    detail::writeGuest<f32>(0x104adaecu, 0.0f);
    detail::writeGuest<f32>(0x104adab8u, 1.0f);
    detail::writeGuest<f32>(0x104adabcu, 1.0f);
    detail::writeGuest<f32>(0x104adaa4u, 1.0f);
    detail::writeGuest<f32>(0x104adaa8u, 1.0f);
    detail::writeGuest<f32>(0x104ada9cu, 0.5f);
    detail::writeGuest<f32>(0x104adaf0u, 1.0f);
    detail::writeGuest<f32>(0x104ada98u, 0.5f);
    detail::writeGuest<f32>(0x104adad0u, 1.0f);
    detail::writeGuest<f32>(0x104adac4u, 1.0f);
    detail::writeGuest<f32>(0x104adaccu, 0.0f);
    detail::writeGuest<f32>(0x104adae4u, 0.0f);
    detail::writeGuest<f32>(0x104adac8u, 0.0f);
    detail::writeGuest<f32>(0x104adaf4u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffdaf4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104adb24u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffdb24u);
    detail::writeGuest<f32>(0x104ada94u, 0.5f);
    detail::writeGuest<f32>(0x104adb70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104adb7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104adb84u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffdb84u);
    detail::writeGuest<f32>(0x104adb60u, 0.5f);
    detail::writeGuest<f32>(0x104adb9cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104adb54u, 1.0f);
    detail::writeGuest<f32>(0x104adb58u, 0.0f);
    detail::writeGuest<f32>(0x104adb5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104adb98u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104adb94u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104adb78u, 1.0f);
    detail::writeGuest<f32>(0x104adb74u, 0.0f);
    detail::writeGuest<f32>(0x104adb80u, 0.5f);
    detail::writeGuest<f32>(0x104adb40u, 0.5f);
    detail::writeGuest<f32>(0x104adb34u, 1.0f);
    detail::writeGuest<f32>(0x104adb38u, 1.0f);
    detail::writeGuest<f32>(0x104adb3cu, 0.0f);
    detail::writeGuest<f32>(0x104adb6cu, 1.0f);
    detail::writeGuest<f32>(0x104adb68u, 1.0f);
    detail::writeGuest<f32>(0x104adb64u, 0.0f);
    detail::writeGuest<f32>(0x104adb50u, 1.0f);
    detail::writeGuest<f32>(0x104adb44u, 1.0f);
    detail::writeGuest<f32>(0x104adb4cu, 1.0f);
    detail::writeGuest<f32>(0x104adb48u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0221f408, &action_helper_0221f408);

ksys::act::ai::ActionBase* action_helper_022245d8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104adca8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffdca8u);
    detail::writeGuest<f32>(0x104adc9cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104adca4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104adc98u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104adca0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104adcc8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffdcc8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104adca5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104adcb8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffdcb8u);
    detail::writeGuest<f32>(0x104adce4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104adcf4u, 1.0f);
    detail::writeGuest<f32>(0x104add1cu, 0.0f);
    detail::writeGuest<f32>(0x104add18u, 1.0f);
    detail::writeGuest<f32>(0x104add04u, 0.5f);
    detail::writeGuest<u32>(0x104adc94u, 0x0u);
    detail::writeGuest<f32>(0x104add20u, 0.0f);
    detail::writeGuest<f32>(0x104add24u, 0.5f);
    detail::writeGuest<f32>(0x104add48u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffdd48u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104adcf8u, 1.0f);
    detail::writeGuest<f32>(0x104adcf0u, 1.0f);
    detail::writeGuest<f32>(0x104add58u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffdd58u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104add2cu, 1.0f);
    detail::writeGuest<f32>(0x104add30u, 0.0f);
    detail::writeGuest<f32>(0x104adcfcu, 1.0f);
    detail::writeGuest<f32>(0x104add00u, 1.0f);
    detail::writeGuest<f32>(0x104adce8u, 1.0f);
    detail::writeGuest<f32>(0x104adcecu, 1.0f);
    detail::writeGuest<f32>(0x104adce0u, 0.5f);
    detail::writeGuest<f32>(0x104add34u, 1.0f);
    detail::writeGuest<f32>(0x104adcdcu, 0.5f);
    detail::writeGuest<f32>(0x104add14u, 1.0f);
    detail::writeGuest<f32>(0x104add08u, 1.0f);
    detail::writeGuest<f32>(0x104add10u, 0.0f);
    detail::writeGuest<f32>(0x104add28u, 0.0f);
    detail::writeGuest<f32>(0x104add0cu, 0.0f);
    detail::writeGuest<f32>(0x104add38u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffdd38u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104add68u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffdd68u);
    detail::writeGuest<f32>(0x104adcd8u, 0.5f);
    detail::writeGuest<f32>(0x104addb4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104addc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104addc8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffddc8u);
    detail::writeGuest<f32>(0x104adda4u, 0.5f);
    detail::writeGuest<f32>(0x104adde0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104add98u, 1.0f);
    detail::writeGuest<f32>(0x104add9cu, 0.0f);
    detail::writeGuest<f32>(0x104adda0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104adddcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104addd8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104addbcu, 1.0f);
    detail::writeGuest<f32>(0x104addb8u, 0.0f);
    detail::writeGuest<f32>(0x104addc4u, 0.5f);
    detail::writeGuest<f32>(0x104add84u, 0.5f);
    detail::writeGuest<f32>(0x104add78u, 1.0f);
    detail::writeGuest<f32>(0x104add7cu, 1.0f);
    detail::writeGuest<f32>(0x104add80u, 0.0f);
    detail::writeGuest<f32>(0x104addb0u, 1.0f);
    detail::writeGuest<f32>(0x104addacu, 1.0f);
    detail::writeGuest<f32>(0x104adda8u, 0.0f);
    detail::writeGuest<f32>(0x104add94u, 1.0f);
    detail::writeGuest<f32>(0x104add88u, 1.0f);
    detail::writeGuest<f32>(0x104add90u, 1.0f);
    detail::writeGuest<f32>(0x104add8cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022245d8, &action_helper_022245d8);

ksys::act::ai::ActionBase* action_helper_02224cec(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 > 0x3u) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    }
    u8 flag_3 = detail::readGuest<u8>((0x1005a7a8u + val_2));
    return detail::globalPtr<ksys::act::ai::ActionBase>(static_cast<u32>(flag_3));
}
BOTW_EXPORT(0x02224cec, &action_helper_02224cec);

ksys::act::ai::ActionBase* action_helper_0222506c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104addf8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffddf8u);
    detail::writeGuest<f32>(0x104addecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104addf4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104adde8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104addf0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ade18u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffde18u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104addf5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ade08u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffde08u);
    detail::writeGuest<f32>(0x104ade34u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ade44u, 1.0f);
    detail::writeGuest<f32>(0x104ade6cu, 0.0f);
    detail::writeGuest<f32>(0x104ade68u, 1.0f);
    detail::writeGuest<f32>(0x104ade54u, 0.5f);
    detail::writeGuest<u32>(0x104adde4u, 0x0u);
    detail::writeGuest<f32>(0x104ade70u, 0.0f);
    detail::writeGuest<f32>(0x104ade74u, 0.5f);
    detail::writeGuest<f32>(0x104ade98u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffde98u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ade48u, 1.0f);
    detail::writeGuest<f32>(0x104ade40u, 1.0f);
    detail::writeGuest<f32>(0x104adea8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffdea8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ade7cu, 1.0f);
    detail::writeGuest<f32>(0x104ade80u, 0.0f);
    detail::writeGuest<f32>(0x104ade4cu, 1.0f);
    detail::writeGuest<f32>(0x104ade50u, 1.0f);
    detail::writeGuest<f32>(0x104ade38u, 1.0f);
    detail::writeGuest<f32>(0x104ade3cu, 1.0f);
    detail::writeGuest<f32>(0x104ade30u, 0.5f);
    detail::writeGuest<f32>(0x104ade84u, 1.0f);
    detail::writeGuest<f32>(0x104ade2cu, 0.5f);
    detail::writeGuest<f32>(0x104ade64u, 1.0f);
    detail::writeGuest<f32>(0x104ade58u, 1.0f);
    detail::writeGuest<f32>(0x104ade60u, 0.0f);
    detail::writeGuest<f32>(0x104ade78u, 0.0f);
    detail::writeGuest<f32>(0x104ade5cu, 0.0f);
    detail::writeGuest<f32>(0x104ade88u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffde88u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104adeb8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffdeb8u);
    detail::writeGuest<f32>(0x104ade28u, 0.5f);
    detail::writeGuest<f32>(0x104adf04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104adf10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104adf18u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffdf18u);
    detail::writeGuest<f32>(0x104adef4u, 0.5f);
    detail::writeGuest<f32>(0x104adf30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104adee8u, 1.0f);
    detail::writeGuest<f32>(0x104adeecu, 0.0f);
    detail::writeGuest<f32>(0x104adef0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104adf2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104adf28u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104adf0cu, 1.0f);
    detail::writeGuest<f32>(0x104adf08u, 0.0f);
    detail::writeGuest<f32>(0x104adf14u, 0.5f);
    detail::writeGuest<f32>(0x104aded4u, 0.5f);
    detail::writeGuest<f32>(0x104adec8u, 1.0f);
    detail::writeGuest<f32>(0x104adeccu, 1.0f);
    detail::writeGuest<f32>(0x104aded0u, 0.0f);
    detail::writeGuest<f32>(0x104adf00u, 1.0f);
    detail::writeGuest<f32>(0x104adefcu, 1.0f);
    detail::writeGuest<f32>(0x104adef8u, 0.0f);
    detail::writeGuest<f32>(0x104adee4u, 1.0f);
    detail::writeGuest<f32>(0x104aded8u, 1.0f);
    detail::writeGuest<f32>(0x104adee0u, 1.0f);
    detail::writeGuest<f32>(0x104adedcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0222506c, &action_helper_0222506c);

ksys::act::ai::ActionBase* action_helper_02228a30(void* param_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (0x10260000u + 0x3a00u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x114);
    u32 res_4 = detail::vcallAt<u32>(param_p0, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_5 = detail::readField<u32>(param_p0, 0xc);
    if (static_cast<s32>(res_4) == 0) {
        (void)detail::readField<u32>(detail::globalPtr(val_5), 0x11c);
        u32 res_7 = detail::vcallAt<u32>(param_p0, 0xc, 0x11c);
        u32 mval_8 = res_7;
        if (!((static_cast<s32>(res_7) == 0))) {
            u32 val_9 = detail::readField<u32>(param_p0, 0xc);
            (void)detail::readField<u32>(detail::globalPtr(val_9), 0x10c);
            u32 res_11 = detail::vcallAt<u32>(param_p0, 0xc, 0x10c);
            mval_8 = res_11;
        }
        return detail::globalPtr<ksys::act::ai::ActionBase>(mval_8);
    } else {
        (void)detail::readField<u32>(detail::globalPtr(val_5), 0x124);
        u32 res_13 = detail::vcallAt<u32>(param_p0, 0xc, 0x124);
        (void)detail::readField<u32>(detail::globalPtr(val_5), 0x104);
        u8 flag_15 = detail::readField<u8>(param_p0, 0x34);
        u32 res_16 = detail::vcallAt<u32>(param_p0, 0xc, 0x104, res_13,
                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                          static_cast<u32>(flag_15), 1.0f);
        detail::writeField<u8>(param_p0, 0x34, static_cast<u8>(0x1u));
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_16);
    }
}
BOTW_EXPORT(0x02228a30, &action_helper_02228a30);

ksys::act::ai::ActionBase* action_helper_02229220(void* param_p0) {
    botw::abi::call<void>(0x02228cf4u, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02c19c50u, val_2, detail::addOffset(param_p0, 0x3c));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x02229220, &action_helper_02229220);

ksys::act::ai::ActionBase* action_helper_02229258(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ae18cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffe18cu);
    detail::writeGuest<f32>(0x104ae180u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ae188u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ae17cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ae184u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae1acu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffe1acu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ae189u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ae19cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffe19cu);
    detail::writeGuest<f32>(0x104ae1c8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae1d8u, 1.0f);
    detail::writeGuest<f32>(0x104ae200u, 0.0f);
    detail::writeGuest<f32>(0x104ae1fcu, 1.0f);
    detail::writeGuest<f32>(0x104ae1e8u, 0.5f);
    detail::writeGuest<u32>(0x104ae178u, 0x0u);
    detail::writeGuest<f32>(0x104ae204u, 0.0f);
    detail::writeGuest<f32>(0x104ae208u, 0.5f);
    detail::writeGuest<f32>(0x104ae22cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffe22cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae1dcu, 1.0f);
    detail::writeGuest<f32>(0x104ae1d4u, 1.0f);
    detail::writeGuest<f32>(0x104ae23cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffe23cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae210u, 1.0f);
    detail::writeGuest<f32>(0x104ae214u, 0.0f);
    detail::writeGuest<f32>(0x104ae1e0u, 1.0f);
    detail::writeGuest<f32>(0x104ae1e4u, 1.0f);
    detail::writeGuest<f32>(0x104ae1ccu, 1.0f);
    detail::writeGuest<f32>(0x104ae1d0u, 1.0f);
    detail::writeGuest<f32>(0x104ae1c4u, 0.5f);
    detail::writeGuest<f32>(0x104ae218u, 1.0f);
    detail::writeGuest<f32>(0x104ae1c0u, 0.5f);
    detail::writeGuest<f32>(0x104ae1f8u, 1.0f);
    detail::writeGuest<f32>(0x104ae1ecu, 1.0f);
    detail::writeGuest<f32>(0x104ae1f4u, 0.0f);
    detail::writeGuest<f32>(0x104ae20cu, 0.0f);
    detail::writeGuest<f32>(0x104ae1f0u, 0.0f);
    detail::writeGuest<f32>(0x104ae21cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffe21cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ae24cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffe24cu);
    detail::writeGuest<f32>(0x104ae1bcu, 0.5f);
    detail::writeGuest<f32>(0x104ae298u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae2a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae2acu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffe2acu);
    detail::writeGuest<f32>(0x104ae288u, 0.5f);
    detail::writeGuest<f32>(0x104ae2c4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae27cu, 1.0f);
    detail::writeGuest<f32>(0x104ae280u, 0.0f);
    detail::writeGuest<f32>(0x104ae284u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ae2c0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae2bcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ae2a0u, 1.0f);
    detail::writeGuest<f32>(0x104ae29cu, 0.0f);
    detail::writeGuest<f32>(0x104ae2a8u, 0.5f);
    detail::writeGuest<f32>(0x104ae268u, 0.5f);
    detail::writeGuest<f32>(0x104ae25cu, 1.0f);
    detail::writeGuest<f32>(0x104ae260u, 1.0f);
    detail::writeGuest<f32>(0x104ae264u, 0.0f);
    detail::writeGuest<f32>(0x104ae294u, 1.0f);
    detail::writeGuest<f32>(0x104ae290u, 1.0f);
    detail::writeGuest<f32>(0x104ae28cu, 0.0f);
    detail::writeGuest<f32>(0x104ae278u, 1.0f);
    detail::writeGuest<f32>(0x104ae26cu, 1.0f);
    detail::writeGuest<f32>(0x104ae274u, 1.0f);
    detail::writeGuest<f32>(0x104ae270u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02229258, &action_helper_02229258);

ksys::act::ai::ActionBase* action_helper_02229e00(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ae2dcu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffe2dcu);
    detail::writeGuest<f32>(0x104ae2d0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ae2d8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ae2ccu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ae2d4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae2fcu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffe2fcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ae2d9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ae2ecu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffe2ecu);
    detail::writeGuest<f32>(0x104ae318u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae328u, 1.0f);
    detail::writeGuest<f32>(0x104ae350u, 0.0f);
    detail::writeGuest<f32>(0x104ae34cu, 1.0f);
    detail::writeGuest<f32>(0x104ae338u, 0.5f);
    detail::writeGuest<u32>(0x104ae2c8u, 0x0u);
    detail::writeGuest<f32>(0x104ae354u, 0.0f);
    detail::writeGuest<f32>(0x104ae358u, 0.5f);
    detail::writeGuest<f32>(0x104ae37cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffe37cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae32cu, 1.0f);
    detail::writeGuest<f32>(0x104ae324u, 1.0f);
    detail::writeGuest<f32>(0x104ae38cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffe38cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae360u, 1.0f);
    detail::writeGuest<f32>(0x104ae364u, 0.0f);
    detail::writeGuest<f32>(0x104ae330u, 1.0f);
    detail::writeGuest<f32>(0x104ae334u, 1.0f);
    detail::writeGuest<f32>(0x104ae31cu, 1.0f);
    detail::writeGuest<f32>(0x104ae320u, 1.0f);
    detail::writeGuest<f32>(0x104ae314u, 0.5f);
    detail::writeGuest<f32>(0x104ae368u, 1.0f);
    detail::writeGuest<f32>(0x104ae310u, 0.5f);
    detail::writeGuest<f32>(0x104ae348u, 1.0f);
    detail::writeGuest<f32>(0x104ae33cu, 1.0f);
    detail::writeGuest<f32>(0x104ae344u, 0.0f);
    detail::writeGuest<f32>(0x104ae35cu, 0.0f);
    detail::writeGuest<f32>(0x104ae340u, 0.0f);
    detail::writeGuest<f32>(0x104ae36cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffe36cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ae39cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffe39cu);
    detail::writeGuest<f32>(0x104ae30cu, 0.5f);
    detail::writeGuest<f32>(0x104ae3e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae3f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae3fcu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffe3fcu);
    detail::writeGuest<f32>(0x104ae3d8u, 0.5f);
    detail::writeGuest<f32>(0x104ae414u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae3ccu, 1.0f);
    detail::writeGuest<f32>(0x104ae3d0u, 0.0f);
    detail::writeGuest<f32>(0x104ae3d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ae410u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae40cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ae3f0u, 1.0f);
    detail::writeGuest<f32>(0x104ae3ecu, 0.0f);
    detail::writeGuest<f32>(0x104ae3f8u, 0.5f);
    detail::writeGuest<f32>(0x104ae3b8u, 0.5f);
    detail::writeGuest<f32>(0x104ae3acu, 1.0f);
    detail::writeGuest<f32>(0x104ae3b0u, 1.0f);
    detail::writeGuest<f32>(0x104ae3b4u, 0.0f);
    detail::writeGuest<f32>(0x104ae3e4u, 1.0f);
    detail::writeGuest<f32>(0x104ae3e0u, 1.0f);
    detail::writeGuest<f32>(0x104ae3dcu, 0.0f);
    detail::writeGuest<f32>(0x104ae3c8u, 1.0f);
    detail::writeGuest<f32>(0x104ae3bcu, 1.0f);
    detail::writeGuest<f32>(0x104ae3c4u, 1.0f);
    detail::writeGuest<f32>(0x104ae3c0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02229e00, &action_helper_02229e00);

ksys::act::ai::ActionBase* action_helper_0222cb4c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104ae45cu, 0x8004efu);
    detail::writeGuest<u8>(0x104ae461u, static_cast<u8>(0xfeu));
    detail::writeGuest<u32>(0x104ae450u, 0x0u);
    detail::writeGuest<f32>(0x104ae454u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u8>(0x104ae460u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ae464u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffe464u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, -1.0f);
    detail::writeGuest<f32>(0x104ae458u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0222cb4c, &action_helper_0222cb4c);

ksys::act::ai::ActionBase* action_helper_0222d9d4(void* param_p0, void* param_p1, void* param_p2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x108u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p1, 0x34);
    u32 val_2 = detail::readField<u32>(param_p1, 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_1);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_2);
    u32 val_3 = detail::readField<u32>(param_p1, 0x38);
    f32 fval_4 = detail::readField<f32>(param_p0, 0xb0);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_3);
    botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x18),
                          detail::addOffset(param_p0, 0xa0),
                          detail::addOffset(stack_buf.ptr(), 0x68));
    f32 ps0_6 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 ps1_7 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 ps0_8 = detail::readField<f32>(param_p0, 0xa0);
    f32 ps1_9 = detail::readField<f32>(param_p0, 0xa4);
    f32 fval_10 = detail::readField<f32>(param_p0, 0xa8);
    f32 ps0_11 = static_cast<f32>(static_cast<f64>(ps0_6) * static_cast<f64>(ps0_8));
    f32 ps1_12 = static_cast<f32>(static_cast<f64>(ps1_7) * static_cast<f64>(ps1_9));
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps0_14 = static_cast<f32>(static_cast<f64>(ps0_11) + static_cast<f64>(ps1_12));
    f32 fval_16 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_10), static_cast<f64>(ps0_14)));
    f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_16) + static_cast<f64>(1.0f));
    f32 mfv_20 = 0.0f;
    f32 mfv_24 = 0.0f;
    f32 mfv_25 = 0.0f;
    if (static_cast<f64>(fval_17) > static_cast<f64>(1.1920929e-06f)) {
        f32 fres_38 = botw::abi::call<f32>(0x04210d48u, fval_4);
        f32 mfv_39 = 0.0f;
        f32 mfv_40 = 0.0f;
        f32 mfv_41 = 0.0f;
        f32 mfv_42 = 0.0f;
        if (!((static_cast<f64>(fres_38) > static_cast<f64>(fval_16)))) {
            f32 fval_49 = static_cast<f32>(static_cast<f64>(fval_17) + static_cast<f64>(fval_17));
            f32 mfv_50 = 0.0f;
            f32 mfv_51 = 0.0f;
            f32 mfv_52 = 0.0f;
            if (static_cast<f64>(fval_49) > static_cast<f64>(0.0f)) {
                f64 dval_53 = (1.0 / std::sqrt(static_cast<f64>(fval_49)));
                f32 fval_54 = static_cast<f32>(dval_53 * dval_53);
                f32 fval_55 = static_cast<f32>(dval_53 * static_cast<f64>(0.5f));
                f32 fval_56 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_54), static_cast<f64>(fval_49),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_57 =
                    static_cast<f32>(static_cast<f64>(fval_56) * static_cast<f64>(fval_55));
                f32 ps0_58 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                f32 ps1_59 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                f32 ps0_60 = static_cast<f32>(static_cast<f64>(ps0_58) * static_cast<f64>(fval_57));
                f32 ps1_61 = static_cast<f32>(static_cast<f64>(ps1_59) * static_cast<f64>(fval_57));
                f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_60);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_61);
                mfv_50 = fval_57;
                mfv_51 = fval_62;
                mfv_52 = fval_57;
            } else {
                f32 ps0_63 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                f32 ps1_64 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                f32 ps0_65 = static_cast<f32>(static_cast<f64>(ps0_63) * static_cast<f64>(0.0f));
                f32 ps1_66 = static_cast<f32>(static_cast<f64>(ps1_64) * static_cast<f64>(0.0f));
                f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_65);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_66);
                mfv_50 = 0.0f;
                mfv_51 = fval_67;
                mfv_52 = 0.0f;
            }
            f32 fval_68 = static_cast<f32>(static_cast<f64>(mfv_51) * static_cast<f64>(mfv_50));
            f32 fval_69 = static_cast<f32>(static_cast<f64>(fval_49) * static_cast<f64>(mfv_52));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_68);
            f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_71 = static_cast<f32>(static_cast<f64>(fval_69) * static_cast<f64>(0.5f));
            f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_71);
            mfv_39 = fval_70;
            mfv_40 = fval_72;
            mfv_41 = fval_68;
            mfv_42 = fval_71;
        } else {
            f32 fval_73 = static_cast<f32>(static_cast<f64>(fres_38) + static_cast<f64>(1.0f));
            f32 fval_74 = static_cast<f32>(static_cast<f64>(fval_73) + static_cast<f64>(fval_73));
            f32 mfv_75 = 0.0f;
            f32 mfv_76 = 0.0f;
            f32 mfv_77 = 0.0f;
            f32 mfv_78 = 0.0f;
            if (static_cast<f64>(fval_74) > static_cast<f64>(0.0f)) {
                f64 dval_85 = (1.0 / std::sqrt(static_cast<f64>(fval_74)));
                f32 fval_86 = static_cast<f32>(dval_85 * dval_85);
                f32 fval_87 = static_cast<f32>(dval_85 * static_cast<f64>(0.5f));
                f32 fval_88 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_86), static_cast<f64>(fval_74),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_89 =
                    static_cast<f32>(static_cast<f64>(fval_88) * static_cast<f64>(fval_87));
                f32 fres_90 = botw::abi::call<f32>(0x04210514u, fval_4);
                f32 fval_91 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               -(static_cast<f64>(1.0f))));
                f32 mfv_92 = 0.0f;
                f32 mfv_93 = 0.0f;
                f32 mfv_94 = 0.0f;
                f32 mfv_95 = 0.0f;
                if (static_cast<f64>(fval_91) > static_cast<f64>(0.0f)) {
                    f32 fval_96 = static_cast<f32>(-std::fma(static_cast<f64>(fval_16),
                                                             static_cast<f64>(fval_16),
                                                             -(static_cast<f64>(1.0f))));
                    f64 dval_97 = (1.0 / std::sqrt(static_cast<f64>(fval_96)));
                    f32 fval_98 = static_cast<f32>(dval_97 * dval_97);
                    f32 fval_99 = static_cast<f32>(dval_97 * static_cast<f64>(0.5f));
                    f32 fval_100 = static_cast<f32>(-std::fma(static_cast<f64>(fval_98),
                                                              static_cast<f64>(fval_96),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_101 =
                        static_cast<f32>(static_cast<f64>(fval_100) * static_cast<f64>(fval_99));
                    f32 fval_102 =
                        static_cast<f32>(static_cast<f64>(fres_90) * static_cast<f64>(fval_101));
                    f32 ps0_103 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                    f32 ps1_104 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                    f32 fval_105 =
                        static_cast<f32>(static_cast<f64>(fval_89) * static_cast<f64>(fval_102));
                    f32 fval_106 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                    f32 fval_107 =
                        static_cast<f32>(static_cast<f64>(fval_74) * static_cast<f64>(fval_89));
                    f32 fval_108 =
                        static_cast<f32>(static_cast<f64>(fval_106) * static_cast<f64>(fval_105));
                    f32 fval_109 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_110 =
                        static_cast<f32>(static_cast<f64>(fval_107) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_108);
                    f32 ps0_111 =
                        static_cast<f32>(static_cast<f64>(ps0_103) * static_cast<f64>(fval_105));
                    f32 ps1_112 =
                        static_cast<f32>(static_cast<f64>(ps1_104) * static_cast<f64>(fval_105));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_110);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_111);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_112);
                    f32 fval_113 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    mfv_92 = fval_113;
                    mfv_93 = fval_109;
                    mfv_94 = fval_108;
                    mfv_95 = fval_110;
                } else {
                    f32 fval_114 =
                        static_cast<f32>(static_cast<f64>(fres_90) * static_cast<f64>(0.0f));
                    f32 ps0_115 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                    f32 ps1_116 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                    f32 fval_117 =
                        static_cast<f32>(static_cast<f64>(fval_89) * static_cast<f64>(fval_114));
                    f32 fval_118 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                    f32 fval_119 =
                        static_cast<f32>(static_cast<f64>(fval_74) * static_cast<f64>(fval_89));
                    f32 fval_120 =
                        static_cast<f32>(static_cast<f64>(fval_118) * static_cast<f64>(fval_117));
                    f32 fval_121 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_122 =
                        static_cast<f32>(static_cast<f64>(fval_119) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_120);
                    f32 ps0_123 =
                        static_cast<f32>(static_cast<f64>(ps0_115) * static_cast<f64>(fval_117));
                    f32 ps1_124 =
                        static_cast<f32>(static_cast<f64>(ps1_116) * static_cast<f64>(fval_117));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_122);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_123);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_124);
                    f32 fval_125 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    mfv_92 = fval_125;
                    mfv_93 = fval_121;
                    mfv_94 = fval_120;
                    mfv_95 = fval_122;
                }
                mfv_75 = mfv_92;
                mfv_76 = mfv_93;
                mfv_77 = mfv_94;
                mfv_78 = mfv_95;
            } else {
                f32 fres_126 = botw::abi::call<f32>(0x04210514u, fval_4);
                f32 fval_127 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               -(static_cast<f64>(1.0f))));
                f32 mfv_128 = 0.0f;
                f32 mfv_129 = 0.0f;
                f32 mfv_130 = 0.0f;
                f32 mfv_131 = 0.0f;
                if (!((static_cast<f64>(fval_127) > static_cast<f64>(0.0f)))) {
                    f32 fval_132 =
                        static_cast<f32>(static_cast<f64>(fres_126) * static_cast<f64>(0.0f));
                    f32 ps0_133 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                    f32 ps1_134 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                    f32 fval_135 =
                        static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_132));
                    f32 fval_136 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                    f32 fval_137 =
                        static_cast<f32>(static_cast<f64>(fval_74) * static_cast<f64>(0.0f));
                    f32 fval_138 =
                        static_cast<f32>(static_cast<f64>(fval_136) * static_cast<f64>(fval_135));
                    f32 fval_139 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_140 =
                        static_cast<f32>(static_cast<f64>(fval_137) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_138);
                    f32 ps0_141 =
                        static_cast<f32>(static_cast<f64>(ps0_133) * static_cast<f64>(fval_135));
                    f32 ps1_142 =
                        static_cast<f32>(static_cast<f64>(ps1_134) * static_cast<f64>(fval_135));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_140);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_141);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_142);
                    f32 fval_143 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    mfv_128 = fval_143;
                    mfv_129 = fval_139;
                    mfv_130 = fval_138;
                    mfv_131 = fval_140;
                } else {
                    f32 fval_144 = static_cast<f32>(-std::fma(static_cast<f64>(fval_16),
                                                              static_cast<f64>(fval_16),
                                                              -(static_cast<f64>(1.0f))));
                    f64 dval_145 = (1.0 / std::sqrt(static_cast<f64>(fval_144)));
                    f32 fval_146 = static_cast<f32>(dval_145 * dval_145);
                    f32 fval_147 = static_cast<f32>(dval_145 * static_cast<f64>(0.5f));
                    f32 fval_148 = static_cast<f32>(-std::fma(static_cast<f64>(fval_146),
                                                              static_cast<f64>(fval_144),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_149 =
                        static_cast<f32>(static_cast<f64>(fval_148) * static_cast<f64>(fval_147));
                    f32 fval_150 =
                        static_cast<f32>(static_cast<f64>(fres_126) * static_cast<f64>(fval_149));
                    f32 ps0_151 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                    f32 ps1_152 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                    f32 fval_153 =
                        static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_150));
                    f32 fval_154 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                    f32 fval_155 =
                        static_cast<f32>(static_cast<f64>(fval_74) * static_cast<f64>(0.0f));
                    f32 fval_156 =
                        static_cast<f32>(static_cast<f64>(fval_154) * static_cast<f64>(fval_153));
                    f32 fval_157 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_158 =
                        static_cast<f32>(static_cast<f64>(fval_155) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_156);
                    f32 ps0_159 =
                        static_cast<f32>(static_cast<f64>(ps0_151) * static_cast<f64>(fval_153));
                    f32 ps1_160 =
                        static_cast<f32>(static_cast<f64>(ps1_152) * static_cast<f64>(fval_153));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_158);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_159);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_160);
                    f32 fval_161 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    mfv_128 = fval_161;
                    mfv_129 = fval_157;
                    mfv_130 = fval_156;
                    mfv_131 = fval_158;
                }
                mfv_75 = mfv_128;
                mfv_76 = mfv_129;
                mfv_77 = mfv_130;
                mfv_78 = mfv_131;
            }
            mfv_39 = mfv_75;
            mfv_40 = mfv_76;
            mfv_41 = mfv_77;
            mfv_42 = mfv_78;
        }
        f32 fval_162 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_163 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_164 = static_cast<f32>(static_cast<f64>(fval_162) * static_cast<f64>(mfv_40));
        f32 fval_165 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_166 = static_cast<f32>(static_cast<f64>(mfv_41) * static_cast<f64>(fval_163));
        f32 fval_167 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_41), static_cast<f64>(fval_165), -(static_cast<f64>(fval_164))));
        f32 fval_168 = static_cast<f32>(std::fma(static_cast<f64>(mfv_39), static_cast<f64>(mfv_40),
                                                 -(static_cast<f64>(fval_166))));
        f32 fval_169 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_170 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_42), static_cast<f64>(fval_163), static_cast<f64>(fval_167)));
        f32 fval_171 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_172 = static_cast<f32>(static_cast<f64>(fval_169) * static_cast<f64>(fval_165));
        f32 fval_173 = static_cast<f32>(static_cast<f64>(fval_170) * static_cast<f64>(fval_171));
        f32 fval_174 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_162), static_cast<f64>(fval_163), -(static_cast<f64>(fval_172))));
        f32 fval_175 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_42), static_cast<f64>(fval_165), static_cast<f64>(fval_168)));
        f32 fval_176 = static_cast<f32>(std::fma(static_cast<f64>(mfv_42), static_cast<f64>(mfv_40),
                                                 static_cast<f64>(fval_174)));
        f32 fval_177 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_178 = static_cast<f32>(static_cast<f64>(fval_170) * static_cast<f64>(fval_177));
        f32 fval_179 = static_cast<f32>(static_cast<f64>(fval_162) * static_cast<f64>(fval_165));
        f32 fval_180 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_175), static_cast<f64>(fval_171), static_cast<f64>(fval_178)));
        f32 fval_181 = (-(fval_179));
        f32 fval_182 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_176), static_cast<f64>(fval_162), -(static_cast<f64>(fval_180))));
        f32 fval_183 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_169), static_cast<f64>(fval_163), -(static_cast<f64>(fval_181))));
        f32 fval_184 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_175), static_cast<f64>(fval_177), -(static_cast<f64>(fval_173))));
        f32 fval_185 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_171), static_cast<f64>(mfv_40), -(static_cast<f64>(fval_183))));
        f32 fval_186 = static_cast<f32>(static_cast<f64>(fval_175) * static_cast<f64>(fval_169));
        f32 fval_187 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_176), static_cast<f64>(fval_169), static_cast<f64>(fval_184)));
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_170);
        f32 fval_188 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_170), static_cast<f64>(fval_162), -(static_cast<f64>(fval_186))));
        detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_175);
        f32 fval_189 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_185), static_cast<f64>(fval_162), -(static_cast<f64>(fval_187))));
        detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_176);
        f32 fval_190 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_176), static_cast<f64>(fval_177), static_cast<f64>(fval_188)));
        detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_185);
        f32 fval_191 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_185), static_cast<f64>(fval_169), -(static_cast<f64>(fval_182))));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_189);
        f32 fval_192 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_185), static_cast<f64>(fval_171), -(static_cast<f64>(fval_190))));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_191);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_192);
        mfv_20 = fval_192;
        mfv_24 = fval_189;
        mfv_25 = fval_191;
    } else {
        f32 fval_193 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_13));
        f32 fval_194 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_195 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_196 = static_cast<f32>(std::fma(static_cast<f64>(0.0f), static_cast<f64>(fval_194),
                                                 -(static_cast<f64>(fval_193))));
        f32 fval_197 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_194));
        f32 fval_198 = static_cast<f32>(std::fma(static_cast<f64>(1.0f), static_cast<f64>(fval_195),
                                                 static_cast<f64>(fval_196)));
        f32 fval_199 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_195));
        f32 fval_200 = static_cast<f32>(static_cast<f64>(fval_198) * static_cast<f64>(0.0f));
        f32 fval_201 = static_cast<f32>(std::fma(static_cast<f64>(0.0f), static_cast<f64>(fval_13),
                                                 -(static_cast<f64>(fval_199))));
        f32 fval_202 = (-(fval_197));
        f32 fval_203 = static_cast<f32>(std::fma(static_cast<f64>(0.0f), static_cast<f64>(fval_195),
                                                 -(static_cast<f64>(fval_197))));
        f32 fval_204 = static_cast<f32>(std::fma(static_cast<f64>(1.0f), static_cast<f64>(fval_194),
                                                 static_cast<f64>(fval_201)));
        f32 fval_205 = static_cast<f32>(static_cast<f64>(fval_198) * static_cast<f64>(1.0f));
        f32 fval_206 = static_cast<f32>(std::fma(static_cast<f64>(fval_204), static_cast<f64>(1.0f),
                                                 -(static_cast<f64>(fval_200))));
        f32 fval_207 = static_cast<f32>(std::fma(static_cast<f64>(fval_204), static_cast<f64>(0.0f),
                                                 static_cast<f64>(fval_205)));
        f32 fval_208 = static_cast<f32>(-std::fma(
            static_cast<f64>(0.0f), static_cast<f64>(fval_195), -(static_cast<f64>(fval_202))));
        f32 fval_209 = static_cast<f32>(static_cast<f64>(fval_204) * static_cast<f64>(0.0f));
        f32 fval_210 = static_cast<f32>(std::fma(static_cast<f64>(1.0f), static_cast<f64>(fval_13),
                                                 static_cast<f64>(fval_203)));
        f32 fval_211 = static_cast<f32>(std::fma(static_cast<f64>(fval_198), static_cast<f64>(0.0f),
                                                 -(static_cast<f64>(fval_209))));
        detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
        f32 fval_212 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_210), static_cast<f64>(0.0f), -(static_cast<f64>(fval_207))));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        f32 fval_213 = static_cast<f32>(std::fma(static_cast<f64>(fval_210), static_cast<f64>(1.0f),
                                                 static_cast<f64>(fval_211)));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        f32 fval_214 = static_cast<f32>(-std::fma(static_cast<f64>(0.0f), static_cast<f64>(fval_13),
                                                  -(static_cast<f64>(fval_208))));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        f32 fval_215 = static_cast<f32>(std::fma(static_cast<f64>(fval_210), static_cast<f64>(0.0f),
                                                 static_cast<f64>(fval_206)));
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_198);
        f32 fval_216 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_214), static_cast<f64>(0.0f), -(static_cast<f64>(fval_212))));
        detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_204);
        f32 fval_217 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_214), static_cast<f64>(0.0f), -(static_cast<f64>(fval_215))));
        detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_210);
        detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_214);
        f32 fval_218 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_214), static_cast<f64>(0.0f), -(static_cast<f64>(fval_213))));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_217);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_216);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_218);
        mfv_20 = fval_218;
        mfv_24 = fval_217;
        mfv_25 = fval_216;
    }
    f32 fval_219 = static_cast<f32>(static_cast<f64>(mfv_25) * static_cast<f64>(mfv_25));
    f32 fval_220 = static_cast<f32>(
        std::fma(static_cast<f64>(mfv_24), static_cast<f64>(mfv_24), static_cast<f64>(fval_219)));
    f32 fval_221 = static_cast<f32>(
        std::fma(static_cast<f64>(mfv_20), static_cast<f64>(mfv_20), static_cast<f64>(fval_220)));
    if (!(!((static_cast<f64>(fval_221) > static_cast<f64>(0.0f))))) {
        f64 dval_226 = (1.0 / std::sqrt(static_cast<f64>(fval_221)));
        f32 fval_227 = static_cast<f32>(dval_226 * dval_226);
        f32 fval_228 = static_cast<f32>(dval_226 * static_cast<f64>(0.5f));
        f32 fval_229 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_227), static_cast<f64>(fval_221), -(static_cast<f64>(3.0f))));
        f32 fval_230 = static_cast<f32>(static_cast<f64>(fval_229) * static_cast<f64>(fval_228));
        f32 fval_231 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 ps0_232 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 ps1_233 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_234 = static_cast<f32>(static_cast<f64>(fval_231) * static_cast<f64>(fval_230));
        f32 ps0_235 = static_cast<f32>(static_cast<f64>(ps0_232) * static_cast<f64>(fval_230));
        f32 ps1_236 = static_cast<f32>(static_cast<f64>(ps1_233) * static_cast<f64>(fval_230));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_234);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, ps0_235);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, ps1_236);
    }
    u32 val_237 = detail::readField<u32>(param_p0, 0x0);
    botw::abi::call<void>(0x02c1b5c4u, val_237, 0x0u);
    botw::abi::call<void>(0x02b63230u, param_p1, detail::addOffset(stack_buf.ptr(), 0x18));
    u32 val_240 = detail::readField<u32>(param_p0, 0x0);
    u32 val_241 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    f32 fval_242 = detail::readField<f32>(detail::globalPtr(val_240), 0x200);
    u32 val_243 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_242);
    f32 fval_244 = detail::readField<f32>(detail::globalPtr(val_240), 0x210);
    u32 val_245 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_244);
    f32 fval_246 = detail::readField<f32>(detail::globalPtr(val_240), 0x220);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_241);
    f32 fval_247 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_243);
    detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_246);
    u32 val_248 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    f32 fval_249 = static_cast<f32>(static_cast<f64>(fval_247) * static_cast<f64>(fval_247));
    f32 fval_250 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_245);
    f32 fval_251 = static_cast<f32>(std::fma(static_cast<f64>(fval_250), static_cast<f64>(fval_250),
                                             static_cast<f64>(fval_249)));
    u32 val_252 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_248);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_252);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 0.0f);
    if (!(!((static_cast<f64>(fval_251) > static_cast<f64>(0.0f))))) {
        f64 dval_255 = (1.0 / std::sqrt(static_cast<f64>(fval_251)));
        f32 fval_256 = static_cast<f32>(dval_255 * dval_255);
        f32 fval_257 = static_cast<f32>(dval_255 * static_cast<f64>(0.5f));
        f32 fval_258 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_256), static_cast<f64>(fval_251), -(static_cast<f64>(3.0f))));
        f32 fval_259 = static_cast<f32>(static_cast<f64>(fval_258) * static_cast<f64>(fval_257));
        f32 fval_260 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 ps0_261 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 ps1_262 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_263 = static_cast<f32>(static_cast<f64>(fval_260) * static_cast<f64>(fval_259));
        f32 ps0_264 = static_cast<f32>(static_cast<f64>(ps0_261) * static_cast<f64>(fval_259));
        f32 ps1_265 = static_cast<f32>(static_cast<f64>(ps1_262) * static_cast<f64>(fval_259));
        detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_263);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, ps0_264);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, ps1_265);
    }
    botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x74));
    f32 ps0_267 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    f32 ps1_268 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 ps0_269 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 ps1_270 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 ps0_271 = static_cast<f32>(static_cast<f64>(ps0_267) * static_cast<f64>(ps0_269));
    f32 ps1_272 = static_cast<f32>(static_cast<f64>(ps1_268) * static_cast<f64>(ps1_270));
    f32 fval_273 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 ps0_274 = static_cast<f32>(static_cast<f64>(ps0_271) + static_cast<f64>(ps1_272));
    f32 fval_276 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_277 = static_cast<f32>(std::fma(static_cast<f64>(fval_276), static_cast<f64>(fval_273),
                                             static_cast<f64>(ps0_274)));
    f32 fval_278 = static_cast<f32>(static_cast<f64>(fval_277) + static_cast<f64>(1.0f));
    f32 mfv_287 = 0.0f;
    f32 mfv_288 = 0.0f;
    f32 mfv_289 = 0.0f;
    if (static_cast<f64>(fval_278) > static_cast<f64>(1.1920929e-06f)) {
        f32 fres_304 = botw::abi::call<f32>(0x04210d48u, 0.34906584f);
        f32 mfv_305 = 0.0f;
        f32 mfv_307 = 0.0f;
        f32 mfv_308 = 0.0f;
        f32 mfv_309 = 0.0f;
        if (!((static_cast<f64>(fres_304) > static_cast<f64>(fval_277)))) {
            f32 fval_317 =
                static_cast<f32>(static_cast<f64>(fval_278) + static_cast<f64>(fval_278));
            f32 mfv_318 = 0.0f;
            f32 mfv_319 = 0.0f;
            f32 mfv_320 = 0.0f;
            if (static_cast<f64>(fval_317) > static_cast<f64>(0.0f)) {
                f64 dval_321 = (1.0 / std::sqrt(static_cast<f64>(fval_317)));
                f32 fval_322 = static_cast<f32>(dval_321 * dval_321);
                f32 fval_323 = static_cast<f32>(dval_321 * static_cast<f64>(0.5f));
                f32 fval_324 = static_cast<f32>(-std::fma(static_cast<f64>(fval_322),
                                                          static_cast<f64>(fval_317),
                                                          -(static_cast<f64>(3.0f))));
                f32 fval_325 =
                    static_cast<f32>(static_cast<f64>(fval_324) * static_cast<f64>(fval_323));
                f32 ps0_326 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                f32 ps1_327 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                f32 ps0_328 =
                    static_cast<f32>(static_cast<f64>(ps0_326) * static_cast<f64>(fval_325));
                f32 ps1_329 =
                    static_cast<f32>(static_cast<f64>(ps1_327) * static_cast<f64>(fval_325));
                f32 fval_330 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_328);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_329);
                mfv_318 = fval_330;
                mfv_319 = fval_325;
                mfv_320 = fval_325;
            } else {
                f32 ps0_331 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                f32 ps1_332 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                f32 fval_333 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                f32 ps0_334 = static_cast<f32>(static_cast<f64>(ps0_331) * static_cast<f64>(0.0f));
                f32 ps1_335 = static_cast<f32>(static_cast<f64>(ps1_332) * static_cast<f64>(0.0f));
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_334);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_335);
                mfv_318 = fval_333;
                mfv_319 = 0.0f;
                mfv_320 = 0.0f;
            }
            f32 fval_336 = static_cast<f32>(static_cast<f64>(mfv_318) * static_cast<f64>(mfv_319));
            f32 fval_337 = static_cast<f32>(static_cast<f64>(fval_317) * static_cast<f64>(mfv_320));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_336);
            f32 fval_338 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 fval_339 = static_cast<f32>(static_cast<f64>(fval_337) * static_cast<f64>(0.5f));
            f32 fval_340 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_339);
            mfv_305 = fval_340;
            mfv_307 = fval_336;
            mfv_308 = fval_338;
            mfv_309 = fval_339;
        } else {
            f32 fval_341 = static_cast<f32>(static_cast<f64>(fres_304) + static_cast<f64>(1.0f));
            f32 fval_342 =
                static_cast<f32>(static_cast<f64>(fval_341) + static_cast<f64>(fval_341));
            f32 mfv_343 = 0.0f;
            f32 mfv_345 = 0.0f;
            f32 mfv_346 = 0.0f;
            f32 mfv_347 = 0.0f;
            if (static_cast<f64>(fval_342) > static_cast<f64>(0.0f)) {
                f64 dval_355 = (1.0 / std::sqrt(static_cast<f64>(fval_342)));
                f32 fval_356 = static_cast<f32>(dval_355 * dval_355);
                f32 fval_357 = static_cast<f32>(dval_355 * static_cast<f64>(0.5f));
                f32 fval_358 = static_cast<f32>(-std::fma(static_cast<f64>(fval_356),
                                                          static_cast<f64>(fval_342),
                                                          -(static_cast<f64>(3.0f))));
                f32 fval_359 =
                    static_cast<f32>(static_cast<f64>(fval_358) * static_cast<f64>(fval_357));
                f32 fres_360 = botw::abi::call<f32>(0x04210514u, 0.34906584f);
                f32 fval_361 = static_cast<f32>(-std::fma(static_cast<f64>(fval_277),
                                                          static_cast<f64>(fval_277),
                                                          -(static_cast<f64>(1.0f))));
                f32 mfv_362 = 0.0f;
                f32 mfv_363 = 0.0f;
                f32 mfv_364 = 0.0f;
                f32 mfv_365 = 0.0f;
                if (static_cast<f64>(fval_361) > static_cast<f64>(0.0f)) {
                    f32 fval_366 = static_cast<f32>(-std::fma(static_cast<f64>(fval_277),
                                                              static_cast<f64>(fval_277),
                                                              -(static_cast<f64>(1.0f))));
                    f64 dval_367 = (1.0 / std::sqrt(static_cast<f64>(fval_366)));
                    f32 fval_368 = static_cast<f32>(dval_367 * dval_367);
                    f32 fval_369 = static_cast<f32>(dval_367 * static_cast<f64>(0.5f));
                    f32 fval_370 = static_cast<f32>(-std::fma(static_cast<f64>(fval_368),
                                                              static_cast<f64>(fval_366),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_371 =
                        static_cast<f32>(static_cast<f64>(fval_370) * static_cast<f64>(fval_369));
                    f32 fval_372 =
                        static_cast<f32>(static_cast<f64>(fres_360) * static_cast<f64>(fval_371));
                    f32 fval_373 =
                        static_cast<f32>(static_cast<f64>(fval_359) * static_cast<f64>(fval_372));
                    f32 fval_374 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                    f32 fval_375 =
                        static_cast<f32>(static_cast<f64>(fval_374) * static_cast<f64>(fval_373));
                    f32 ps0_376 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                    f32 ps1_377 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                    f32 fval_378 =
                        static_cast<f32>(static_cast<f64>(fval_342) * static_cast<f64>(fval_359));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_375);
                    f32 ps0_379 =
                        static_cast<f32>(static_cast<f64>(ps0_376) * static_cast<f64>(fval_373));
                    f32 ps1_380 =
                        static_cast<f32>(static_cast<f64>(ps1_377) * static_cast<f64>(fval_373));
                    f32 fval_381 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                    f32 fval_382 =
                        static_cast<f32>(static_cast<f64>(fval_378) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_379);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_380);
                    f32 fval_383 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_382);
                    mfv_362 = fval_383;
                    mfv_363 = fval_375;
                    mfv_364 = fval_381;
                    mfv_365 = fval_382;
                } else {
                    f32 fval_384 =
                        static_cast<f32>(static_cast<f64>(fres_360) * static_cast<f64>(0.0f));
                    f32 fval_385 =
                        static_cast<f32>(static_cast<f64>(fval_359) * static_cast<f64>(fval_384));
                    f32 fval_386 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                    f32 fval_387 =
                        static_cast<f32>(static_cast<f64>(fval_386) * static_cast<f64>(fval_385));
                    f32 ps0_388 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                    f32 ps1_389 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                    f32 fval_390 =
                        static_cast<f32>(static_cast<f64>(fval_342) * static_cast<f64>(fval_359));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_387);
                    f32 ps0_391 =
                        static_cast<f32>(static_cast<f64>(ps0_388) * static_cast<f64>(fval_385));
                    f32 ps1_392 =
                        static_cast<f32>(static_cast<f64>(ps1_389) * static_cast<f64>(fval_385));
                    f32 fval_393 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                    f32 fval_394 =
                        static_cast<f32>(static_cast<f64>(fval_390) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_391);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_392);
                    f32 fval_395 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_394);
                    mfv_362 = fval_395;
                    mfv_363 = fval_387;
                    mfv_364 = fval_393;
                    mfv_365 = fval_394;
                }
                mfv_343 = mfv_362;
                mfv_345 = mfv_363;
                mfv_346 = mfv_364;
                mfv_347 = mfv_365;
            } else {
                f32 fres_396 = botw::abi::call<f32>(0x04210514u, 0.34906584f);
                f32 fval_397 = static_cast<f32>(-std::fma(static_cast<f64>(fval_277),
                                                          static_cast<f64>(fval_277),
                                                          -(static_cast<f64>(1.0f))));
                f32 mfv_398 = 0.0f;
                f32 mfv_399 = 0.0f;
                f32 mfv_400 = 0.0f;
                f32 mfv_401 = 0.0f;
                if (!((static_cast<f64>(fval_397) > static_cast<f64>(0.0f)))) {
                    f32 fval_402 =
                        static_cast<f32>(static_cast<f64>(fres_396) * static_cast<f64>(0.0f));
                    f32 fval_403 =
                        static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_402));
                    f32 fval_404 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                    f32 fval_405 =
                        static_cast<f32>(static_cast<f64>(fval_404) * static_cast<f64>(fval_403));
                    f32 ps0_406 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                    f32 ps1_407 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                    f32 fval_408 =
                        static_cast<f32>(static_cast<f64>(fval_342) * static_cast<f64>(0.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_405);
                    f32 ps0_409 =
                        static_cast<f32>(static_cast<f64>(ps0_406) * static_cast<f64>(fval_403));
                    f32 ps1_410 =
                        static_cast<f32>(static_cast<f64>(ps1_407) * static_cast<f64>(fval_403));
                    f32 fval_411 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                    f32 fval_412 =
                        static_cast<f32>(static_cast<f64>(fval_408) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_409);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_410);
                    f32 fval_413 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_412);
                    mfv_398 = fval_413;
                    mfv_399 = fval_405;
                    mfv_400 = fval_411;
                    mfv_401 = fval_412;
                } else {
                    f32 fval_414 = static_cast<f32>(-std::fma(static_cast<f64>(fval_277),
                                                              static_cast<f64>(fval_277),
                                                              -(static_cast<f64>(1.0f))));
                    f64 dval_415 = (1.0 / std::sqrt(static_cast<f64>(fval_414)));
                    f32 fval_416 = static_cast<f32>(dval_415 * dval_415);
                    f32 fval_417 = static_cast<f32>(dval_415 * static_cast<f64>(0.5f));
                    f32 fval_418 = static_cast<f32>(-std::fma(static_cast<f64>(fval_416),
                                                              static_cast<f64>(fval_414),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_419 =
                        static_cast<f32>(static_cast<f64>(fval_418) * static_cast<f64>(fval_417));
                    f32 fval_420 =
                        static_cast<f32>(static_cast<f64>(fres_396) * static_cast<f64>(fval_419));
                    f32 fval_421 =
                        static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_420));
                    f32 fval_422 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                    f32 fval_423 =
                        static_cast<f32>(static_cast<f64>(fval_422) * static_cast<f64>(fval_421));
                    f32 ps0_424 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                    f32 ps1_425 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                    f32 fval_426 =
                        static_cast<f32>(static_cast<f64>(fval_342) * static_cast<f64>(0.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_423);
                    f32 ps0_427 =
                        static_cast<f32>(static_cast<f64>(ps0_424) * static_cast<f64>(fval_421));
                    f32 ps1_428 =
                        static_cast<f32>(static_cast<f64>(ps1_425) * static_cast<f64>(fval_421));
                    f32 fval_429 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                    f32 fval_430 =
                        static_cast<f32>(static_cast<f64>(fval_426) * static_cast<f64>(0.5f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_427);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_428);
                    f32 fval_431 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_430);
                    mfv_398 = fval_431;
                    mfv_399 = fval_423;
                    mfv_400 = fval_429;
                    mfv_401 = fval_430;
                }
                mfv_343 = mfv_398;
                mfv_345 = mfv_399;
                mfv_346 = mfv_400;
                mfv_347 = mfv_401;
            }
            mfv_305 = mfv_343;
            mfv_307 = mfv_345;
            mfv_308 = mfv_346;
            mfv_309 = mfv_347;
        }
        f32 fval_432 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_433 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_434 = static_cast<f32>(static_cast<f64>(fval_432) * static_cast<f64>(mfv_308));
        f32 fval_435 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_436 = static_cast<f32>(static_cast<f64>(mfv_307) * static_cast<f64>(fval_433));
        f32 fval_437 = static_cast<f32>(static_cast<f64>(fval_432) * static_cast<f64>(fval_435));
        f32 fval_438 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_305), static_cast<f64>(mfv_308), -(static_cast<f64>(fval_436))));
        f32 fval_439 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_440 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_307), static_cast<f64>(fval_435), -(static_cast<f64>(fval_434))));
        f32 fval_441 = static_cast<f32>(static_cast<f64>(fval_439) * static_cast<f64>(fval_435));
        f32 fval_442 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_309), static_cast<f64>(fval_433), static_cast<f64>(fval_440)));
        f32 fval_443 = (-(fval_437));
        f32 fval_444 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_445 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_432), static_cast<f64>(fval_433), -(static_cast<f64>(fval_441))));
        f32 fval_446 = static_cast<f32>(static_cast<f64>(fval_442) * static_cast<f64>(fval_444));
        f32 fval_447 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_309), static_cast<f64>(fval_435), static_cast<f64>(fval_438)));
        f32 fval_448 = static_cast<f32>(std::fma(
            static_cast<f64>(mfv_309), static_cast<f64>(mfv_308), static_cast<f64>(fval_445)));
        f32 fval_449 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_450 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_439), static_cast<f64>(fval_433), -(static_cast<f64>(fval_443))));
        f32 fval_451 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_447), static_cast<f64>(fval_449), -(static_cast<f64>(fval_446))));
        f32 fval_452 = static_cast<f32>(static_cast<f64>(fval_442) * static_cast<f64>(fval_449));
        f32 fval_453 = static_cast<f32>(static_cast<f64>(fval_447) * static_cast<f64>(fval_439));
        f32 fval_454 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_447), static_cast<f64>(fval_444), static_cast<f64>(fval_452)));
        f32 fval_455 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_448), static_cast<f64>(fval_439), static_cast<f64>(fval_451)));
        f32 fval_456 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_444), static_cast<f64>(mfv_308), -(static_cast<f64>(fval_450))));
        f32 fval_457 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_448), static_cast<f64>(fval_432), -(static_cast<f64>(fval_454))));
        detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_447);
        f32 fval_458 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_442), static_cast<f64>(fval_432), -(static_cast<f64>(fval_453))));
        detail::writeField<f32>(stack_buf.ptr(), 0x5c, fval_442);
        f32 fval_459 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_456), static_cast<f64>(fval_439), -(static_cast<f64>(fval_457))));
        detail::writeField<f32>(stack_buf.ptr(), 0x60, fval_448);
        f32 fval_460 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_448), static_cast<f64>(fval_449), static_cast<f64>(fval_458)));
        detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_456);
        f32 fval_461 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_456), static_cast<f64>(fval_432), -(static_cast<f64>(fval_455))));
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_459);
        f32 fval_462 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_456), static_cast<f64>(fval_444), -(static_cast<f64>(fval_460))));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_461);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_462);
        mfv_287 = fval_461;
        mfv_288 = fval_462;
        mfv_289 = fval_459;
    } else {
        f32 fval_463 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_464 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_276));
        f32 fval_465 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_463));
        f32 fval_466 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_467 = static_cast<f32>(std::fma(static_cast<f64>(0.0f), static_cast<f64>(fval_463),
                                                 -(static_cast<f64>(fval_464))));
        f32 fval_468 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_466));
        f32 fval_469 = static_cast<f32>(std::fma(static_cast<f64>(1.0f), static_cast<f64>(fval_466),
                                                 static_cast<f64>(fval_467)));
        f32 fval_470 = static_cast<f32>(std::fma(static_cast<f64>(0.0f), static_cast<f64>(fval_276),
                                                 -(static_cast<f64>(fval_468))));
        f32 fval_471 = static_cast<f32>(std::fma(static_cast<f64>(0.0f), static_cast<f64>(fval_466),
                                                 -(static_cast<f64>(fval_465))));
        f32 fval_472 = (-(fval_465));
        f32 fval_473 = static_cast<f32>(std::fma(static_cast<f64>(1.0f), static_cast<f64>(fval_463),
                                                 static_cast<f64>(fval_470)));
        f32 fval_474 = static_cast<f32>(std::fma(static_cast<f64>(1.0f), static_cast<f64>(fval_276),
                                                 static_cast<f64>(fval_471)));
        f32 fval_475 = static_cast<f32>(-std::fma(
            static_cast<f64>(0.0f), static_cast<f64>(fval_466), -(static_cast<f64>(fval_472))));
        f32 fval_476 = static_cast<f32>(static_cast<f64>(fval_473) * static_cast<f64>(0.0f));
        f32 fval_477 = static_cast<f32>(static_cast<f64>(fval_469) * static_cast<f64>(1.0f));
        f32 fval_478 = static_cast<f32>(static_cast<f64>(fval_469) * static_cast<f64>(0.0f));
        f32 fval_479 = static_cast<f32>(std::fma(static_cast<f64>(fval_473), static_cast<f64>(0.0f),
                                                 static_cast<f64>(fval_477)));
        f32 fval_480 = static_cast<f32>(std::fma(static_cast<f64>(fval_473), static_cast<f64>(1.0f),
                                                 -(static_cast<f64>(fval_478))));
        f32 fval_481 = static_cast<f32>(std::fma(static_cast<f64>(fval_469), static_cast<f64>(0.0f),
                                                 -(static_cast<f64>(fval_476))));
        detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
        f32 fval_482 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_474), static_cast<f64>(0.0f), -(static_cast<f64>(fval_479))));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        f32 fval_483 = static_cast<f32>(std::fma(static_cast<f64>(fval_474), static_cast<f64>(0.0f),
                                                 static_cast<f64>(fval_480)));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        f32 fval_484 = static_cast<f32>(-std::fma(
            static_cast<f64>(0.0f), static_cast<f64>(fval_276), -(static_cast<f64>(fval_475))));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        f32 fval_485 = static_cast<f32>(std::fma(static_cast<f64>(fval_474), static_cast<f64>(1.0f),
                                                 static_cast<f64>(fval_481)));
        detail::writeField<f32>(stack_buf.ptr(), 0x5c, fval_469);
        f32 fval_486 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_484), static_cast<f64>(0.0f), -(static_cast<f64>(fval_482))));
        detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_473);
        f32 fval_487 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_484), static_cast<f64>(0.0f), -(static_cast<f64>(fval_483))));
        detail::writeField<f32>(stack_buf.ptr(), 0x60, fval_474);
        detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_484);
        f32 fval_488 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_484), static_cast<f64>(0.0f), -(static_cast<f64>(fval_485))));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_487);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_486);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_488);
        mfv_287 = fval_487;
        mfv_288 = fval_488;
        mfv_289 = fval_486;
    }
    f32 fval_489 = static_cast<f32>(static_cast<f64>(mfv_289) * static_cast<f64>(mfv_289));
    f32 fval_490 = static_cast<f32>(
        std::fma(static_cast<f64>(mfv_287), static_cast<f64>(mfv_287), static_cast<f64>(fval_489)));
    f32 fval_491 = static_cast<f32>(
        std::fma(static_cast<f64>(mfv_288), static_cast<f64>(mfv_288), static_cast<f64>(fval_490)));
    if (!(!((static_cast<f64>(fval_491) > static_cast<f64>(0.0f))))) {
        f64 dval_496 = (1.0 / std::sqrt(static_cast<f64>(fval_491)));
        f32 fval_497 = static_cast<f32>(dval_496 * dval_496);
        f32 fval_498 = static_cast<f32>(dval_496 * static_cast<f64>(0.5f));
        f32 fval_499 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_497), static_cast<f64>(fval_491), -(static_cast<f64>(3.0f))));
        f32 fval_500 = static_cast<f32>(static_cast<f64>(fval_499) * static_cast<f64>(fval_498));
        f32 fval_501 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 ps0_502 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 ps1_503 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_504 = static_cast<f32>(static_cast<f64>(fval_501) * static_cast<f64>(fval_500));
        f32 ps0_505 = static_cast<f32>(static_cast<f64>(ps0_502) * static_cast<f64>(fval_500));
        f32 ps1_506 = static_cast<f32>(static_cast<f64>(ps1_503) * static_cast<f64>(fval_500));
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_504);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, ps0_505);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, ps1_506);
    }
    botw::abi::call<void>(0x0344b2bcu, param_p1, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_508 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_508), 0x12c);
    f32 fval_510 = detail::readField<f32>(param_p0, 0xac);
    detail::vcallAt<void>(param_p0, 0xc, 0x12c, param_p1, fval_510);
    u32 val_512 = detail::readField<u32>(param_p0, 0x0);
    u32 res_513 = botw::abi::call<u32>(0x02c1b5c4u, val_512, 0x0u);
    u32 mval_514 = res_513;
    if (!(!((static_cast<s32>(res_513) == 0)))) {
        u32 res_515 = botw::abi::call<u32>(0x02c1b6c0u, val_512, 0x0u);
        mval_514 = res_515;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_514);
}
BOTW_EXPORT(0x0222d9d4, &action_helper_0222d9d4);

} // namespace uking::action
