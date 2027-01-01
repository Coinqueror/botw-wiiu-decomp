import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def cases(linked=True):
    manager, primary, secondary = 0x88001000, 0x88002000, 0x88002004
    table, other, owner, vt, text = (
        0x88003000,
        0x88004000,
        0x88005000,
        0x88006000,
        0x88007000,
    )
    update = 0x04009000

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    def read(value, integer=False):
        target = 0x0320F9B4 if integer else 0x0320F994
        data = struct.pack(">i" if integer else ">B", value)
        return TraceCallMock(target, 1, out_writes=[TraceOutWrite(0, 1, 0, data)])

    state = [
        patch(0x1046D5B0, manager),
        patch(manager + 0x700, secondary, 0x01000000),
        patch(manager + 0x710, primary, 0),
        patch(manager + 0x740, 0x23),
        patch(primary, table, other),
        patch(table + 0xF4, 1),
    ]
    for integer in (False, True):
        entry = 0x02E146A4 if integer else 0x02E141CC
        value = -41 if integer else 1
        yield TraceCase(entry, [123, 0], mem_patches=[patch(0x1046D5B0, 0)])
        for alt in (0, 1):
            for handle, flags, version, valid in [
                (0x12345678, 0, 0x23, True),
                (0x23456789, 0x8000, 0x23, True),
                (0x23333333, 0x8000, 0x10, False),
                (0xFFFFFFFF, 0, 0x23, False),
                (0xFFFFFFFF, 0, 0xFF, True),
                (0, 0x8000, 0, True),
            ]:
                yield TraceCase(
                    entry,
                    [handle, alt],
                    mem_patches=state
                    + [patch(manager + 0x730, flags), patch(manager + 0x740, version)],
                    calls=[read(value, integer)] if valid else [],
                )

    def flag(value, integer=False):
        if linked:
            return read(value, integer)
        return TraceCallMock(0x02E146A4 if integer else 0x02E141CC, value)

    masks = [patch(owner + 0x58, 1, 2, 3, 4)]
    for initial in (0, 0xFFFFFFFF):
        for result in (0, 1):
            for entry, n in [(0x02E9498C, 3), (0x02E961D0, 2)]:
                calls = [TraceCallMock(0x02E930EC)] + [flag(result) for _ in range(n)]
                yield TraceCase(
                    entry,
                    [owner],
                    mem_patches=state + masks + [patch(owner + 0x2C, initial)],
                    calls=calls,
                )
    for entry in (0x02E9908C, 0x02E98F98):
        for mode in (0, 1):
            for enable, disable in [(1, 0), (1, 1), (0, 1)]:
                yield TraceCase(
                    entry,
                    [owner],
                    mem_patches=state
                    + [
                        patch(owner + 0x3C, vt, 1, mode, 2, mode),
                        patch(vt + 0xCC, update),
                    ],
                    calls=[
                        flag(enable, mode),
                        flag(disable, mode),
                        TraceCallMock(update),
                    ],
                )
    for first, second in [(0, 0), (1, 0), (0, 1)]:
        calls = [TraceCallMock(0x02B2E698, 0), flag(first)]
        if not first:
            calls.append(flag(second))
            if not second:
                calls.append(TraceCallMock(0x0378DA88, 0))
        yield TraceCase(
            0x02B2E6BC,
            [owner],
            mem_patches=state
            + [
                patch(owner + 0x5C, text, 0, text, 0, text),
                patch(owner + 0x188, 1, 2),
                TraceMemPatch(text, b"Prompt\0"),
            ],
            calls=calls,
        )
    yield from _placement_area_cases(linked)


