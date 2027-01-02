"""Player climbing, swimming and ladder transitions with synthetic contacts and input."""

from __future__ import annotations

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

_AI = 0x88000200
_PLAYER = 0x88001000
_CHILD = 0x88004200
_ACTOR = 0x88007000
_MANAGER = 0x88008000
_BODY = 0x8800A000
_VTABLE = 0x8800D000
_INPUT_THRESHOLD = 0.05
_TURN_LIMIT = (1 << 32) // 8
_YAW_STEP = (1 << 32) // 1024


def _word(value):
    return struct.pack(">I", value & 0xFFFFFFFF)


def _floats(*values):
    return struct.pack(f">{len(values)}f", *values)


def _patch(address, data):
    return TraceMemPatch(address, _word(data) if isinstance(data, int) else data)


def _case(entry, calls, patches=()):
    state = [
        _patch(_AI, _PLAYER),
        _patch(_AI + 0xC, _VTABLE),
        _patch(_PLAYER + 0xE8, _VTABLE),
        _patch(_ACTOR + 0xE8, _VTABLE),
        _patch(_CHILD + 0xC, _VTABLE),
        _patch(_PLAYER + 0x25C, _floats(1, 1, 2)),
        _patch(_PLAYER + 0x394, 0x88005000),
        _patch(_PLAYER + 0x1238, _floats(3, 2, -6)),
        _patch(_PLAYER + 0x1298, 0x88004100),
        _patch(_PLAYER + 0x1570, _floats(3)),
        _patch(_PLAYER + 0x1580, _floats(0.125)),
        _patch(_PLAYER + 0x1590, _floats(-4)),
        _patch(_PLAYER + 0x16DC, -1),
        _patch(_PLAYER + 0x1AC4, _floats(6)),
        _patch(_PLAYER + 0x1AFC, _floats(-1)),
        _patch(_PLAYER + 0x1B28, _floats(24)),
        _patch(_PLAYER + 0x1CFC, _floats(2, 3, 4)),
    ]
    for offset in (
        0xC,
        0x1C,
        0x24,
        0x2C,
        0x34,
        0xD4,
        0x2BC,
        0x614,
        0x88C,
        0x994,
        0xA74,
        0xB4C,
    ):
        state.append(_patch(_VTABLE + offset, 0x04220000 + offset))
    return TraceCase(
        entry,
        [_AI],
        mem_patches=[*state, *patches],
        calls=[TraceCallMock(ret_r3=c) if isinstance(c, int) else c for c in calls],
    )


def _ray(material, linked):
    return TraceCallMock(
        0x034CC2CC if linked else 0x02E37EFC,
        out_writes=[
            TraceOutWrite(0, 0, 0x20, bytes([material is not None])),
            TraceOutWrite(0, 0, 0x58, _word((material or 0) << 15)),
        ],
    )


def _cast(material, linked, *, reset=False):
    setup = [0, 0, 0] if reset else [0, 0]
    return [*setup, 0, 0, _ray(material, linked)]


def _vector(x, y, z):
    return TraceCallMock(out_writes=[TraceOutWrite(0, 1, 0, _floats(x, y, z))])


def _approach_on_x(direction):
    return [
        _patch(_PLAYER + 0x25C, _floats(direction, 0, 0)),
        _patch(_PLAYER + 0x1570, _floats(direction)),
        _patch(_PLAYER + 0x1580, _floats(0)),
        _patch(_PLAYER + 0x1590, _floats(0)),
    ]


def _yaw(turn):
    return TraceCallMock(0x02D5A5D8, out_writes=[TraceOutWrite(0, 1, 0, _word(turn))])


def _grab_ladder(linked):
    normals = [(0, 0)]
    for x, z in ((0.5, 1), (1, 0.5)):
        normals.extend((sx * x, sz * z) for sx in (-1, 1) for sz in (-1, 1))
    for x, z in normals:
        for material in (3, 4):
            cast = _cast(material, linked, reset=True)
            cast.extend((_vector(2, 3, 4), _vector(x, 0, z)))
            if not linked and (x or z):
                cast.append(TraceCallMock(0x030AB9A0, 0x10000000))
            yield _case(0x02D024A4, cast)
            yield _case(0x02D2D774, [*cast, 0, 0, 1])
    for surface in (0, 40):
        yield _case(
            0x02D2D774,
            [
                *_cast(4, linked, reset=True),
                _vector(2, 3, 4),
                _vector(0, 0, 0),
                0,
                0,
                0,
            ],
            [_patch(_PLAYER + 0x1AFC, _floats(surface))],
        )


