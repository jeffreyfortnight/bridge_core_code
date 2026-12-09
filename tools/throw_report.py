# tools/throw_report.py — offline J4 analysis of captured D3D12Core C++ throws.
# Parses existing typed.log files (RTC_DIAG_CPP_THROW=1); makes NO launches and
# adds NO runtime instrumentation. Ground rules from proxy diag_veh.rs:
#  - one physical throw is logged once per registered VEH handler (up to 6 proxy
#    modules), so raw `CPPTHROW code=` lines overcount; per-owner counts are
#    reported and the physical count is bounded [max(owner counts), total],
#    because _com_error objects are reused and no exact dedupe key exists;
#  - sublines (type0/throw_module/bt) of concurrent throws interleave in the
#    file, so they are aggregated as counters, never attributed to a preceding
#    code line by sequence alone (nearest-line attribution is labelled);
#  - obj_plus8 is the full u64 at object+8 of the _com_error object: low32 is
#    the HRESULT, high32 is the following field (size/garbage) and is ignored;
#  - CPPTHROW lines carry no t_ms: ordering vs DEVREMOVED is by file position.
import collections
import re
import sys

CODE_RE = re.compile(r"^CPPTHROW code=0x[0-9a-fA-F]+ .*obj_plus8=(0x[0-9a-fA-F]+)")
FIELD_RES = {k: re.compile(k + r"=([^\s]+)") for k in
             ("tid", "veh_owner", "object", "IN_INIT", "n")}
TYPE_RE = re.compile(r'type0="([^"]+)"')
BT_RE = re.compile(r"^CPPTHROW bt\[\d+\]: (.*)$")
DXGI_FAMILY = 0x887A0000


def field(name, line):
    m = FIELD_RES[name].search(line)
    return m.group(1) if m else "?"


def parse(path):
    codes, devremoved, firsttick = [], None, None
    types, modules, bt_stacks = collections.Counter(), collections.Counter(), collections.Counter()
    repeats = 0
    with open(path, encoding="utf-8", errors="replace") as f:
        lines = f.readlines()
    for idx, ln in enumerate(lines):
        if ln.startswith("CPPTHROW code="):
            m = CODE_RE.search(ln)
            raw = int(m.group(1), 16) if m else 0
            codes.append({
                "idx": idx, "hr_raw": raw, "hr": raw & 0xFFFFFFFF,
                "tid": field("tid", ln), "owner": field("veh_owner", ln),
                "object": field("object", ln), "in_init": field("IN_INIT", ln),
                "n": field("n", ln),
            })
        elif ln.startswith("CPPTHROW repeat"):
            repeats += 1
        elif "type0=" in ln:
            m = TYPE_RE.search(ln)
            types[m.group(1) if m else "UNKNOWN"] += 1
        elif "throw_module=" in ln:
            modules[ln.split("throw_module=", 1)[1].strip()] += 1
        elif ln.startswith("CPPTHROW bt["):
            m = BT_RE.match(ln.rstrip())
            if m:
                bt_stacks[m.group(1)] += 1
        if "DEVREMOVED" in ln and devremoved is None:
            rm = re.search(r"reason=(0x[0-9a-fA-F]+)", ln)
            tm = re.search(r"t_ms=(\d+)", ln)
            devremoved = {"idx": idx,
                          "reason": int(rm.group(1), 16) if rm else None,
                          "t_ms": int(tm.group(1)) if tm else None}
        if "E1K firsttick" in ln and firsttick is None:
            tm = re.search(r"t_ms=(\d+)", ln)
            firsttick = {"idx": idx, "t_ms": int(tm.group(1)) if tm else None}
    return lines, codes, devremoved, firsttick, types, modules, bt_stacks, repeats


def owner_bounds(codes):
    owners = collections.Counter(c["owner"] for c in codes)
    lo = max(owners.values()) if owners else 0
    return owners, lo, len(codes)


