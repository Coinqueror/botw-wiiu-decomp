"""Headered and legacy resource size tables with sorted hash and path entries."""

import struct
import zlib

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

from .resource_callers import BUFFER, HANDLE, LOAD, RESOURCE, loaded, words


TASK_ARG = 0x88000000
TASK_HEAPS = 0x88000100
ALLOCATIONS = 0x88010000
MANAGER = 0x90000000
MANAGER_UPPER = 0x488558
# Offsets of subobjects whose constructors allocate them if they are at address zero.
ALLOCATED_LOWER = [0xD0, 0xD4, 0x114, 0x11C, *range(0x1CC, 0x22C, 8)]
ALLOCATED_LOWER += [*range(0x22C, 0x2AC, 16), 0x2AC, 0x2B4]
ALLOCATED_UPPER = [0x3C, 0x4C, 0x68, 0xC0, 0x118, 0x1B0, 0x1C4, 0x1D8, 0x3C8]
ALLOCATED_UPPER += [0x4AC, 0x4B0, 0x4B4, 0x4B8, 0x4CC, 0x4DC, 0x5B0]


def filled(at, size):
    """Nonzero memory, so that missing stores are noticed. The range may wrap around."""
    patches = []
    while size:
        at &= 0xFFFFFFFF
        count = min(size, 0x1000 - at % 0x1000)
        patches.append(TraceMemPatch(at, b"\xa5" * count))
        at += count
        size -= count
    return patches


def manager_cases(linked):
    def construct(self, calls, at=None):
        at = self if at is None else at
        return TraceCase(
            0x037E94E4,
            [self, TASK_ARG],
            mem_patches=[
                *filled(at, 0x300),
                *filled(at + MANAGER_UPPER, 0x5C0),
                *filled(ALLOCATIONS, 0x6000),
                words(TASK_ARG, TASK_HEAPS),
                words(TASK_HEAPS, 0x88000200, 0x88000300, 0x88000400, 0, 0, 1),
            ],
            calls=calls,
        )

    allocations = [
        TraceCallMock(ret_r3=ALLOCATIONS + i * 0x100, ret_r4=i + 1) for i in range(80)
    ]
    yield construct(MANAGER, allocations)
    yield construct(0, [TraceCallMock(ret_r3=MANAGER), *allocations[1:]], MANAGER)
    yield construct(0, [TraceCallMock()])
    # A drive name that does not fit into its buffer is cut off.
    small_buffer = TraceOutWrite(0, 0, 8, struct.pack(">I", 2))
    cut_off = list(allocations)
    cut_off[7] = TraceCallMock(0x030B0FBC, out_writes=[small_buffer])
    yield construct(MANAGER, cut_off)
    failures = [TraceCallMock() for _ in range(80)]
    # These map the last page. Without the linked callees, the runner captures all argument
    # registers of a call and would read past the end of memory through an unused -1.
    offsets = [*ALLOCATED_LOWER, *(MANAGER_UPPER + at for at in ALLOCATED_UPPER)]
    for offset in offsets if linked else []:
        yield construct(-offset & 0xFFFFFFFF, allocations)
        yield construct(-offset & 0xFFFFFFFF, failures)

    for can_submit in (0, 1):
        yield TraceCase(
            0x037EC2F0,
            [MANAGER],
            mem_patches=[
                *filled(MANAGER, 0x200),
                words(MANAGER + 0xE4, 0x88000200),
                words(MANAGER + 0x100, 0x88000300),
                words(MANAGER + 0x4889A8, 0x88000400),
            ],
            calls=[TraceCallMock(ret_r3=can_submit)],
        )


def extension_cases():
    path, out, ext, buffer, text = (0x88000000 + i * 0x100 for i in range(5))
    entries, names = 0x88000500, 0x88000600
    compressed, empty = 0x1031FD70, text + 0x90

    def lookup(ext_text, position, stored, calls):
        pointers = [names + i * 0x20 for i in range(len(stored))]
        patches = [
            words(path, text, 0x10263910),
            TraceMemPatch(text, b"Model/Item.bfres\0"),
            words(out, buffer, 0x10263950, 4),
            words(ext, ext_text, 0x10263910),
            TraceMemPatch(text + 0x80, b"bxml\0"),
            TraceMemPatch(empty, b"\0unused\0"),
            words(MANAGER + 0x48871C, len(stored), 8, entries),
            words(entries, *pointers, names, names),
        ]
        for at, name in zip(pointers, stored):
            patches += [words(at, at + 8, 0x10263910), TraceMemPatch(at + 8, name)]
        return TraceCase(
            0x037F050C,
            [MANAGER, path, out, position & 0xFFFFFFFF, ext],
            mem_patches=patches,
            calls=calls,
        )

    for position in (-1, 0, 3, 4, 5):
        yield lookup(compressed, position, [], [])
    # The string becomes empty while its length is calculated.
    clear = TraceOutWrite(0, 0, 0, struct.pack(">I", empty))
    yield lookup(
        compressed,
        0,
        [],
        [*[TraceCallMock()] * 3, TraceCallMock(out_writes=[clear])],
    )
    stored = [b"bars\0", b"bxml\0", b"byml\0", b"sarc\0"]
    for count in (1, 2, 4):
        for results in ((0,), (-1, 0), (-1, -1, 0), (1, 0), (1, 1), (-1, 1), (-1, -1, 1)):
            # Three comparisons with the extensions of compressed files come first.
            calls = [*[0] * 9, *(result & 0xFFFFFFFF for result in results)]
            calls = [TraceCallMock(ret_r3=value) for value in calls]
            yield lookup(text + 0x80, 4, stored[:count], calls)