def _build_byaml_hash(entries):
    """Build a minimal big-endian BYAML v2 buffer with a single Hash root node.

    entries: list of (key_str, data_type, value), where data_type is one of:
      0xa0 (String -> value is str), 0xd0 (Bool -> bool), 0xd1 (Int -> int),
      0xd2 (Float -> float), 0xd3 (UInt -> int).
    """
    entries = sorted(entries, key=lambda e: e[0].encode("ascii"))
    keys = [e[0].encode("ascii") + b"\x00" for e in entries]
    strs = []
    str_idx = {}
    for _, dtype, val in entries:
        if dtype == 0xA0 and val not in str_idx:
            str_idx[val] = len(strs)
            strs.append(val.encode("ascii") + b"\x00")

    def build_str_table(items):
        count = len(items)
        hdr = struct.pack(">I", (0xC2 << 24) | count)
        off = 4 + (count + 1) * 4
        offsets = []
        body = bytearray()
        for item in items:
            offsets.append(off)
            body.extend(item)
            off += len(item)
        offsets.append(off)
        table = bytearray(hdr)
        for o in offsets:
            table.extend(struct.pack(">I", o))
        table.extend(body)
        while len(table) % 4:
            table.append(0)
        return bytes(table)

    key_table = build_str_table(keys)
    str_table = build_str_table(strs)
    key_table_off = 0x10
    str_table_off = key_table_off + len(key_table)
    root_off = str_table_off + len(str_table)

    root = bytearray(struct.pack(">I", (0xC1 << 24) | len(entries)))
    for i, (_, dtype, val) in enumerate(entries):
        if dtype == 0xA0:
            raw_val = str_idx[val]
        elif dtype == 0xD0:
            raw_val = 1 if val else 0
        elif dtype == 0xD1:
            raw_val = val & 0xFFFFFFFF
        elif dtype == 0xD2:
            raw_val = struct.unpack(">I", struct.pack(">f", val))[0]
        else:
            raw_val = val & 0xFFFFFFFF
        root.extend(struct.pack(">II", (i << 8) | dtype, raw_val))

    header = struct.pack(">HHIII", 0x4259, 2, key_table_off, str_table_off, root_off)
    return header + key_table + str_table + bytes(root), root_off


