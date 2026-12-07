#!/usr/bin/env python3
"""P-0049 offline analyzer for RTC_DIAG_SCATTER_RACE logs.

Reads typed-proxy logs, parses SCATTER_RACE / SCATTER_SPAN / PAGELEDGER lines and
reports pairs of physical map/clear operations that overlap in BOTH time and VA
range on different threads. The VA check uses the exact per-page spans emitted by
the proxy; the whole-call min/max line is kept only for failure context.

No dependency beyond the Python standard library. Pure logic lives in the
functions below and is exercised by --self-test; log parsing needs no game.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from dataclasses import dataclass
from pathlib import Path

KV = re.compile(r'([A-Za-z_][A-Za-z0-9_]*)=("[^"]*"|\S+)')


@dataclass(frozen=True)
class Span:
    source: str
    seq: int
    op: str
    tid: int
    t0: int
    t1: int
    lo: int
    hi: int
    pages: int
    ok: bool


@dataclass(frozen=True)
class Call:
    source: str
    seq: int
    op: str
    tid: int
    t0: int
    t1: int
    lo: int
    hi: int
    pages: int
    spans: int
    kind: str
    ok: bool
    gle: int
    array: int


@dataclass(frozen=True)
class Ledger:
    source: str
    tid: int
    site: str
    array: int
    n: int
    ret: int
    gle: int
    kind: str


def as_int(value: str) -> int:
    return int(value, 0)


def as_bool(value: str) -> bool:
    v = value.strip().lower()
    if v == "true":
        return True
    if v == "false":
        return False
    raise ValueError(f"not a boolean: {value!r}")


def fields(line: str) -> dict[str, str] | None:
    for prefix in ("SCATTER_RACE ", "SCATTER_SPAN ", "PAGELEDGER "):
        if line.startswith(prefix):
            return dict(KV.findall(line))
    return None


def parse_span(line: str, source: str) -> Span | None:
    if not line.startswith("SCATTER_SPAN "):
        return None
    f = fields(line) or {}
    return Span(
        source=source,
        seq=as_int(f["seq"]),
        op=f["op"],
        tid=as_int(f["tid"]),
        t0=as_int(f["t0"]),
        t1=as_int(f["t1"]),
        lo=as_int(f["va_min"]),
        hi=as_int(f["va_max"]),
        pages=as_int(f["pages"]),
        ok=as_bool(f["ok"]),
    )


def parse_call(line: str, source: str) -> Call | None:
    if not line.startswith("SCATTER_RACE "):
        return None
    f = fields(line) or {}
    return Call(
        source=source,
        seq=as_int(f["seq"]),
        op=f["op"],
        tid=as_int(f["tid"]),
        t0=as_int(f["t0"]),
        t1=as_int(f["t1"]),
        lo=as_int(f["va_min"]),
        hi=as_int(f["va_max"]),
        pages=as_int(f["pages"]),
        spans=as_int(f["spans"]),
        kind=f["kind"],
        ok=as_bool(f["ok"]),
        gle=as_int(f["gle"]),
        array=as_int(f["array"]),
    )


def parse_ledger(line: str, source: str) -> Ledger | None:
    if not line.startswith("PAGELEDGER "):
        return None
    f = fields(line) or {}
    if "site" not in f:
        return None
    return Ledger(
        source=source,
        tid=as_int(f["tid"]),
        site=f["site"],
        array=as_int(f["array"]),
        n=as_int(f["n"]),
        ret=as_int(f["ret"]),
        gle=as_int(f["gle"]),
        kind=f.get("kind", "-"),
    )


def range_overlap(a_lo: int, a_hi: int, b_lo: int, b_hi: int) -> bool:
    """Half-open [lo, hi): touching endpoints are not an overlap."""
    return a_lo < b_hi and b_lo < a_hi


def time_overlap(a0: int, a1: int, b0: int, b1: int) -> bool:
    """Half-open [t0, t1): one operation ending as the next starts is serialized."""
    return a0 < b1 and b0 < a1


def classify(a_op: str, b_op: str) -> str:
    clears = {"clear"}
    maps = {"map", "scatter"}
    if (a_op in clears and b_op in maps) or (b_op in clears and a_op in maps):
        return "CLEAR_VS_MAP"
    if a_op == b_op:
        return "SAME_OP"
    return "MIXED"


def overlapping_pairs(spans: list[Span]) -> list[dict]:
    """All cross-thread span pairs overlapping in time and VA. Pure function."""
    # A scatter call emits one span per contiguous VA run. Several overlapping span
    # pairs inside the SAME two calls are one operation-level race, not several.
    merged: dict[tuple[str, int, int], dict] = {}
    ordered = sorted(enumerate(spans), key=lambda p: (p[1].source, p[1].t0))
    for _, a in ordered:
        for _, b in ordered:
            if a is b or a.source != b.source or a.tid == b.tid or a.seq == b.seq:
                continue
            if not time_overlap(a.t0, a.t1, b.t0, b.t1):
                continue
            if not range_overlap(a.lo, a.hi, b.lo, b.hi):
                continue
            lo, hi = max(a.lo, b.lo), min(a.hi, b.hi)
            ns = min(a.t1, b.t1) - max(a.t0, b.t0)
            key = (a.source, min(a.seq, b.seq), max(a.seq, b.seq))
            rec = merged.get(key)
            if rec is None:
                rec = {
                    "class": classify(a.op, b.op),
                    "seq_a": key[1],
                    "seq_b": key[2],
                    "op_a": a.op,
                    "op_b": b.op,
                    "tid_a": a.tid,
                    "tid_b": b.tid,
                    "t0_a": a.t0,
                    "t1_a": a.t1,
                    "t0_b": b.t0,
                    "t1_b": b.t1,
                    "va_lo": lo,
                    "va_hi": hi,
                    "overlap_ns": ns,
                    "overlap_bytes": hi - lo,
                    "span_pairs": 0,
                    "ok_a": a.ok,
                    "ok_b": b.ok,
                }
                merged[key] = rec
            rec["span_pairs"] += 1
            if hi - lo > rec["overlap_bytes"]:
                rec["va_lo"], rec["va_hi"] = lo, hi
                rec["overlap_bytes"] = hi - lo
            if ns > rec["overlap_ns"]:
                rec["overlap_ns"] = ns
            if classify(a.op, b.op) == "CLEAR_VS_MAP":
                rec["class"] = "CLEAR_VS_MAP"
    out = list(merged.values())
    out.sort(key=lambda p: (-p["overlap_bytes"], -p["overlap_ns"]))
    return out


def analyze(text: str, source: str) -> dict:
    calls: list[Call] = []
    spans: list[Span] = []
    ledger: list[Ledger] = []
    flags: dict[str, str] = {}
    for line in text.splitlines():
        c = parse_call(line, source)
        if c:
            calls.append(c)
            continue
        s = parse_span(line, source)
        if s:
            spans.append(s)
            continue
        led = parse_ledger(line, source)
        if led:
            ledger.append(led)
            continue
        if line.startswith("CFG RTC_XMEM_SCATTER_LOCK="):
            flags["RTC_XMEM_SCATTER_LOCK"] = line.split("=", 1)[1].strip()
        if line.startswith("CFG RTC_DIAG_SCATTER_RACE="):
            flags["RTC_DIAG_SCATTER_RACE"] = line.split("=", 1)[1].strip()

    pairs = overlapping_pairs(spans)
    by_class: dict[str, int] = {}
    for p in pairs:
        by_class[p["class"]] = by_class.get(p["class"], 0) + 1

    failed = [c for c in calls if not c.ok]
    tids = sorted({p["tid_a"] for p in pairs} | {p["tid_b"] for p in pairs})
    ledger_by_tid: dict[str, dict] = {}
    for tid in tids:
        recs = [r for r in ledger if r.tid == tid]
        ledger_by_tid[str(tid)] = {
            "records": len(recs),
            "sites": sorted({r.site for r in recs}),
            "failed": sum(1 for r in recs if r.ret != 1),
        }

    return {
        "source": source,
        "flags": flags,
        "calls": len(calls),
        "spans": len(spans),
        "failed_calls": [
            {
                "seq": c.seq,
                "tid": c.tid,
                "op": c.op,
                "kind": c.kind,
                "gle": c.gle,
                "va_min": hex(c.lo),
                "va_max": hex(c.hi),
                "array": hex(c.array),
            }
            for c in failed
        ],
        "overlap_pairs": len(pairs),
        "overlap_classes": by_class,
        "ledger_by_tid": ledger_by_tid,
        "pairs": pairs,
    }


def self_test() -> None:
    source = "self-test"
    lines = [
        "SCATTER_RACE seq=1 op=map tid=10 t0=100 t1=200 va_min=0x1000 va_max=0x3000 pages=2 spans=2 kind=Filled ok=true gle=0 array=0x9000",
        "SCATTER_SPAN seq=1 op=map tid=10 t0=100 t1=200 va_min=0x1000 va_max=0x2000 pages=1 ok=true",
        "SCATTER_SPAN seq=1 op=map tid=10 t0=100 t1=200 va_min=0x2000 va_max=0x3000 pages=1 ok=true",
        "SCATTER_RACE seq=2 op=clear tid=11 t0=150 t1=250 va_min=0x1800 va_max=0x2800 pages=1 spans=1 kind=AllZero ok=true gle=0 array=0x0",
        "SCATTER_SPAN seq=2 op=clear tid=11 t0=150 t1=250 va_min=0x1800 va_max=0x2800 pages=1 ok=true",
        "SCATTER_SPAN seq=3 op=map tid=12 t0=300 t1=400 va_min=0x1800 va_max=0x2800 pages=1 ok=true",
        "SCATTER_SPAN seq=4 op=map tid=13 t0=150 t1=250 va_min=0x4000 va_max=0x5000 pages=1 ok=true",
        "PAGELEDGER tick=1 tid=10 site=scatter array=0x9000 n=2 first=0x10 last=0x11 nonzero=2 crc=0x1 ret=1 gle=0 kind=Filled",
    ]
    report = analyze("\n".join(lines), source)
    assert report["calls"] == 2, report
    assert report["spans"] == 5, report
    assert report["overlap_pairs"] == 1, report
    assert report["overlap_classes"] == {"CLEAR_VS_MAP": 1}, report
    assert report["pairs"][0]["va_lo"] == 0x1800 and report["pairs"][0]["va_hi"] == 0x2000
    assert report["ledger_by_tid"]["10"]["records"] == 1
    assert range_overlap(0x1000, 0x2000, 0x2000, 0x3000) is False
    assert time_overlap(100, 200, 200, 300) is False
    assert parse_span("SCATTER_SPAN seq=9 op=map tid=1 t0=1 t1=2 va_min=0x0 va_max=0x1 pages=1 ok=false", source).ok is False
    print("scatter_race: self-test PASS")


def main(argv: list[str]) -> int:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("logs", nargs="*", type=Path, help="typed-proxy log file(s)")
    p.add_argument("--self-test", action="store_true", help="run pure-logic unit tests and exit")
    p.add_argument("--limit", type=int, default=20, help="maximum pairs to print (default 20)")
    args = p.parse_args(argv)

    if args.self_test:
        self_test()
        return 0
    if not args.logs:
        p.error("at least one log is required (or use --self-test)")

    reports = []
    for path in args.logs:
        reports.append(analyze(path.read_text(encoding="utf-8", errors="replace"), path.name))
    total = sum(r["overlap_pairs"] for r in reports)
    out = {
        "reports": reports,
        "total_calls": sum(r["calls"] for r in reports),
        "total_spans": sum(r["spans"] for r in reports),
        "total_overlap_pairs": total,
        "total_failed_calls": sum(len(r["failed_calls"]) for r in reports),
        "verdict": "RACE_MEASURED" if total else "NO_OVERLAP_MEASURED",
    }
    print(json.dumps(out, indent=2, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