def nearest(lines, idx, needle, span=20):
    for j in range(idx + 1, min(len(lines), idx + 1 + span)):
        if needle in lines[j]:
            return lines[j].strip()
    return "(none within +%d lines)" % span


def main(paths):
    agg_hr, agg_hr_init = collections.Counter(), collections.Counter()
    agg_types, agg_modules, agg_bt = collections.Counter(), collections.Counter(), collections.Counter()
    phys_total = 0
    for p in paths:
        try:
            lines, codes, dev, ft, types, modules, bt, repeats = parse(p)
        except OSError as e:
            print(f"\n== {p}: UNREADABLE {e}")
            continue
        owners, phys_lo, phys_hi = owner_bounds(codes)
        phys_total += phys_lo
        hr_c = collections.Counter(c["hr"] for c in codes)
        init_c = collections.Counter(c["hr"] for c in codes if c["in_init"] == "yes")
        for c in codes:
            agg_hr[c["hr"]] += 1
            agg_hr_init[(c["hr"], c["in_init"])] += 1
        agg_types.update(types); agg_modules.update(modules); agg_bt.update(bt)
        first_code_idx = codes[0]["idx"] if codes else None
        print(f"\n== {p}: code_lines={len(codes)} physical_in[{phys_lo},{phys_hi}] "
              f"owners={dict(owners)} first_code_idx={first_code_idx} "
              f"repeat_lines={repeats} DEVREMOVED={dev} firsttick={ft}")
        print("   hr(low32) counts:", {f"0x{k:08x}": v for k, v in hr_c.most_common()})
        print("   IN_INIT=yes hr counts:", {f"0x{k:08x}": v for k, v in init_c.most_common()})
        if dev is not None:
            before = [c for c in codes if c["idx"] < dev["idx"]]
            after = [c for c in codes if c["idx"] > dev["idx"]]
            print(f"   throws before DEVREMOVED={len(before)} after={len(after)}")
            for c in before[-3:]:
                print(f"   last-before idx={c['idx']} hr=0x{c['hr']:08x} raw=0x{c['hr_raw']:x} "
                      f"owner={c['owner']} tid={c['tid']} IN_INIT={c['in_init']}")
            for c in after[:2]:
                print(f"   first-after idx={c['idx']} hr=0x{c['hr']:08x} owner={c['owner']} IN_INIT={c['in_init']}")
        reason = dev["reason"] if dev else None
        for c in codes:
            if (reason is not None and c["hr"] == reason) or (c["hr"] & 0xFFFF0000) == DXGI_FAMILY:
                rel = "?"
                if dev is not None:
                    rel = ("before DEVREMOVED by %d lines" % (dev["idx"] - c["idx"])
                           if c["idx"] < dev["idx"] else
                           "after DEVREMOVED by %d lines" % (c["idx"] - dev["idx"]))
                print(f"   CANDIDATE idx={c['idx']} hr=0x{c['hr']:08x} raw=0x{c['hr_raw']:x} "
                      f"owner={c['owner']} tid={c['tid']} IN_INIT={c['in_init']} {rel}")
                print(f"     nearest type0 : {nearest(lines, c['idx'], 'type0=')[:160]}")
                print(f"     nearest bt    : {nearest(lines, c['idx'], 'CPPTHROW bt[')[:300]}")
    print(f"\n== TOTAL physical lower bound (sum of per-file max owner counts)={phys_total}")
    print("== distinct hr(low32) over all files (code lines):",
          {f"0x{k:08x}": v for k, v in agg_hr.most_common()})
    print("== hr x IN_INIT:", {(f"0x{k[0]:08x}", k[1]): v for k, v in sorted(agg_hr_init.items())})
    print("== distinct type0:", dict(agg_types))
    print("== throw modules:", dict(agg_modules))
    print(f"== distinct bt stacks: {len(agg_bt)}; top5:")
    for stack, cnt in agg_bt.most_common(5):
        print(f"   x{cnt}: {stack[:300]}")


if __name__ == "__main__":
    main(sys.argv[1:])
