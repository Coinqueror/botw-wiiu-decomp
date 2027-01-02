"""Synthetic trace cases for PlayerSideStep, PlayerHangWallCatch, PlayerStepMove, and PlayerDiveMove."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

SIDE_STEP_ENTER = 0x02CD0398
SIDE_STEP_CALC = 0x02CD0AB0
HANG_WALL_CALC = 0x02C95AA8
STEP_MOVE_CALC = 0x02CDD154
DIVE_MOVE_CALC = 0x02C85DE4

ACTION = 0x88001000
PLAYER = 0x88002000
INPUT = 0x88003000
PHYS = 0x88003800
PHYS_SUB = 0x88003C00
ANIM = 0x88004000
FILTER = 0x88004400
LIST = 0x88004800
ENTRIES = 0x88004C00
ENTRY_A = 0x88005000
ENTRY_B = 0x88005080
ENTRY_C = 0x88005100
ENTRY_D = 0x88005180
BODY_A = 0x88005400
BODY_B = 0x88005480
BODY_C = 0x88005500
PARAMS = 0x88005800
TARGET = 0x88005C00
STR_BUF = 0x88006000
STR_DATA = 0x88006100
STR_BUF_2 = 0x88006200
STR_DATA_2 = 0x88006300
PLAYER_VTABLE = 0x88007000
ACTION_VTABLE = 0x88007800
QUERY_VTABLE = 0x88007C00
STR_VTABLE = 0x88008000
LOCK_MGR = 0x88008400
TARGET_MTX = 0x88008800
SUB_OBJ = 0x88008C00
SUB_VTABLE = 0x88008E00

SAFE_STRING_VTBL = 0x10263910
ANGLE_SCALE_ADDR = 0x1058039C
ANGLE_MASK_ADDR = 0x1031C9F4
ZERO_VEC_ADDR = 0x10549DD0
LOCK_MGR_GLOBAL = 0x1046CE48


def _words(addr, *vals):
    return TraceMemPatch(addr, struct.pack(f">{len(vals)}I", *vals))


def _floats(addr, *vals):
    return TraceMemPatch(addr, struct.pack(f">{len(vals)}f", *vals))


def _bytes(addr, data):
    return TraceMemPatch(addr, data)


def _side_step_enter_cases(linked):
    params = [
        _floats(PARAMS + 0x00, 4.0),  # SpeedF
        _floats(PARAMS + 0x04, 2.5),  # Height
        _floats(PARAMS + 0x08, 6.0),  # FSpeedF
        _floats(PARAMS + 0x0C, 3.0),  # FHeight
        _floats(PARAMS + 0x10, 1.5),  # UHeight
        _floats(PARAMS + 0x14, 0.5),  # NoDamageTime
        _floats(PARAMS + 0x18, 0.25),  # JustAvoidTime
        _floats(PARAMS + 0x1C, 1.25),  # ForceSlowTime
        _floats(PARAMS + 0x20, 0.75),  # MySlowStartFrame
    ]
    action_base = [
        _words(
            ACTION,
            PLAYER,
            0,
            0,
            ACTION_VTABLE,
            0,
            PARAMS + 0x00,
            PARAMS + 0x04,
            PARAMS + 0x08,
            PARAMS + 0x0C,
            PARAMS + 0x10,
            PARAMS + 0x14,
            PARAMS + 0x18,
            PARAMS + 0x1C,
            PARAMS + 0x20,
        ),
    ]
    globals_patch = [
        _floats(ANGLE_SCALE_ADDR, 0.001),
        _words(ANGLE_MASK_ADDR, 0xFFFFFFFF),
        _words(STR_VTABLE + 0x1C, 0x04F0001C),
        _words(PLAYER_VTABLE + 0x63C, 0x04F0063C),
        _words(SAFE_STRING_VTBL + 0x1C, 0x04F0001C),
    ]

    scenarios = [
        # (mode, phys, saved_flag, val_1ac4, flag_840, flag_901, stick_x, stick_y, da1f18, cur_anim)
        (0, 0, 0, 0.0, 0x0, 0, 0.0, 0.0, 0, b"Wait\x00"),
        (0, PHYS, 0, 0.0, 0x0, 0, 0.0, 0.0, 1, b"HorseCall\x00"),
        (0, PHYS, 0, 0.25, 0x100, 1, 0.6, 0.8, 0, b"CallComeon\x00"),
        (0, PHYS, 1, 0.0, 0x100, 0, 1.0, 0.0, 1, b"CallStay\x00"),
        (2, PHYS, 0, 0.0, 0x100, 1, 0.0, 1.0, 0, b"Run\x00"),
        (3, PHYS, 0, 0.0, 0x0, 1, -0.5, 0.5, 1, b"Idle\x00"),
        (1, PHYS, 0, 0.0, 0x100, 1, 0.25, -0.75, 0, b"Step\x00"),
    ]

    for (
        mode,
        phys,
        saved_flag,
        val_1ac4,
        flag_840,
        flag_901,
        stick_x,
        stick_y,
        da1f18,
        cur_anim,
    ) in scenarios:
        # Set bit 23 in mFlags8e4 so calcPlayerMoveSpeedScale returns 1.0f cleanly when linked.
        flag_8e4 = 0x00800000 | (0x2 if saved_flag else 0)
        patches = (
            action_base
            + params
            + globals_patch
            + [
                _words(PLAYER + 0xE8, PLAYER_VTABLE),
                _words(PLAYER + 0xFC, 0),
                _words(PLAYER + 0x394, ANIM),
                _words(PLAYER + 0x4FC, 0),
                _words(PLAYER + 0x83C, 0x300),
                _words(PLAYER + 0x840, flag_840),
                _words(PLAYER + 0x854, 0),
                _words(PLAYER + 0x8DC, 0),
                _words(PLAYER + 0x8E0, 0),
                _words(PLAYER + 0x8E4, flag_8e4),
                _bytes(PLAYER + 0x901, bytes([flag_901])),
                _bytes(PLAYER + 0x90C, bytes([mode])),
                _words(PLAYER + 0x1298, INPUT),
                _words(PLAYER + 0x12EC, 0x10000000),
                _floats(PLAYER + 0x1AC4, val_1ac4),
                _floats(INPUT + 0x11C, stick_x, stick_y),
                _words(STR_BUF, STR_DATA, STR_VTABLE),
                _bytes(STR_DATA, cur_anim),
            ]
        )

        calls = []
        if not linked:
            calls.append(TraceCallMock(0x02C64378, 0))
        else:
            calls.append(TraceCallMock(0x02D5A5A4, 0))
        calls.extend(
            [
                TraceCallMock(0x02DA1F18, da1f18),
                TraceCallMock(
                    0x02D5A5D8,
                    0,
                    out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", 0x20000000))],
                ),
                TraceCallMock(0x037966A8, phys),
            ]
        )
        if phys:
            calls.append(TraceCallMock(0x0344A3E8, 0))
            if not linked:
                calls.append(TraceCallMock(0x02D5FE98, ret_f1=1.5))
                calls.append(TraceCallMock(0x0344E840, 0))
        calls.extend(
            [
                TraceCallMock(0x037CD5AC, 45),
                TraceCallMock(0x03713060, 0),
                TraceCallMock(0x037130A8, 0),
                TraceCallMock(0x02D4AD40, 0),
            ]
        )
        matched = False
        for target_name in (b"HorseCall\x00", b"CallComeon\x00", b"CallStay\x00"):
            calls.append(TraceCallMock(0x0370E458, STR_BUF))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            if cur_anim == target_name:
                matched = True
                break
        if matched:
            if not linked:
                calls.append(TraceCallMock(0x02D4B3D4, 0))
            else:
                calls.append(TraceCallMock(0x03712D8C, 0))

        yield TraceCase(
            SIDE_STEP_ENTER,
            [ACTION, 0],
            mem_patches=patches,
            calls=calls,
        )


def _side_step_calc_cases(linked):
    def make_case(
        timer_12fc,
        timer_179c,
        lock_on,
        pos_x,
        pos_y,
        pos_z,
        tx,
        tz,
        height_1b80,
        actor_name,
        target_name,
        flag_83c,
    ):
        patches = [
            _words(ACTION, PLAYER, 0, 0, ACTION_VTABLE),
            _words(LOCK_MGR_GLOBAL, LOCK_MGR),
            _words(ANGLE_MASK_ADDR, 0xFFFFFFFF),
            _words(ZERO_VEC_ADDR, 0, 0, 0),
            _words(PLAYER + 0xE8, PLAYER_VTABLE),
            _words(PLAYER_VTABLE + 0x3FC, 0x04F303FC),
            _words(PLAYER_VTABLE + 0x594, 0x04F30594),
            _words(PLAYER_VTABLE + 0x59C, 0x04F3059C),
            _words(PLAYER_VTABLE + 0x654, 0x04F30654),
            _words(SUB_OBJ + 0x1C, SUB_VTABLE),
            _words(SUB_VTABLE + 0x0C, 0x04F4000C),
            _words(PLAYER + 0x83C, flag_83c),
            _words(PLAYER + 0x840, 0),
            _words(PLAYER + 0x848, 0),
            _words(PLAYER + 0x850, 0),
            _bytes(PLAYER + 0x900, bytes([lock_on, 0])),
            _words(PLAYER + 0x91C, STR_DATA, STR_VTABLE),
            _bytes(STR_DATA, actor_name),
            _words(STR_BUF_2, STR_DATA_2, STR_VTABLE),
            _words(0x10523770, STR_DATA_2, STR_VTABLE),
            _bytes(STR_DATA_2, target_name),
            _words(STR_VTABLE + 0x1C, 0x04F0001C),
            _words(PLAYER + 0x1298, INPUT),
            _bytes(PLAYER + 0x12A8, bytes([lock_on, 0])),
            _words(PLAYER + 0x12EC, 0),
            _floats(PLAYER + 0x1238, pos_x, pos_y, pos_z),
            _floats(PLAYER + 0x12FC, timer_12fc),
            _floats(PLAYER + 0x179C, timer_179c),
            _floats(PLAYER + 0x1B80, height_1b80),
            _floats(TARGET_MTX + 0x0C, tx),
            _floats(TARGET_MTX + 0x1C, 0.0),
            _floats(TARGET_MTX + 0x2C, tz),
        ]
        calls = []
        if timer_12fc > 1.1920928955078125e-07:
            calls.append(TraceCallMock(0x037924B4, 0))
        if not (timer_179c > 0.0):
            calls.append(TraceCallMock(0x02D88658, 0))
        if lock_on:
            calls.append(TraceCallMock(0x031726FC, 0))
            calls.append(TraceCallMock(0x031727E4, 1))
            if not linked:
                calls.append(TraceCallMock(0x030E3A9C, TARGET_MTX))
            else:
                # getActorSubPtrA_030e3a9c reads from the target ref stack local.
                calls.append(TraceCallMock(0x030E3A9C, TARGET_MTX))
            calls.append(TraceCallMock(0x04210E90, ret_f1=1.0))
            calls.append(TraceCallMock(0x0421184C, 0x10000000))
            if not linked:
                calls.append(TraceCallMock(0x02D66930, 0))
                calls.append(TraceCallMock(0x02D5A5D8, 0))
                calls.append(TraceCallMock(0x031F9D70, 0))
        calls.append(TraceCallMock(0x02DA2328, 0))
        calls.append(TraceCallMock(0x02DE4280, 0))
        calls.append(TraceCallMock(0x02D8A680, 0))
        if pos_y < height_1b80 - 1.0:
            if not linked:
                calls.append(TraceCallMock(0x030EA2E0, 0))
            calls.append(TraceCallMock(0x02D6B514, 0))
            return TraceCase(SIDE_STEP_CALC, [ACTION], mem_patches=patches, calls=calls)
        calls.append(TraceCallMock(0x04F303FC, 0))
        calls.append(TraceCallMock(0x02D33CBC, 0))
        calls.append(TraceCallMock(0x02DA383C, 0))
        calls.append(TraceCallMock(0x02D33CBC, 0))
        if actor_name == target_name:
            calls.append(TraceCallMock(0x04F3059C, 1))
            calls.append(TraceCallMock(0x02D8BA7C, 0))
            if not linked:
                calls.append(TraceCallMock(0x02D331B4, STR_BUF_2))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            if (flag_83c & 0x8) == 0:
                if not linked:
                    calls.append(TraceCallMock(0x030EA2CC, 0))
                return TraceCase(SIDE_STEP_CALC, [ACTION], mem_patches=patches, calls=calls)
            calls.append(TraceCallMock(0x02D8A680, 0))
        else:
            calls.append(TraceCallMock(0x04F3059C, 0))
        calls.append(TraceCallMock(0x02D6B514, 0))
        return TraceCase(SIDE_STEP_CALC, [ACTION], mem_patches=patches, calls=calls)

    if not linked:
        # Case A: timer_12fc=FLT_EPSILON (> vs >=) and pos_y=19.0f == height_1b80-1.0f (< vs <=).
        yield make_case(
            0.0,
            1.0,
            0,
            2.0,
            19.0,
            3.0,
            5.0,
            7.0,
            20.0,
            b"Step\x00",
            b"Wait\x00",
            0x0,
        )
        # Case B: timer_12fc > FLT_EPSILON, pos_y < height_limit -> early fail.
        yield make_case(1.0, 0.0, 0, 0.0, 1.0, 0.0, 0.0, 0.0, 20.0, b"Step\x00", b"Wait\x00", 0x0)
        # Case C: timer_12fc == FLT_EPSILON, matching name with flag_83c bit 3 set (kills :254 and :466).
        yield make_case(
            1.1920928955078125e-07,
            1.0,
            0,
            2.0,
            19.0,
            3.0,
            5.0,
            7.0,
            20.0,
            b"Step\x00",
            b"Step\x00",
            0x8,
        )


def _moving_floor_calc_cases(entry):
    base_globals = [
        _floats(ZERO_VEC_ADDR, 0.0, 0.0, 0.0),
        _words(ACTION, PLAYER, 0, 0, ACTION_VTABLE),
        _words(ACTION_VTABLE + 0x104, 0x04F10104),
        _words(QUERY_VTABLE + 0x1C, 0x04F2001C),
        _words(FILTER + 0x08, LIST),
        _words(FILTER + 0x0C, 0, 0, 0xFFFFFFFF, 0xFFFFFFFF),
        _floats(PLAYER + 0x1238, 1.5, 2.5, 3.5),
    ]

    # Case 1: zero forward vector, word_idx=1 on layer 0, no hit.
    yield TraceCase(
        entry,
        [ACTION],
        mem_patches=base_globals
        + [
            _floats(PLAYER + 0x1570, 0.0),
            _floats(PLAYER + 0x1580, 0.0),
            _floats(PLAYER + 0x1590, 0.0),
        ],
        calls=[
            TraceCallMock(
                0x034D1B60,
                0,
                out_writes=[
                    TraceOutWrite(0, 0, 0x04, struct.pack(">I", FILTER)),
                    TraceOutWrite(0, 0, 0x3C, struct.pack(">I", QUERY_VTABLE)),
                ],
            ),
            TraceCallMock(0x0332EC0C, 1),
            TraceCallMock(0x0332EBE4, 1),
            TraceCallMock(0x0332EC0C, 4),
            TraceCallMock(0x0332EBE4, 0),
            TraceCallMock(0x034D0170, 0),
            TraceCallMock(0x04F2001C, 0, out_writes=[TraceOutWrite(0, 0, 0x30, b"\x00")]),
            TraceCallMock(0x02D7AF44, 0),
            TraceCallMock(0x04F10104, 0),
            TraceCallMock(0x034D1DD0, 0),
        ],
    )

    # Case 2: nonzero forward vector, hit with empty iterator.
    yield TraceCase(
        entry,
        [ACTION],
        mem_patches=base_globals
        + [
            _floats(PLAYER + 0x1570, 0.0),
            _floats(PLAYER + 0x1580, 0.0),
            _floats(PLAYER + 0x1590, 2.0),
        ],
        calls=[
            TraceCallMock(
                0x034D1B60,
                0,
                out_writes=[
                    TraceOutWrite(0, 0, 0x04, struct.pack(">I", FILTER)),
                    TraceOutWrite(0, 0, 0x3C, struct.pack(">I", QUERY_VTABLE)),
                ],
            ),
            TraceCallMock(0x0332EC0C, 1),
            TraceCallMock(0x0332EBE4, 0),
            TraceCallMock(0x0332EC0C, 4),
            TraceCallMock(0x0332EBE4, 1),
            TraceCallMock(0x034D0170, 0),
            TraceCallMock(0x04F2001C, 0, out_writes=[TraceOutWrite(0, 0, 0x30, b"\x01")]),
            TraceCallMock(
                0x034CEFAC,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, ENTRIES))],
            ),
            TraceCallMock(
                0x034CF0B4,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">I", ENTRIES))],
            ),
            TraceCallMock(0x02D7AF44, 0),
            TraceCallMock(0x04F10104, 0),
            TraceCallMock(0x034D1DD0, 0),
        ],
    )

    # Case 3+: 4 entries (null, flag-skipped, BODY_B, BODY_C) so found=true vs found=false changes call count.
    scenarios = [
        # (player_pos, fwd_x, fwd_y, fwd_z, vel, body_pos, body_type, expect_found)
        ((1.5, 2.5, 3.5), 0.0, 0.0, 1.0, (3.0, 6.0, -3.0), (1.5, 2.5, 7.5), 2, True),
        ((1.5, 2.5, 3.5), 0.0, 0.0, 1.0, (0.0, 0.0, 3.0), (1.5, 2.5, -1.0), 1, False),
        ((1.5, 2.5, 3.5), 0.6, 0.8, 0.0, (1.0, 2.0, 0.0), (2.5, 1.5, 3.5), 1, False),
        ((1.5, 2.5, 3.5), 0.6, 0.8, 0.0, (1.0, 2.0, 0.0), (2.5, 3.5, 3.5), 2, True),
        # rel_sq underflows to 0.0f so invSqrt only runs on fwd (kills flip_minus in invSqrt).
        ((0.0, 2.5, 3.5), 1.0, 0.0, 0.0, (1.0, 0.0, 0.0), (1e-25, 2.5, 3.5), 2, True),
        # Symmetric: fwd_sq underflows to 0.0f so invSqrt only runs on rel.
        ((1.5, 2.5, 3.5), 1e-25, 0.0, 0.0, (1.0, 0.0, 0.0), (2.5, 2.5, 3.5), 2, True),
    ]
    for ppos, fx, fy, fz, vel, bpos, body_type, expect_found in scenarios:
        entries_mem = [
            _words(ENTRIES, ENTRY_A, ENTRY_B, ENTRY_C, ENTRY_D),
            _words(ENTRY_A + 0x04, 0),
            _bytes(ENTRY_A + 0x44, b"\x00"),
            _words(ENTRY_B + 0x04, BODY_A),
            _bytes(ENTRY_B + 0x44, b"\x01"),
            _words(ENTRY_C + 0x04, BODY_B),
            _bytes(ENTRY_C + 0x44, b"\x00"),
            _words(ENTRY_D + 0x04, BODY_C),
            _bytes(ENTRY_D + 0x44, b"\x00"),
        ]
        end_ptr = ENTRIES + 16
        calls = [
            TraceCallMock(
                0x034D1B60,
                0,
                out_writes=[
                    TraceOutWrite(0, 0, 0x04, struct.pack(">I", FILTER)),
                    TraceOutWrite(0, 0, 0x3C, struct.pack(">I", QUERY_VTABLE)),
                ],
            ),
            TraceCallMock(0x0332EC0C, 1),
            TraceCallMock(0x0332EBE4, 0),
            TraceCallMock(0x0332EC0C, 4),
            TraceCallMock(0x0332EBE4, 1),
            TraceCallMock(0x034D0170, 0),
            TraceCallMock(0x04F2001C, 0, out_writes=[TraceOutWrite(0, 0, 0x30, b"\x01")]),
            TraceCallMock(
                0x034CEFAC,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, end_ptr))],
            ),
            TraceCallMock(
                0x034CF0B4,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">I", end_ptr))],
            ),
            TraceCallMock(
                0x03488AEC,
                0,
                out_writes=[TraceOutWrite(0, 1, 0x00, struct.pack(">fff", *vel))],
            ),
            TraceCallMock(
                0x0348957C,
                0,
                out_writes=[TraceOutWrite(0, 1, 0x00, struct.pack(">fff", *bpos))],
            ),
            TraceCallMock(0x0348609C, body_type),
        ]
        if not expect_found:
            # ENTRY_D has zero velocity so loop finishes cleanly.
            calls.append(
                TraceCallMock(
                    0x03488AEC,
                    0,
                    out_writes=[TraceOutWrite(0, 1, 0x00, struct.pack(">fff", 0.0, 0.0, 0.0))],
                )
            )
        calls.extend(
            [
                TraceCallMock(0x02D7AF44, 0),
                TraceCallMock(0x04F10104, 0),
                TraceCallMock(0x034D1DD0, 0),
            ]
        )
        yield TraceCase(
            entry,
            [ACTION],
            mem_patches=base_globals
            + entries_mem
            + [
                _floats(PLAYER + 0x1238, *ppos),
                _floats(PLAYER + 0x1570, fx),
                _floats(PLAYER + 0x1580, fy),
                _floats(PLAYER + 0x1590, fz),
            ],
            calls=calls,
        )


def _dive_move_calc_cases(linked):
    def make_case(
        state,
        px,
        pz,
        tx,
        tz,
        turn_res=1,
        finish_dist=1.0,
        anim_done=0,
        phys=0,
        mgr=0,
        lst=0,
        entries=None,
        body_types=(),
    ):
        patches = [
            _words(
                ACTION,
                PLAYER,
                0,
                0,
                ACTION_VTABLE,
                0,
                PARAMS + 0x00,
                PARAMS + 0x04,
                TARGET,
                state,
            ),
            _floats(PARAMS + 0x00, 2.0, finish_dist),
            _floats(PLAYER + 0x1238, px, 0.0, pz),
            _floats(PLAYER + 0x12B8, 0.5),
            _floats(PLAYER + 0x1AE4, 4.0, 4.0),
            _words(PLAYER + 0x394, ANIM),
            _floats(TARGET, tx, 0.0, tz),
        ]
        if phys and linked:
            patches.append(_words(PHYS + 0x04, PHYS_SUB))
            patches.append(_words(PHYS_SUB + 0x64, mgr))
        if mgr:
            patches.append(_words(mgr + 0x08, lst))

        calls = []
        if state == 0:
            dx = tx - px
            dz = tz - pz
            if not linked and not (dx == 0.0 and dz == 0.0):
                calls.append(TraceCallMock(0x030AB9A0, 0x10000000))
            calls.append(TraceCallMock(0x02D4DB2C, turn_res))
            if turn_res:
                calls.append(TraceCallMock(0x02D4AD40, 0))
            calls.append(TraceCallMock(0x02D6B514, 0))
        elif state == 1:
            calls.append(TraceCallMock(0x02D7A7D4, 0))
            calls.append(TraceCallMock(0x02D6B514, 0))
            dist_sq = (tx - px) ** 2 + (tz - pz) ** 2
            if not (dist_sq**0.5 > finish_dist):
                if not linked:
                    calls.append(TraceCallMock(0x030EA2CC, 0))
            else:
                calls.append(TraceCallMock(0x0370E3BC, anim_done))
                if anim_done and not linked:
                    calls.append(TraceCallMock(0x030EA2E0, 0))

        calls.append(TraceCallMock(0x037966A8, phys))
        if phys:
            if not linked:
                calls.append(TraceCallMock(0x0344E750, mgr))
            if mgr and lst:
                if entries is None:
                    calls.append(
                        TraceCallMock(
                            0x034CEFAC,
                            0,
                            out_writes=[
                                TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, ENTRIES))
                            ],
                        )
                    )
                else:
                    end_ptr = ENTRIES + 4 * len(entries)
                    patches.append(_words(ENTRIES, *[e[0] for e in entries]))
                    for addr, body, flags in entries:
                        patches.append(_words(addr + 0x04, body))
                        patches.append(_bytes(addr + 0x44, bytes([flags])))
                    calls.append(
                        TraceCallMock(
                            0x034CEFAC,
                            0,
                            out_writes=[
                                TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, end_ptr))
                            ],
                        )
                    )
                    calls.append(
                        TraceCallMock(
                            0x034CEFAC,
                            0,
                            out_writes=[
                                TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, end_ptr))
                            ],
                        )
                    )
                    calls.append(
                        TraceCallMock(
                            0x034CF0B4,
                            0,
                            out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">I", end_ptr))],
                        )
                    )
                    for btype in body_types:
                        if btype == 0:
                            calls.append(TraceCallMock(0x03487148, 0))
                        elif btype == 2:
                            calls.append(TraceCallMock(0x03487148, 2))
                            calls.append(TraceCallMock(0x03487148, 2))
                        else:
                            calls.append(TraceCallMock(0x03487148, btype))
                            calls.append(TraceCallMock(0x03487148, btype))
                            calls.append(TraceCallMock(0x03487148, btype))
                            if btype == 12 and not linked:
                                calls.append(TraceCallMock(0x030EA2E0, 0))

        return TraceCase(DIVE_MOVE_CALC, [ACTION], mem_patches=patches, calls=calls)

    # All 9 quadrants + axis boundary (dx=0, dz=2) of surfaceYaw(dx, dz) in state 0, plus turn_res=0.
    yield make_case(0, 1.0, 1.0, 1.0, 1.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, 0.0, 2.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, 1.0, 2.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, 3.0, 1.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, -1.0, 3.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, -3.0, 1.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, 1.0, -3.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, 3.0, -1.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, -1.0, -3.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, -3.0, -1.0, turn_res=1, phys=0)
    yield make_case(0, 0.0, 0.0, 2.0, 2.0, turn_res=0, phys=0)

    # State 1: non-zero px/pz so dx = target.x - actor.x distinguishes - from +.
    yield make_case(1, 2.0, 1.0, 2.0, 1.0, finish_dist=1.0, phys=0)
    yield make_case(1, 1.0, 0.0, 1.5, 0.0, finish_dist=1.0, phys=PHYS, mgr=0)
    yield make_case(1, 1.0, 0.0, 4.0, 4.0, finish_dist=1.0, anim_done=0, phys=PHYS, mgr=FILTER, lst=0)
    yield make_case(1, 1.0, 0.0, 4.0, 4.0, finish_dist=1.0, anim_done=1, phys=PHYS, mgr=FILTER, lst=LIST)

    # State 2: contact checks (null body, skip flag, types 0, 2, 5, 12).
    yield make_case(
        2,
        0.0,
        0.0,
        0.0,
        0.0,
        phys=PHYS,
        mgr=FILTER,
        lst=LIST,
        entries=[
            (ENTRY_A, 0, 0),
            (ENTRY_B, BODY_A, 1),
            (ENTRY_C, BODY_B, 0),
        ],
        body_types=(12,),
    )
    yield make_case(
        2,
        0.0,
        0.0,
        0.0,
        0.0,
        phys=PHYS,
        mgr=FILTER,
        lst=LIST,
        entries=[(ENTRY_A, BODY_A, 0), (ENTRY_B, BODY_B, 0)],
        body_types=(0, 2),
    )
    yield make_case(
        2,
        0.0,
        0.0,
        0.0,
        0.0,
        phys=PHYS,
        mgr=FILTER,
        lst=LIST,
        entries=[(ENTRY_A, BODY_A, 0)],
        body_types=(5,),
    )


def cases(linked=True):
    yield from _side_step_enter_cases(linked)
    yield from _side_step_calc_cases(linked)
    yield from _moving_floor_calc_cases(HANG_WALL_CALC)
    yield from _moving_floor_calc_cases(STEP_MOVE_CALC)
    yield from _dive_move_calc_cases(linked)