def _context_actions(linked):
    for entry in (0x02D022D4, 0x02D2DBEC):
        swimming = entry == 0x02D2DBEC
        lookup = []
        if swimming:
            lookup = [0, 0, 0, 0] if linked else [0]
            for found in (0, 1):
                special = [0, 0, 0x0180000A, 0] if linked else [0x0180000A]
                yield _case(entry, [*special, found, 0, 1, 0, 0])
        pressed = [*lookup, 0, 1, 0]
        for action in (21, 22, 25, 28):
            yield _case(entry, pressed, [_patch(_PLAYER + 0x16DC, action)])
        for action, link_id, lock, target, valid in (
            (26, -1, 0, 0, 0),
            (26, 3, 0, 0, 0),
            (26, 3, _MANAGER, _ACTOR, 1),
            (27, 5, 0, _ACTOR, 0),
        ):
            link = _word(_MANAGER) + _word(link_id) + b"\x03"
            resolve = TraceCallMock(
                0x03172C48, 1, out_writes=[TraceOutWrite(0, 1, 0, link)]
            )
            constructor = [] if linked else [0]
            yield _case(
                entry,
                [*pressed, *constructor, resolve, lock, target, valid],
                [_patch(_PLAYER + 0x16DC, action)],
            )


def _climb_update(linked):
    setup = [0, 0] if linked else [0, 0, 0]
    for leave in (0, 1):
        for direction in (0, 1, 2):
            yield _case(
                0x02D0296C, [*setup, 0, _CHILD, 1, leave, 1, 0, direction, 0, 0]
            )
    yield _case(0x02D0296C, [*setup, 1, *_cast(4, linked, reset=True), 0, 0])
    if not linked:
        yield _case(
            0x02D0296C,
            [*setup, 0, _CHILD, 1, 0, 1],
            [_patch(_PLAYER + 0x1AC4, _floats(_INPUT_THRESHOLD))],
        )
        for direction in (-1, 1):
            yield _case(
                0x02D024A4,
                [*_cast(None, linked, reset=True), 0],
                _approach_on_x(direction),
            )
        for yaw in (-_YAW_STEP, 0, _YAW_STEP):
            yield _case(
                0x02D0296C,
                [*setup, 0, _CHILD, 1, 0, 1, _yaw(yaw), 2 if yaw <= 0 else 0],
                [_patch(_PLAYER + 0x16A0, _TURN_LIMIT)],
            )