def _placement_area_cases(linked):
    entry = 0x030F2ED4
    mgr = 0x88010000
    name_ss = 0x88001000
    name_buf = 0x88001100
    obj_iter = 0x88001200
    byaml_base = 0x88040000
    links_arr_node = 0x88048000
    elem_byaml_base = 0x88049000
    vec_pool = 0x88002000
    str_pool = 0x88002200
    ss_vt = 0x10263910

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_u16(addr, val):
        return TraceMemPatch(addr, struct.pack(">H", val & 0xFFFF))

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    def pack_vec3(v):
        return struct.pack(">fff", v[0], v[1], v[2])

    def pack_srt(scale, rot, trans):
        return pack_vec3(scale) + pack_vec3(rot) + pack_vec3(trans)

    # Constant guest vectors and identity 3x4 matrix in BSS + pool for Vector3f::ctor mocks.
    vec_defs = [
        (1.0, 0.0, 0.0),
        (-1.0, 0.0, 0.0),
        (0.0, 1.0, 0.0),
        (0.0, -1.0, 0.0),
        (0.0, 0.0, 1.0),
        (0.0, 0.0, -1.0),
        (20.0, 0.0, 20.0),
    ]
    vec_addrs = [vec_pool + i * 12 for i in range(len(vec_defs))]
    ident_mtx = struct.pack(
        ">12f", 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0
    )
    ss_unique_name = str_pool + 0x00
    ss_load_opt = str_pool + 0x10
    ss_far_model = str_pool + 0x20
    cstr_load_opt = str_pool + 0x40
    cstr_other = str_pool + 0x50
    base_state = [
        TraceMemPatch(0x10549DD0, pack_vec3((0.0, 0.0, 0.0))),
        TraceMemPatch(0x10549E00, pack_vec3((1.0, 1.0, 1.0))),
        TraceMemPatch(0x10549864, ident_mtx),
        *[TraceMemPatch(a, pack_vec3(v)) for a, v in zip(vec_addrs, vec_defs)],
        p_u32(ss_unique_name, 0x1027E83C, ss_vt),
        p_u32(ss_load_opt, 0x1027E644, ss_vt),
        p_u32(ss_far_model, 0x1027E6DC, ss_vt),
        TraceMemPatch(cstr_load_opt, b"LoadOpt\x00"),
        TraceMemPatch(cstr_other, b"Other\x00"),
    ]

    def name_patches(text, direct_addr=None):
        if direct_addr is not None:
            return [p_u32(name_ss, direct_addr, ss_vt)]
        return [
            p_u32(name_ss, name_buf, ss_vt),
            TraceMemPatch(name_buf, text.encode("ascii") + b"\x00"),
        ]

    def assures(n):
        return [] if linked else [TraceCallMock(0x030B0C38) for _ in range(n)]

    def include_assures(text, sub):
        if linked:
            return []
        max_idx = len(text) - len(sub)
        if max_idx < 0:
            return assures(2)
        pos = text.find(sub)
        iters = (pos + 1) if pos >= 0 else (max_idx + 1)
        return assures(2 + 3 * iters)

    def mubin_bool(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420E1C, 0)]
        return [
            TraceCallMock(
                0x03420E1C, 1, out_writes=[TraceOutWrite(0, 1, 0, bytes([1 if val else 0]))]
            )
        ]

    def mubin_int(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420B1C, 0)]
        return [
            TraceCallMock(
                0x03420B1C, 1, out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">i", val))]
            )
        ]

    def mubin_u8(val):
        if linked:
            if val is None:
                return [TraceCallMock(0x03420900, 1), TraceCallMock(0x0342099C, 0)]
            return [
                TraceCallMock(0x03420900, 1),
                TraceCallMock(
                    0x0342099C, 1, out_writes=[TraceOutWrite(0, 1, 0, bytes([val & 0xFF]))]
                ),
            ]
        if val is None:
            return [TraceCallMock(0x03420A3C, 0)]
        return [
            TraceCallMock(
                0x03420A3C, 1, out_writes=[TraceOutWrite(0, 1, 0, bytes([val & 0xFF]))]
            )
        ]

    def mubin_float(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420D1C, 0)]
        return [
            TraceCallMock(
                0x03420D1C, 1, out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">f", val))]
            )
        ]

    def mubin_uint(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420C1C, 0)]
        return [
            TraceCallMock(
                0x03420C1C, 1, out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", val))]
            )
        ]

    # 1. AreaCulling_InnerHide: all 13 CullingOption cases + out-of-range, special area, margins, clamps.
    inner_configs = [
        # (culling_opt, hide, connect, room, count, init_params, scale, trans, margins, direct)
        (0, True, False, 5, 0, 0xFFFF, (12.0, 4.0, 6.0), (1.0, 2.0, 3.0), None, True),
        (1, False, True, None, 1, 0xFFFF, (4.0, 14.0, 6.0), (-440.0, 2.0, -1034.0), None, False),
        (2, True, None, 7, 512, 0xFFFF, (4.0, 6.0, 16.0), (-436.0, 2.0, -1034.0), None, False),
        (3, False, False, 2, 0, 0x0000, (2.0, 3.0, 1.0), (-438.0, 2.0, -1036.0), None, False),
        (4, True, True, 3, 0, 0xFFFF, (10.0, 5.0, 2.0), (-438.0, 2.0, -1032.0), None, False),
        (5, False, True, 4, 0, 0xFFFF, (3.0, 2.0, 1.0), (-438.0, 5.0, -1034.0), None, False),
        (
            6,
            True,
            False,
            6,
            0,
            0xFFFF,
            (8.0, 12.0, 10.0),
            (-438.0, 5.0, -1034.0),
            (1.5, 2.5, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5, 10.5, 11.5, 12.5),
            False,
        ),
        (
            7,
            True,
            True,
            8,
            0,
            0x0000,
            (5.0, 2.0, 9.0),
            (10.0, 20.0, 30.0),
            (0.0, -2.0, 1.0, -3.0, 2.0, -4.0, 0.0, -5.0, 3.0, -6.0, 4.0, -7.0),
            False,
        ),
        (8, False, False, 9, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (9, True, False, 10, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (10, False, True, 11, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (11, True, True, 12, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (12, False, False, 13, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (13, True, False, 14, 0, 0xABCD, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (-1, False, True, 15, 0, 0x5678, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
    ]
    margin_keys = [
        "CalcMarginXPlus",
        "CalcMarginXMinus",
        "CalcMarginYPlus",
        "CalcMarginYMinus",
        "CalcMarginZPlus",
        "CalcMarginZMinus",
        "LoadMarginXPlus",
        "LoadMarginXMinus",
        "LoadMarginYPlus",
        "LoadMarginYMinus",
        "LoadMarginZPlus",
        "LoadMarginZMinus",
    ]
    for (
        copt,
        hide,
        conn,
        room,
        cnt,
        init_p,
        scale,
        trans,
        margins,
        direct,
    ) in inner_configs:
        b_entries = []
        if hide is not None:
            b_entries.append(("HideOutSide", 0xD0, hide))
        if copt is not None:
            b_entries.append(("CullingOption", 0xD1, copt))
        if conn is not None:
            b_entries.append(("IsConnectNeighborArea", 0xD0, conn))
        m_vals = margins if margins is not None else [None] * 12
        for k, v in zip(margin_keys, m_vals):
            if v is not None:
                b_entries.append((k, 0xD2, v))
        b_data, root_off = _build_byaml_hash(b_entries)
        area_idx = cnt if cnt < 512 else 0
        area_addr = mgr + 0x08 + area_idx * 0x14C
        patches = (
            base_state
            + name_patches("AreaCulling_InnerHide", 0x1027E6F0 if direct else None)
            + [
                p_u32(mgr + 0x29808, cnt),
                p_u16(area_addr + 0x148, init_p),
                p_u32(obj_iter, byaml_base, byaml_base + root_off),
                TraceMemPatch(byaml_base, b_data),
            ]
        )
        calls = (
            assures(3)
            + [
                TraceCallMock(
                    0x03421628,
                    out_writes=[TraceOutWrite(0, 1, 0, pack_srt(scale, (0.1, 0.2, 0.3), trans))],
                )
            ]
            + mubin_bool(hide)
            + mubin_int(copt)
            + mubin_bool(conn)
            + mubin_u8(room)
        )
        for v in m_vals:
            calls.extend(mubin_float(v))
        calls.append(TraceCallMock(0x020225B4))
        calls.extend(TraceCallMock(0x03C6FE08) for _ in range(24))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 2. AreaCulling_OuterNPCMementary: count <= 25, boundary 25, > 25, negative clamp.
    for npc_cnt in (0, 25, 26, -1):
        patches = (
            base_state
            + name_patches("AreaCulling_OuterNPCMementary")
            + [p_u32(0x1046CA60, npc_cnt)]
        )
        calls = assures(6)
        if npc_cnt <= 25:
            calls.append(
                TraceCallMock(
                    0x03421628,
                    out_writes=[
                        TraceOutWrite(
                            0, 1, 0, pack_srt((7.5, 8.0, 9.0), (0.0, 0.0, 0.0), (1.0, 2.0, 3.0))
                        )
                    ],
                )
            )
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 3. AreaCulling_TwinsHide: Alpha, Omega, neither.
    for suffix, area_off in (
        ("AreaCulling_TwinsHide_Alpha", 0x2980C),
        ("AreaCulling_TwinsHide_Omega", 0x29958),
        ("AreaCulling_TwinsHide_Other", None),
    ):
        patches = base_state + name_patches(suffix) + [p_u8(0x1054B028, 0x05)]
        calls = (
            assures(6)
            + include_assures(suffix, "AreaCulling_TwinsHide")
            + include_assures(suffix, "Alpha")
        )
        if area_off != 0x2980C:
            calls += include_assures(suffix, "Omega")
            if not linked:
                calls.append(TraceCallMock(0x030FE29C))
        if area_off is not None:
            area_addr = mgr + area_off
            calls.append(TraceCallMock(0x030FF3E4))
            calls.append(
                TraceCallMock(
                    0x03421628,
                    out_writes=[
                        TraceOutWrite(
                            0, 1, 0, pack_srt((3.0, 4.0, 5.0), (0.1, 0.2, 0.3), (10.0, 20.0, 30.0))
                        )
                    ],
                )
            )
            calls.append(TraceCallMock(0x030FE80C))
            for i in range(6):
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + i * 12))
                calls.append(TraceCallMock(0x030FE80C))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + i * 12))
                calls.append(TraceCallMock(0x030FE80C))
                calls.append(TraceCallMock(0x030FE80C))
            if not linked:
                calls.append(TraceCallMock(0x030FF468, area_addr + 5 * 12))
                calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + 1 * 12))
                calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + 3 * 12))
            for ax_off in (0x90, 0xD8):
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[0]))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[1]))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + ax_off + 1 * 12))
                calls.append(TraceCallMock(0x030FE80C))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[2]))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[3]))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + ax_off + 5 * 12))
                calls.append(TraceCallMock(0x030FE80C))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[4]))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[5]))
                calls.append(TraceCallMock(0x030FE80C))
            calls.append(TraceCallMock(0x020225B4))
            for i in range(6):
                calls.append(TraceCallMock(0x03C6FE08))
                calls.append(TraceCallMock(0x030FE920))
                calls.append(TraceCallMock(0x030FE888))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + i * 12))
                calls.append(TraceCallMock(0x030FE920))
                calls.append(TraceCallMock(0x03C6FE08))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + 0xD8 + i * 12))
                calls.append(TraceCallMock(0x030FE888))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 4. AreaCulling_JudgeArea: no LinksToObj, mixed entries, and 9 entries (clamping parent_ids).
    for j_cnt, link_entries in (
        (0, None),
        (1, [(True, 0x11223344), (True, None), (False, None)]),
        (16, [(True, 0xA000 + i) for i in range(9)]),
    ):
        j_name = "AreaCulling_JudgeArea"
        patches = (
            base_state
            + name_patches(j_name)
            + [p_u32(mgr + 0x2A21C, j_cnt)]
        )
        calls = assures(6) + include_assures(j_name, "AreaCulling_TwinsHide")
        if not linked:
            calls.append(TraceCallMock(0x030FE4BC, 1))
        calls.append(TraceCallMock(0x030FF3E4))
        calls.append(
            TraceCallMock(
                0x03421628,
                out_writes=[
                    TraceOutWrite(
                        0, 1, 0, pack_srt((2.0, 3.0, 4.0), (0.0, 0.0, 0.0), (10.0, 20.0, 30.0))
                    )
                ],
            )
        )
        calls.append(
            TraceCallMock(
                0x030FE898,
                out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((12.0, 23.0, 34.0)))],
            )
        )
        if not linked:
            calls.append(TraceCallMock(0x03420860))
        if link_entries is None:
            if linked:
                calls.extend([TraceCallMock(0x03420900, 1), TraceCallMock(0x0396C2BC, 0)])
            else:
                calls.append(TraceCallMock(0x03421020, 0))
        else:
            patches.append(p_u32(links_arr_node, (0xC0 << 24) | len(link_entries)))
            if linked:
                calls.extend(
                    [
                        TraceCallMock(0x03420900, 1),
                        TraceCallMock(
                            0x0396C2BC,
                            1,
                            out_writes=[
                                TraceOutWrite(
                                    0, 1, 0, struct.pack(">II", byaml_base, links_arr_node)
                                )
                            ],
                        ),
                    ]
                )
            else:
                calls.append(TraceCallMock(0x03421020, 1))
            for idx, (iter_ok, hash_val) in enumerate(link_entries):
                if not linked:
                    calls.append(TraceCallMock(0x03421120, len(link_entries)))
                    calls.append(TraceCallMock(0x03420860))
                if iter_ok:
                    e_addr = elem_byaml_base + idx * 0x100
                    e_entries = (
                        [("DestUnitHashId", 0xD3, hash_val)] if hash_val is not None else []
                    )
                    e_data, e_root = _build_byaml_hash(e_entries)
                    patches.append(TraceMemPatch(e_addr, e_data))
                    if linked:
                        calls.append(
                            TraceCallMock(
                                0x0396C904,
                                1,
                                out_writes=[
                                    TraceOutWrite(0, 1, 0, struct.pack(">II", e_addr, e_root + e_addr))
                                ],
                            )
                        )
                    else:
                        calls.append(TraceCallMock(0x0342101C, 1))
                    calls.extend(mubin_uint(hash_val))
                else:
                    calls.append(TraceCallMock(0x0396C904 if linked else 0x0342101C, 0))
            if not linked:
                calls.append(TraceCallMock(0x03421120, len(link_entries)))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 5. AreaCulling_ (GeneralArea): LoadOpt (normal + opt clamp), non-LoadOpt, missing UniqueName + gen clamp.
    for g_cnt, opt_cnt, j_cnt, uname, hash_id in (
        (0, 1, 0, "LoadOpt", 0x12345678),
        (2, 4, 0, "LoadOpt", 0x22334455),
        (3, 0, 2, "Other", 0x33445566),
        (64, 0, 16, None, 0x44556677),
    ):
        g_name = "AreaCulling_InnerOn"
        b_entries = [("HashId", 0xD3, hash_id)]
        if uname is not None:
            b_entries.append(("UniqueName", 0xA0, uname))
        b_data, root_off = _build_byaml_hash(b_entries)
        patches = (
            base_state
            + name_patches(g_name)
            + [
                p_u32(mgr + 0x2AA64, g_cnt),
                p_u32(mgr + 0x2AAE8, opt_cnt),
                p_u32(mgr + 0x2A21C, j_cnt),
                p_u32(obj_iter, byaml_base, byaml_base + root_off),
                TraceMemPatch(byaml_base, b_data),
            ]
        )
        calls = assures(6) + include_assures(g_name, "AreaCulling_TwinsHide")
        if not linked:
            calls.append(TraceCallMock(0x030FE4BC, 0))
        calls.append(TraceCallMock(0x030FE300, 1))
        calls.append(
            TraceCallMock(
                0x03421628,
                out_writes=[
                    TraceOutWrite(
                        0, 1, 0, pack_srt((2.0, 3.0, 4.0), (0.0, 0.0, 0.0), (10.0, 20.0, 30.0))
                    )
                ],
            )
        )
        calls.append(
            TraceCallMock(
                0x030FE8DC,
                out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((8.0, 17.0, 26.0)))],
            )
        )
        calls.append(TraceCallMock(0x030FEA58))
        calls.extend(mubin_uint(hash_id))
        if not linked:
            calls.append(TraceCallMock(0x030FE2B0, ss_unique_name))
        if linked:
            calls.append(TraceCallMock(0x03420900, 1))
        else:
            if uname is None:
                calls.append(TraceCallMock(0x03420F1C, 0))
            else:
                str_addr = cstr_load_opt if uname == "LoadOpt" else cstr_other
                calls.append(
                    TraceCallMock(
                        0x03420F1C,
                        1,
                        out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", str_addr))],
                    )
                )
        if uname is not None and not linked:
            calls.append(TraceCallMock(0x030FE2B0, ss_load_opt))
            calls.append(TraceCallMock(0x030FE4BC, 1 if uname == "LoadOpt" else 0))
        if uname == "LoadOpt":
            calls.append(TraceCallMock(0x030FE5A4))
        else:
            if not linked:
                j_slot = mgr + 0x29C5C + (j_cnt * 92 if j_cnt < 16 else 0)
                calls.append(TraceCallMock(0x030FF3D0, j_slot))
            calls.append(TraceCallMock(0x030FE6DC, vec_addrs[6]))
            calls.append(
                TraceCallMock(
                    0x030FE8DC,
                    out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((-12.0, 17.0, 6.0)))],
                )
            )
            calls.append(TraceCallMock(0x030FE6DC, vec_addrs[6]))
            calls.append(
                TraceCallMock(
                    0x030FE898,
                    out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((32.0, 23.0, 54.0)))],
                )
            )
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 6. FarModelCullingArea (normal + clamp) and default return false.
    for f_name, f_cnt, matched in (
        ("FarModelCullingArea", 0, True),
        ("FarModelCullingArea", 3, True),
        ("FarModelCullingArea", 128, True),
        ("UnrelatedArea", 0, False),
    ):
        patches = base_state + name_patches(f_name) + [p_u32(mgr + 0x2CAF0, f_cnt)]
        calls = assures(6) + include_assures(f_name, "AreaCulling_TwinsHide")
        if not linked:
            calls.append(TraceCallMock(0x030FE4BC, 0))
        calls.append(TraceCallMock(0x030FE300, 0))
        if not linked:
            calls.append(TraceCallMock(0x030FE2B0, ss_far_model))
            calls.append(TraceCallMock(0x030FE4BC, 1 if matched else 0))
        if matched:
            calls.append(TraceCallMock(0x030FF3E4))
            calls.append(
                TraceCallMock(
                    0x03421628,
                    out_writes=[
                        TraceOutWrite(
                            0, 1, 0, pack_srt((2.0, 3.0, 4.0), (0.5, 0.6, 0.7), (10.0, 20.0, 30.0))
                        )
                    ],
                )
            )
            calls.append(TraceCallMock(0x030B0E10))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)
