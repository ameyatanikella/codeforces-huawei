"""Render individual attempts and compare each profile with a saved judge run."""

import collections
import csv
import re
import statistics
from decimal import Decimal
from pathlib import Path

from . import RESEARCH
from .effects import read_panel


def historical(name):
    """Load a named result or a pasted positive-score report. Never change the history file."""
    values = {}
    path = Path(name)
    if path.is_file():
        for line in path.read_text().splitlines():
            text = line.replace(chr(92), "").strip()
            # Some pasted Codeforces reports omit the leading hash on the first row.
            if re.match(r"^\d+:", text):
                text = "#" + text
            if not text.startswith("#"):
                continue
            match = re.match(
                r"#(\d+):\s*OK\s*\[(\d+)ms,\s*(\d+)MB\]:\s*points\s+([\d.]+)\s+score\s+([\d.]+)\s*$", text
            )
            if not match or match[4] == "." or match[5] == ".":
                raise ValueError(f"Expected one complete OK row per case. Check {line!r}")
            k = int(match[1])
            if k in values or Decimal(match[4]) != Decimal(match[5]):
                raise ValueError(f"Duplicate test or score mismatch on line {line}")
            values[k] = (Decimal(match[4]), int(match[2]), int(match[3]))
    else:
        with (RESEARCH / "results/official_results.csv").open() as src:
            for r in csv.DictReader(src):
                if r["version"] != name:
                    continue
                k = int(r["test"])
                if k in values:
                    raise ValueError(f"Duplicated official record for {name}, test {k}")
                values[k] = (Decimal(r["points"]), int(r["time_ms"]), int(r["mem_mb"]))
    if sorted(values) != list(range(1, 26)):
        raise ValueError(f"{name} must identify one complete 25-test judge result")
    return values


def measures(row):
    return (
        Decimal(row["points"]),
        int(Decimal(row["reported_cpu"]) * 1000),
        int(row["rss_bytes"]) // (1024 * 1024),
    )


def render(tag, arm, panel=None, history=None):
    plan, records = read_panel(tag)
    rows = [r for r in records if r["arm"] == arm]
    if not rows:
        raise ValueError("This run has no arm called " + arm)
    groups = collections.defaultdict(list)
    for row in sorted(rows, key=lambda r: (int(r["sibling"]), int(r["profile"]), r["file"])):
        index = int(row["sibling"]) + 1
        if panel is None or index == panel:
            groups[index].append(row)
    if not groups:
        raise ValueError(f"No panel {panel}. Panel numbering starts at 1.")
    timing = "simulated CPU" if plan["mode"] == "sim" else "local CPU"
    tc = plan["toolchain"]
    lines = [
        f"LOCAL {tag}  {arm}  {tc['compiler']}  C++{tc['standard']}  {tc['arch']}",
        f"{plan['mode']} mode, {timing} time in ms and measured local peak RSS in whole MiB.",
    ]
    totals = []
    seen = collections.defaultdict(list)
    for number, cases in groups.items():
        lines.append(f"Panel {number}")
        total = Decimal(0)
        for r in cases:
            k = int(r["profile"])
            points, ms, mb = x = measures(r)
            total += points
            seen[k].append(x)
            lines.append(
                f"#{k}: {r['status']} [{ms}ms, {mb}MB]: points {points:.10f} score {points:.10f}"
            )
        totals.append(total)
        lines.append(f"Panel {number} total  {total:.10f}")
    count = sum(map(len, groups.values()))
    failures = sum(r["status"] != "OK" for g in groups.values() for r in g)
    lines.append(f"Local sum for {count} attempts  {sum(totals):.10f}    failures {failures}")
    if count != 25:
        lines.append(f"Per 25  {sum(totals) * 25 / count:.10f}")
    if history:
        if any(sorted(int(r["profile"]) for r in g) != list(range(1, 26)) for g in groups.values()):
            raise ValueError("Historical comparisons require complete panels of profiles 1 through 25.")
        ref = historical(history)
        lines.append(f"Reference {history}   official sum  {sum(x[0] for x in ref.values()):.10f}")
        lines.append("Matched by profile, averaging all selected local siblings")
        lines.append("case    local     judge     delta     ms gap    MiB gap")
        errors = []
        for k in sorted(ref):
            this = [statistics.mean(items) for items in zip(*seen[k])]
            pt, ms, mb = [x - y for x, y in zip(this, ref[k])]
            lines.append(f"{k:4d}  {this[0]:8.4f}  {ref[k][0]:8.4f}  {pt:+8.4f}   {ms:+8.1f}  {mb:+8.1f}")
            errors.append(pt)
        mae = statistics.mean(abs(x) for x in errors)
        rmse = statistics.mean(x * x for x in errors).sqrt()
        lines.append(
            f"Local minus judge  {sum(errors):+.6f}    per-case MAE {mae:.6f}    RMSE {rmse:.6f}"
        )
    return "\n".join(lines)