def _swim_update(linked):
    name, text, health = 0x88011100, 0x88011120, 0x88011160
    state = [
        _patch(name, text),
        _patch(name + 4, _VTABLE),
        _patch(text, b"test\0"),
        _patch(health, 7),
        _patch(_BODY + 0x1CC, _floats(10)),
        _patch(_PLAYER + 0x1AFC, _floats(0)),
        _patch(_PLAYER + 0x1AA6, b"\x01"),
        _patch(_PLAYER + 0x1328, _MANAGER),
        _patch(_MANAGER + 0x74, _ACTOR),
        _patch(_ACTOR + 0x1B8, 0x10),
    ]
    setup = [0, _BODY] if linked else [0, 0, _BODY]
    animation = [name, 0, 0] if linked else [name, 0, 0, 0]

    def update(sequence, patches=(), extra=()):
        return _case(
            0x02D2DE5C, [*setup, *extra, *animation, *sequence], [*state, *patches]
        )

    yield update(
        [0, 0, 0, _CHILD, 0, _CHILD, 0, 0],
        [_patch(_AI + 0x2D, b"\x01"), _patch(_BODY + 0x1CC, _floats(-4))],
        [*animation, 0],
    )
    yield update([1, 0, 0, 0, 0, _CHILD, 0, _CHILD, 0, 0], [_patch(name, 0x101E21D0)])
    for active in (0, 1):
        yield update([active, 0, 0, 1], [_patch(_BODY + 0x158, b"\x01")])
    for item in ([0], [_ACTOR, _ACTOR, 1]):
        for can_exit in ([health], [0, 0, 0, 0], [0, 0, 1], [0, 0, 0, 1]):
            yield update([*item, *can_exit, 0, 0], [_patch(_PLAYER + 0x8EC, 8)])

    changeable = [0, 0, 0, _CHILD, 1]
    for current in ([1], [0, 1]):
        for buttons in ([1], [0, 1]):
            surface = [] if linked else [0]
            yield update([*changeable, *current, *surface, 0, *buttons])
        for buttons in ([1, 0], [0, 1, 0], [0, 0, _CHILD, 0, 0]):
            yield update([*changeable, 0, 0, *current, *buttons])
    yield update([0, 1, 1])
    if not linked:
        yield update(
            [*changeable, 0, 0, 1, 0, 0, 0],
            [_patch(_PLAYER + 0x12A9, b"\x01")],
        )
        for flags in (0, 0x04, 0x10):
            contact = [*changeable, 0, 0, 0, 0, 1, 1, 1, _yaw(_YAW_STEP), 0]
            if flags:
                contact.append(0)
            yield update(
                [*contact, *_cast(None, linked, reset=True), 0, 1, 0],
                [
                    _patch(_PLAYER + 0x8DC, 2),
                    _patch(_ACTOR + 0x1B8, flags),
                    _patch(_PLAYER + 0x16A0, _TURN_LIMIT),
                ],
            )
        yield update(
            [0, 0, 0, _CHILD, 0, _CHILD, 1, 0, 0, 0, 0, 1, 0],
            [_patch(_PLAYER + 0x1AC4, _floats(_INPUT_THRESHOLD))],
        )
    for depth in (-1, 12):
        for current in range(7):
            finished = [0, 0, 0, _CHILD, 0, _CHILD, 1]
            yield update(
                [*finished, *([0] * current), 1],
                [_patch(_PLAYER + 0x1AC4, _floats(depth))],
            )


def _ladder(linked):
    stationary = [
        _patch(_PLAYER + offset, _floats(0)) for offset in (0x1570, 0x1580, 0x1590)
    ]
    clear = _cast(None, linked)
    for front in ([], stationary):
        for material in (None, 3, 4, 8):
            surface = _cast(material, linked)
            yield _case(0x02D07AE8, _cast(material, linked, reset=True), front)
            jump = [0, 0, 1, *clear, *surface]
            yield _case(0x02D06FD4, jump, front)
            if material is None:
                yield _case(0x02D07588, jump, front)
            for direction in (0, 1):
                overhead = [] if direction else [*clear, 0]
                yield _case(
                    0x02D07588,
                    [1, *overhead, *surface],
                    [*front, _patch(_PLAYER + 0x90C, bytes([direction]))],
                )
    for ceiling in (2.1, 3.8, 25):
        overhead = [*_cast(3, linked), _vector(0, ceiling, 0), 0]
        yield _case(0x02D07588, [1, *overhead, *clear])

    def update(sequence, patches=()):
        return _case(
            0x02D07CE8,
            [0, 0, _CHILD, *sequence],
            [_patch(_AI + 0x20, b"\x01"), *patches],
        )

    for front in ([], stationary):
        for material in (None, 2, 4):
            landing = [1, 0, 0, 0, 1]
            yield update(
                [*landing, *_cast(material, linked), 0, 0, _ray(None, linked)], front
            )
    yield update([1, 1, 1])
    if not linked:
        for direction in (-1, 1):
            yield update(
                [1, 0, 0, 0, 1, *clear, 0, 0, _ray(None, linked)],
                _approach_on_x(direction),
            )
        yield _case(
            0x02D07CE8,
            [0, 0, 1, _CHILD, 1, 1, 1, 0],
            [
                _patch(_AI + 0x20, b"\x01"),
                _patch(_PLAYER + 0x1AC4, _floats(_INPUT_THRESHOLD)),
            ],
        )
    yield update([1, 0, 1, 0, 0, 1], [_patch(_AI + 0x21, b"\x01")])
    yield update([1, 0, 0, 1, 1])
    for current in range(7):
        yield update([0, _CHILD, 1, *([0] * current), 1])
    yield update([0, _CHILD, 0, 0, 0, 0, 0, 0, 0])