def unit_allocation_cases():
    thread, queue, task, unit, arg = (0x88000000 + i * 0x100 for i in range(5))
    node = 0x10

    def returns(value):
        return TraceCallMock(ret_r3=value)

    def process_queue(lane, result):
        begin = struct.pack(">III", task, task + 0x40 + node, node)
        end = struct.pack(">I", task + 0x40)
        processed = [returns(lane), returns(0), returns(0)] if lane >= 5 else [returns(lane)]
        return [
            returns(0),
            TraceCallMock(0x036283EC, out_writes=[TraceOutWrite(0, 0, 0, begin)]),
            TraceCallMock(0x03628460, out_writes=[TraceOutWrite(0, 0, 0, end)]),
            *processed,
            returns(result),
            returns(0),
        ]

    for lane in (4, 5, 6):
        for initialized in (0, 1):
            first = [returns(0), *process_queue(lane, 0), returns(0), returns(0), returns(0)]
            for calls in (
                [returns(unit), returns(initialized)],
                [returns(0), *process_queue(lane, unit), returns(initialized)],
                [*first, *process_queue(lane, unit), returns(initialized)],
            ):
                yield TraceCase(
                    0x037F24E0,
                    [MANAGER, arg],
                    mem_patches=[
                        *filled(MANAGER, 0x300),
                        words(MANAGER + 0xE4, thread),
                        words(thread + 0x12C, queue),
                        *filled(task, 0x100),
                        words(task, lane << 24),
                        words(arg, 0x88000500),
                    ],
                    calls=calls,
                )


def cases(linked):
    yield from manager_cases(linked)
    yield from extension_cases()
    yield from unit_allocation_cases()
    for magic, hashes, names in [
        (0, 0, 0),
        (0x52535442, 2, 1),
        (0x52535442, 0, 1),
        (0x52535442, 0, 0),
        (0x52535442, 1, 5),
        (0x52535442, 0xFFFFFFFF, 0),
    ]:
        yield loaded(
            0x038EA0D4,
            [HANDLE],
            [words(RESOURCE + 8, 80), words(BUFFER, magic, hashes, names)],
            [*LOAD, 1] if linked else [0, 0, 0, RESOURCE, 1],
        )
    container, hashes, names, key, path = (
        0x88000100,
        0x88000200,
        0x88000300,
        0x88000700,
        0x88000800,
    )
    query = b"Lookup"
    crc = zlib.crc32(query)

    def patch(addr, *values):
        return TraceMemPatch(
            addr,
            struct.pack(
                ">" + str(len(values)) + "I", *[v & 0xFFFFFFFF for v in values]
            ),
        )

    def records(hs, ns, text=query):
        state = [
            patch(container + 0x30, len(hs), hashes, len(ns), names),
            patch(key, path, 0x10263910),
            TraceMemPatch(path, text + b"\0"),
        ]
        for i, (h, size) in enumerate(hs):
            state.append(patch(hashes + i * 8, h, size))
        for i, (name, size) in enumerate(ns):
            state.extend(
                [
                    TraceMemPatch(names + i * 0x84, name + b"\0"),
                    patch(names + i * 0x84 + 0x80, size),
                ]
            )
        return state

    hs = [(1, 111), (crc - 2, -123), (crc, 234), (crc + 2, 456), (0xFFFFFFFF, 999)]
    ns = [(b"A", 111), (b"Archive", -123), (query, 345), (b"Model", 567), (b"Z", 999)]
    # Place the first record at the heap boundary to expose reads before the array.
    start = 0x88000000
    yield TraceCase(
        0x038EA370,
        [container, crc],
        mem_patches=[
            patch(container + 0x30, 3, start),
            patch(start, 0, 1, crc, 234, 0xFFFFFFFF, 999),
        ],
    )
    for h in (0, 1, 2, crc - 2, crc - 1, crc, crc + 1, crc + 2, crc + 3, 0xFFFFFFFF):
        yield TraceCase(
            0x038EA344, [hashes, key], mem_patches=[patch(hashes, crc), patch(key, h)]
        )
        yield TraceCase(0x038EA370, [container, h], mem_patches=records(hs, ns))
    for text in (
        b"",
        b"A",
        b"Archive",
        b"Look",
        query,
        b"Lookup2",
        b"Model",
        b"Z",
        b"ZZ",
        b"\xff",
    ):
        state = records([], ns, text)
        yield TraceCase(0x038EA464, [names + 0x108, key], mem_patches=state)
        yield TraceCase(0x038EA62C, [container, key], mem_patches=state)
    for tables in (
        ([], []),
        (hs, ns),
        ([(crc, 333)], ns),
        ([], [(query, 333)]),
        ([(0, 333), (crc, -1)], ns),
        ([(0, 333), (crc, 1)], ns),
    ):
        state = records(*tables)
        yield TraceCase(0x038EA370, [container, crc], mem_patches=state)
        yield TraceCase(0x038EA62C, [container, key], mem_patches=state)
