"""Synthetic differential inputs supplement the standard fuzz iterations."""

from __future__ import annotations

from itertools import chain
from pathlib import Path

from trace_io import save_trace

from . import (
    actor_param,
    amiibo,
    byml,
    byml_callers,
    flags,
    havok,
    heap,
    mii,
    player,
    query_check_actor_action,
    resource,
    resource_callers,
    resource_table,
    transition,
    ui,
    xlink2,
)


def write_cases(path: Path, addresses: list[str], *, linked: bool = True) -> bool:
    selected = {int(a, 16) for a in addresses}
    cases = [
        case
        for case in chain(
            heap.cases(),
            flags.cases(linked),
            player.cases(linked),
            query_check_actor_action.cases(linked),
            havok.cases(),
            mii.cases(),
            resource.cases(),
            resource_table.cases(linked),
            transition.cases(linked),
            resource_callers.cases(),
            actor_param.cases(),
            amiibo.cases(linked),
            byml.cases(),
            byml_callers.cases(),
            ui.ui_cases(linked),
            ui.update_cases(),
            ui.accessor_cases(),
            xlink2.cases(linked),
        )
        if not selected or case.entry_addr in selected
    ]
    if cases:
        save_trace(path, cases)
    return bool(cases)