def _object_actions(linked):
    obj = 0x88020000
    act = 0x88021000
    vtbl = 0x88022000
    prm = 0x88023000
    body = 0x88024000
    aux = 0x88025000
    spec = 0x88026000
    strs = 0x88027000
    vfr = 0x88028000
    dt = 0x88028200
    rng = 0x88028400
    mgr = 0x88028600
    model = 0x88028800
    units = 0x88028900
    slot0 = 0x88028A00
    node0 = 0x88028B00
    slot1 = 0x88028C00
    node1 = 0x88028D00
    hit = 0x88029000
    rigid = 0x88029400
    hp = 0x88029600
    player_pos = 0x88029800
    as_entry = 0x88029A00
    as_ctrl = 0x88029C00

    base_patches = [
        _patch(obj, act),
        _patch(act + 0xE8, vtbl),
        _patch(act + 0x1F8, _floats(1, 0, 0, 1, 0, 1, 0, 2, 0, 0, 1, 3)),
        _patch(act + 0x274, _floats(2.0, 2.0, 2.0)),
        _patch(act + 0x394, as_ctrl),
        _patch(0x1047C258, vfr),
        _patch(vfr + 0xC0, dt),
        _patch(dt, _floats(1.0)),
        _patch(0x1046C948, rng),
        _patch(rng, 0x12345678),
        _patch(rng + 4, 0x23456789),
        _patch(rng + 8, 0x3456789A),
        _patch(rng + 12, 0x456789AB),
        _patch(0x10463F38, 0),
        _patch(mgr, 0x10263A00),
        _patch(mgr + 4, vtbl),
    ]
    for off in (0x0C, 0x1C, 0x134, 0x2AC, 0x2BC, 0x30C):
        base_patches.append(_patch(vtbl + off, 0x04221000 + off))

    def mk_calls(seq):
        return [TraceCallMock(ret_r3=c) if isinstance(c, int) else c for c in seq]

    def mk_case(entry, seq, patches=()):
        return TraceCase(entry, [obj, 0], mem_patches=[*base_patches, *patches], calls=mk_calls(seq))

    # ChemicalStayObject::enter_ (0x02141460)
    for (
        scale_t,
        at_attr,
        is_chem,
        is_bind,
        vel_rate,
        vel_rng,
        curve_ang,
        curve_rng,
        chem_ret,
        b88,
        f19c,
        b86,
        f180,
        atk_ret,
    ) in (
        (2.0, 0, 1, 1, 0.0, 0.0, 0.5, 0.2, aux, 2, 0x1, 0, 1.0, body),
        (1.0, 0, 0, 0, 5.0, 0.0, 0.0, 0.0, aux, 0, 0x8001, 0, 1.0, body),
        (1.0, 0, 0, 0, 0.5, 0.1, -0.5, 0.1, aux, 0, 0x108, 0, 1.0, 0),
        (1.0, 3, 1, 0, 0.5, 0.1, 0.0, 0.0, aux, 0, 0x108, 4, 0.0, body),
        (0.5, 33, 0, 1, 0.5, 0.0, 0.2, 0.1, 0, 0, 0, 0, 0.0, 0),
    ):
        p = [
            _patch(obj + 0x10, prm + 0x00),
            _patch(obj + 0x14, prm + 0x04),
            _patch(obj + 0x18, prm + 0x08),
            _patch(obj + 0x1C, prm + 0x0C),
            _patch(obj + 0x20, prm + 0x10),
            _patch(obj + 0x24, prm + 0x14),
            _patch(obj + 0x2C, prm + 0x18),
            _patch(obj + 0x30, prm + 0x1C),
            _patch(obj + 0x40, prm + 0x20),
            _patch(obj + 0x44, prm + 0x24),
            _patch(obj + 0x4C, prm + 0x28),
            _patch(prm + 0x00, at_attr),
            _patch(prm + 0x04, _floats(5.0)),
            _patch(prm + 0x08, _floats(curve_ang)),
            _patch(prm + 0x0C, _floats(vel_rate)),
            _patch(prm + 0x10, _floats(curve_rng)),
            _patch(prm + 0x14, _floats(vel_rng)),
            _patch(prm + 0x18, bytes([is_bind])),
            _patch(prm + 0x1C, bytes([is_chem])),
            _patch(prm + 0x20, 10),
            _patch(prm + 0x24, 2),
            _patch(prm + 0x28, _floats(scale_t)),
            _patch(aux + 0x14, spec),
            _patch(aux + 0x50, 0),
            _patch(aux + 0x86, bytes([b86])),
            _patch(aux + 0x88, bytes([b88])),
            _patch(aux + 0x180, _floats(f180)),
            _patch(spec + 0x19C, f19c),
            _patch(0x1046D224, spec),
            _patch(0x1046C920, spec),
        ]
        c = [chem_ret]
        if chem_ret:
            if not linked:
                c.append(0)  # 0x03195b04
            else:
                c.append(0)  # 0x031a3fbc inside 0x03195b04
            c.extend((0, 0))  # 0x03197e04, 0x031983c8
            if (f19c & 1) and not (b86 & 1):
                if not linked:
                    c.append(0)  # 0x031979fc
                else:
                    c.append(0)  # 0x031a3fbc inside 0x031979fc
        c.extend((mgr, 0, atk_ret))
        if atk_ret:
            c.extend((0, 0, 0, 0, 0))
        if not linked:
            c.extend((0x40000000, 0x80000000, 0x20000000))
            if abs(curve_ang) > 1.1920929e-7:
                c.append(0x60000000)
        yield mk_case(0x02141460, c, p)

    # BackseatKorokWait::calc_ (0x020f9e38)
    korok_strings = [
        _patch(strs + 0x00, b"Wait\0"),
        _patch(strs + 0x10, b"Appear\0"),
        _patch(strs + 0x20, b"Disappear\0"),
        _patch(strs + 0x30, b"Other\0"),
        _patch(strs + 0x40, b"WaitX\0"),
        _patch(strs + 0x50, b"Wait\0"),
        _patch(obj + 0x10, prm + 0x00),
        _patch(obj + 0x14, prm + 0x04),
        _patch(prm + 0x00, _floats(5.0)),
        _patch(prm + 0x04, _floats(10.0)),
        _patch(obj + 0x18, strs + 0x00),
        _patch(obj + 0x1C, vtbl),
        _patch(obj + 0x20, strs + 0x10),
        _patch(obj + 0x24, vtbl),
        _patch(obj + 0x28, strs + 0x20),
        _patch(obj + 0x2C, vtbl),
        _patch(as_entry + 0x04, vtbl),
    ]
    for visible, dist_v, cur_str, as_done in (
        (1, 8.0, strs + 0x00, 0),
        (1, 8.0, strs + 0x50, 0),
        (1, 8.0, strs + 0x40, 0),
        (1, 5.0, strs + 0x00, 0),
        (1, 8.0, strs + 0x20, 1),
        (1, 3.0, strs + 0x20, 1),
        (1, 3.0, strs + 0x30, 0),
        (0, 3.0, strs + 0x20, 1),
        (0, 15.0, strs + 0x20, 1),
        (0, 15.0, strs + 0x20, 0),
        (0, 15.0, strs + 0x10, 1),
        (0, 15.0, strs + 0x10, 0),
        (0, 15.0, strs + 0x30, 0),
        (0, 15.0, 0x00000000, 0),
    ):
        same_ptr = strs + 0x20 if cur_str == 0 else cur_str
        p = [
            *korok_strings,
            _patch(obj + 0x38, bytes([visible])),
            _patch(as_entry, same_ptr),
            _patch(player_pos, _floats(5.0, 0.0, 4.0)),
        ]
        dist_mock = TraceCallMock(0x03C6FD44, ret_f1=dist_v)
        c = []
        if not linked:
            c.append(player_pos)
        c.append(dist_mock)
        if visible and dist_v > 5.0:
            c.extend((as_entry, 0, 0, 0))
            if same_ptr in (strs + 0x00, strs + 0x50):
                c.extend((0, 0))
        elif (not visible) and dist_v < 10.0:
            c.extend((0, 0))
        c.extend((as_entry, 0, 0, 0))
        will_be_visible = (
            0
            if (visible and dist_v > 5.0)
            else (1 if ((not visible) and dist_v < 10.0) else visible)
        )
        if will_be_visible:
            if same_ptr == strs + 0x20:
                c.append(as_done)
        else:
            handled = False
            if same_ptr == strs + 0x20:
                c.append(as_done)
                if as_done:
                    c.extend((0, 0))
                    handled = True
            if not handled:
                c.extend((as_entry, 0, 0, 0))
                if same_ptr == strs + 0x10 and as_done:
                    c.extend((0, 0))
        c.extend((0, 0, TraceCallMock(0x0202356C, ret_f1=0.5), 0, 0, 0, 0))
        yield mk_case(0x020F9E38, c, p)

    # SandwormBlownOff::calc_ (0x023931dc)
    sw_base = [
        _patch(obj + 0x10, prm + 0x00),
        _patch(prm + 0x00, 10),
        _patch(obj + 0x20, strs + 0x00),
        _patch(obj + 0x24, vtbl),
        _patch(obj + 0x28, strs + 0x10),
        _patch(obj + 0x2C, vtbl),
        _patch(obj + 0x30, strs + 0x20),
        _patch(obj + 0x34, vtbl),
        _patch(obj + 0x38, strs + 0x30),
        _patch(obj + 0x3C, vtbl),
        _patch(strs + 0x00, b"AS\0"),
        _patch(strs + 0x10, b"DmgAS\0"),
        _patch(strs + 0x20, b"SmallAS\0"),
        _patch(strs + 0x30, b"Head\0"),
        _patch(act + 0x330, model),
        _patch(model + 0x1C, 2),
        _patch(model + 0x24, units),
        _patch(units + 0x00, slot0),
        _patch(units + 0x04, slot1),
        _patch(units + 0x08, slot0),
        _patch(slot0, node0),
        _patch(slot1, node1),
        _patch(node0 + 0x74, vtbl),
        _patch(node1 + 0x74, vtbl),
        _patch(vtbl + 0x74, 0x04221074),
        _patch(hp, 5),
    ]
    for (
        has_body,
        in_sand,
        bones_ok,
        ray_hit,
        t80,
        t84,
        dmg_flag,
        hit_ret,
        hit_bits,
        rigid_ok,
        as_end,
        vel_z,
        pow_val,
    ) in (
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, 0.0, 0.9),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, -20.0, 0.9),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, -12.02, 0.9),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, -12.08, 0.5),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, -11.92, 0.5),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, -11.5, 0.5),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, -2.714284658432007, 0.9300000071525574),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 1, 5.199999809265137, 0.6976744532585144),
        (1, 1, 1, 0, 2.0, 0.0, 0, hit, 2, 0, 0, 0.0, 0.2),
        (1, 1, 1, 0, 1.0, 0.0, 0, hit, 2, 0, 0, 0.0, 0.2),
        (1, 1, 1, 0, 0.5, 2.0, 1, hit, 2, 0, 1, 0.0, 0.5),
        (1, 0, 0, 0, 0.0, 2.0, 0, hit, 0, 0, 0, 0.0, 0.5),
        (1, 1, 2, 0, 0.0, 2.0, 0, hit, 0, 0, 0, 0.0, 0.5),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 0, 12.0, 0.5),
        (1, 1, 1, 1, 0.0, 2.0, 0, hit, 2, 1, 0, -12.0, 0.5),
        (0, 0, 0, 0, 0.0, 0.0, 1, 0, 0, 0, 1, 0.0, 0.5),
    ):
        p = [
            *sw_base,
            _patch(obj + 0x40, struct.pack(">hh", -1 if bones_ok == 0 else (2 if bones_ok == 2 else 0), 1)),
            _patch(obj + 0x60, struct.pack(">hh", 1, 2)),
            _patch(obj + 0x80, _floats(t80)),
            _patch(obj + 0x84, _floats(t84)),
            _patch(obj + 0x90, 15 if (not has_body or (not in_sand and not bones_ok)) else 20),
            _patch(dt, _floats(8.0 if vel_z == 5.199999809265137 else 1.0)),
            _patch(obj + 0x94, bytes([dmg_flag])),
            _patch(hit + 0x1C, vtbl),
            _patch(hit + 0x18E, struct.pack(">H", hit_bits)),
            _patch(strs + 0x30, b"Head\0" if rigid_ok else b"\0"),
        ]
        c = [body if has_body else 0]
        if has_body:
            c.append(in_sand)
            submerged = False
            if in_sand and bones_ok == 1:
                c.extend((0, 0, 0))
                if linked:
                    c.extend((0, 0, 0, 0, 0, 0) * 4 if ray_hit else (0, 0, 0, 0, 1, 0))
                else:
                    c.append(1 if ray_hit else 0)
                submerged = bool(ray_hit)
            if (not submerged) and t80 > 0.0:
                c.append(0)  # getCoreId
                submerged = (t80 - 1.0) > 0.0
            if submerged:
                fwd_vec = (
                    (0.0, 0.0, 0.0)
                    if vel_z == -12.0
                    else ((1.0, 1.0, -1.0) if vel_z == -11.5 else (0.0, 0.0, -1.0))
                )
                fwd_mock = TraceCallMock(
                    0x03C6FE08,
                    out_writes=[TraceOutWrite(0, 2, 0, _floats(*fwd_vec))],
                )
                c.extend((1, fwd_mock))  # dynamicCast, 0x03c6fe08
                vel_mock = TraceCallMock(
                    0x03488AEC if linked else 0x0344A890,
                    out_writes=[TraceOutWrite(0, 1, 0, _floats(1.0, 1.0, vel_z))],
                )
                c.extend(
                    (
                        vel_mock,
                        0,  # getCoreId
                        TraceCallMock(0x0421067C, ret_f1=pow_val),
                        0,  # getCoreId
                        0,  # getCoreId
                    )
                )
                if vel_z != -12.0:
                    c.append(0)  # 0x0344ae90
                c.append(0)  # 0x02b744a0
            else:
                c.extend((0, 0))  # 0x02b73a54, 0x02b744a0
        c.append(0)  # 0x037924b4
        if t84 > 1.1920929e-7:
            c.append(hp)
        if not linked:
            c.append(0)  # setFinished
        c.append(hit_ret)
        if dmg_flag == 0 and hit_ret and (hit_bits & 2):
            if rigid_ok:
                c.extend((mgr, 0, 0, rigid, 1, 0, 0))
            else:
                c.extend((0, 0))
            c.append(as_end)
            if as_end:
                c.extend((0, 0))
        else:
            c.append(as_end)
            if as_end:
                c.extend((0, 0))
        yield mk_case(0x023931DC, c, p)

    # WaterFloatWaitEx::enter_ (0x0245fc4c)
    wf_base = [
        _patch(obj + 0x3C, prm + 0x00),
        _patch(obj + 0x40, prm + 0x04),
        _patch(obj + 0x44, prm + 0x08),
        _patch(obj + 0x48, prm + 0x0C),
        _patch(obj + 0x4C, strs + 0x00),
        _patch(obj + 0x50, vtbl),
        _patch(strs + 0x00, b"\0"),
        _patch(prm + 0x00, 10),
        _patch(prm + 0x04, 5),
        _patch(prm + 0x08, b"\x00"),
        _patch(prm + 0x0C, b"\x00"),
        _patch(obj + 0x60, prm + 0x10),
        _patch(obj + 0x64, prm + 0x14),
        _patch(obj + 0x68, prm + 0x18),
        _patch(obj + 0x6C, prm + 0x1C),
        _patch(prm + 0x10, _floats(0.9)),
        _patch(prm + 0x14, _floats(0.8)),
        _patch(prm + 0x18, _floats(0.5)),
        _patch(prm + 0x1C, _floats(2.0)),
    ]
    for has_body, vx, vz, fx, fy, fz, max_v in (
        (0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.5),
        (1, 0.0, 0.0, 1.0, 0.0, 0.0, 0.5),
        (1, 3.0, 4.0, 0.0, 0.0, 1.0, 0.5),
        (1, 50.0, 0.0, -2.0, 0.0, 0.0, 0.1),
        (1, 50.0, 0.0, 1.0, 0.0, 0.0, 0.1),
        (1, 50.0, 0.0, -0.5, 0.0, 0.0, 0.1),
    ):
        p = [
            *wf_base,
            _patch(act + 0x200, _floats(fx)),
            _patch(act + 0x210, _floats(fy)),
            _patch(act + 0x220, _floats(fz)),
            _patch(prm + 0x18, _floats(max_v)),
        ]
        c = []
        if linked:
            c.append(0)  # 0x0245f008 (globalRandom()->getU32() runs directly)
        else:
            c.append(0)  # WaterFloatWait::enter_
        c.append(body if has_body else 0)
        if not has_body:
            if not linked:
                c.append(0)  # setFailed
        else:
            c.append(aux)
            c.append(
                TraceCallMock(
                    0x034AAAD0,
                    out_writes=[TraceOutWrite(0, 1, 0, _floats(vx, 0.0, vz))],
                )
            )
            c.append(
                TraceCallMock(
                    0x03488B8C if linked else 0x0344E698,
                    out_writes=[TraceOutWrite(0, 1, 0, _floats(0.1, 0.2, 0.3))],
                )
            )
        yield mk_case(0x0245FC4C, c, p)

    # WaterFloatWaitEx::calc_ (0x0245ff88)
    for has_body, wf_ret, flag_158, flag_e6 in (
        (0, 0, 0, 0),
        (1, 0, 0, 0),
        (1, 1, 0, 0),
        (1, 1, 1, 0),
        (1, 1, 0, 0x10),
    ):
        p = [
            *wf_base,
            _patch(obj + 0x10, prm + 0x18),
            _patch(obj + 0x54, _floats(5.0)),
            _patch(obj + 0x70, _floats(1.0, 2.0, 3.0, 0.1, 0.2, 0.3)),
            _patch(body + 0x14C, _floats(1.0, 0.5, -0.5)),
            _patch(body + 0x158, bytes([flag_158])),
            _patch(body + 0xE6, struct.pack(">H", flag_e6)),
            _patch(act + 0x437, bytes([wf_ret])),
            _patch(act + 0x474, _floats(10.0)),
            _patch(act + 0x214, _floats(2.0)),
        ]
        c = []
        if linked:
            c.extend((0, 0))  # 0x0245f00c, 0x037924b4 (or setFinished if <=0)
        else:
            c.append(0)  # WaterFloatWait::calc_
        c.append(body if has_body else 0)
        if not has_body:
            if not linked:
                c.append(0)  # setFailed
        else:
            c.extend(
                (
                    0,  # getCoreId
                    TraceCallMock(0x0421067C, ret_f1=0.5),
                    TraceCallMock(
                        0x03488AEC if linked else 0x0344A890,
                        out_writes=[TraceOutWrite(0, 1, 0, _floats(1.0, 0.0, 0.0))],
                    ),
                    0,  # 0x0344ae90
                    TraceCallMock(0x0421067C, ret_f1=0.5),
                    TraceCallMock(
                        0x03488B8C if linked else 0x0344E698,
                        out_writes=[TraceOutWrite(0, 1, 0, _floats(0.0, 1.0, 0.0))],
                    ),
                    0,  # 0x0344afc8
                )
            )
            if not linked:
                c.append(wf_ret)
            if wf_ret:
                if flag_158 == 1 or (flag_e6 & 0x10):
                    c.extend((TraceCallMock(ret_f1=2.0), 0))
                c.extend((0, TraceCallMock(ret_f1=2.0), 0))
        yield mk_case(0x0245FF88, c, p)


def cases(linked=True):
    yield from _grab_ladder(linked)
    yield from _context_actions(linked)
    yield from _climb_update(linked)
    yield from _swim_update(linked)
    yield from _ladder(linked)
    yield from _object_actions(linked)
