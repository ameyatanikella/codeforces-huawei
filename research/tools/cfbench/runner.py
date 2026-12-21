"""One-process-per-case local judge. Validate the exact bytes from every attempt."""

import collections
import concurrent.futures
import csv
import json
import math
import os
import platform
import random
import re
import signal
import statistics
import subprocess
import threading
import time
from decimal import Decimal
from pathlib import Path

from . import LIMIT, OUT, RAM, SCORER, sha, worker_count, write_json
from .build import build_arm
from .calibration import (
    batch_speed,
    checked_rates,
    clean_env,
    get_rate,
    load_profile,
    make_probes,
    probe_path,
)

FIELDS = "arm file profile sibling seed mode standard rate share points status valid time cpu virtual_cpu virtual_wall reported_cpu rss exit cost B G E sha256 input_sha scorer_status expired rss_bytes log_sha score_sha".split()
ZERO = "0.0000000000"


def score(scorer, inst, out):
    p = subprocess.run([scorer, inst, out], text=True, capture_output=True, env=clean_env(), timeout=30)
    d = dict(t.split(": ", 1) for t in p.stdout.splitlines() if ": " in t)
    if (
        p.returncode not in (0, 1)
        or d.get("valid") not in ("yes", "no")
        or (p.returncode == 0) != (d["valid"] == "yes")
    ):
        raise RuntimeError(f"Scorer failed for {inst}, {out}: {p.stderr} {p.stdout}")
    return d, p.stdout


def launch(binary, env, path, out, err, guard):
    with path.open("rb") as fi, out.open("wb") as fo, err.open("wb") as fe:
        act = [(os.POSIX_SPAWN_DUP2, f.fileno(), i) for i, f in enumerate([fi, fo, fe])]
        start = time.monotonic()
        pid = os.posix_spawn(str(binary), [str(binary)], env, file_actions=act)
        expired = threading.Event()

        def stop():
            try:
                os.kill(pid, signal.SIGKILL)
                expired.set()
            except ProcessLookupError:
                pass

        timer = threading.Timer(guard, stop)
        timer.daemon = True
        timer.start()
        try:
            _, status, u = os.wait4(pid, 0)
        finally:
            timer.cancel()
        wall = time.monotonic() - start
    rss_b = u.ru_maxrss * (1 if platform.system() == "Darwin" else 1024)
    return wall, u.ru_utime + u.ru_stime, rss_b, os.waitstatus_to_exitcode(status), expired.is_set()


def verdict(code, expired, wall, cpu, rss, virtual_cpu, mode, good):
    if expired and mode == "sim" and virtual_cpu < LIMIT:
        return "HOST_TIMEOUT"
    if expired or virtual_cpu >= LIMIT or (mode != "sim" and (wall >= LIMIT or cpu >= LIMIT)):
        return "TLE"
    if rss > RAM:
        return "MLE"
    if code != 0:
        return "RE"
    if not good:
        return "INVALID"
    return "OK"


def clock_data(mode, err, code, cpu, dt, rate, share):
    if mode != "sim":
        return cpu, dt, cpu
    found = re.findall(rb"(?m)^CF_METER ([0-9.]+) ([0-9.]+) ([0-9.]+)$", err.read_bytes())
    if not found and code:
        return cpu * rate, cpu * rate / share, cpu * rate
    if len(found) != 1:
        raise ValueError(f"Missing or duplicated clock record in {err}")
    a, b, c = map(float, found[0])
    if not all(math.isfinite(x) and x >= 0 for x in (a, b, c)) or abs(b * share - a) > 2e-8:
        raise ValueError(f"Inconsistent clock data in {err}")
    return a, b, c


def run_one(task):
    arm, src, share, seed, common = task
    path = src["path"]
    mode = arm["mode"]
    rate = common["rate"]
    stem = f"{src['id']}_{arm['name']}"
    directory = common["directory"]
    out = directory / (stem + ".out")
    err = directory / (stem + ".err")
    env = common["env"].copy()
    if seed != "default":
        env["ROUTE_RNG"] = str(seed)
    if mode == "sim":
        env.update(CF_RATE=str(rate), CF_SHARE=str(share), CF_QUANTUM=str(common["quantum"]))
    elif mode == "screen":
        env["ROUTE_TL"] = str(common["seconds"])
    if src.get("budget_fraction"):
        raise ValueError("Use an explicit quarter-time build for response comparisons")
    # The simulator uses a work budget. Its real seconds are not a release timing claim.
    guard = LIMIT if mode != "sim" else max(LIMIT * 4, LIMIT * 6 / rate)
    dt, cpu, rss, code, killed = launch(arm["path"], env, path, out, err, guard)
    data, record = score(common["scorer"], path, out)
    saved = directory / (stem + ".score")
    saved.write_text(record)
    c, B = data.get("cost", " / ").split(" / ")
    virtual, wall, reported = clock_data(mode, err, code, cpu, dt, rate, share)
    status = verdict(code, killed, dt, cpu, rss, virtual, mode, data["valid"] == "yes")
    return dict(
        arm=arm["name"],
        file=src["id"],
        profile=src["profile"],
        sibling=src["sibling"],
        seed=seed,
        mode=mode,
        standard=common["standard"],
        rate=rate,
        share=share,
        points=data["points"] if status == "OK" else ZERO,
        status=status,
        valid=int(status == "OK"),
        time=dt,
        cpu=cpu,
        virtual_cpu=virtual,
        virtual_wall=wall,
        reported_cpu=reported,
        expired=int(killed),
        rss_bytes=rss,
        log_sha=sha(err),
        score_sha=sha(saved),
        rss=round(rss / 1048576.0, 5),
        exit=code,
        cost=c.strip(),
        B=B.strip(),
        G=data.get("gain", ""),
        E=data.get("risk", ""),
        sha256=sha(out),
        input_sha=src["sha"],
        scorer_status=data["valid"],
    )


def collect(directory):
    directory = Path(directory).resolve()
    if directory.is_file():
        paths = [directory]
    else:
        paths = sorted(directory.glob("*.in"))
    if not paths:
        raise ValueError(f"No .in files found at {directory}")
    index = {}
    if (directory / "manifest.json").exists():
        index = {d["id"]: d for d in json.loads((directory / "manifest.json").read_text())["cases"]}
        if set(index) != {f.stem for f in paths}:
            raise ValueError("Case list differs from manifest")
    ans = []
    for i, p in enumerate(paths, 1):
        if not re.fullmatch("[a-zA-Z0-9_.+-]+", p.stem):
            raise ValueError("Unsupported input filename " + p.stem)
        record = index.get(p.stem, {})
        digest = sha(p)
        if record and digest != record["sha"]:
            raise ValueError("Input changed after generation " + str(p))
        ans.append(
            dict(
                path=p,
                id=p.stem,
                profile=record.get("profile", i),
                sibling=record.get("sibling", 0),
                sha=digest,
            )
        )
    return ans


def plan(arms, sources, shares, seed, shuffle, common):
    # Balanced sampling of load, no case-specific speed matching.
    rng = random.Random(shuffle)
    ss = sources.copy()
    rng.shuffle(ss)
    n = len(ss)
    chosen = [shares[min(len(shares) - 1, int(len(shares) * (j + rng.random()) / n))] for j in range(n)]
    rng.shuffle(chosen)
    tasks = []
    for x, s in zip(ss, chosen):
        a = arms.copy()
        rng.shuffle(a)
        tasks.extend((v, x, s, seed, common) for v in a)
    return tasks


def stats(rows, baseline="v27b"):
    tab = collections.defaultdict(dict)
    for r in rows:
        if r["file"] in tab[r["arm"]]:
            raise ValueError("Duplicate attempt")
        tab[r["arm"]][r["file"]] = r
    if not tab:
        raise ValueError("empty run")
    first = next(iter(tab.values()))
    if any(t.keys() != first.keys() for t in tab.values()):
        raise ValueError("unpaired run")
    paired = baseline in tab
    print("arm    n    total     per25    delta25    SE25      W/L/T     fail    maxWall    peakMiB")
    for a, t in tab.items():
        points = sum(Decimal(r["points"]) for r in t.values())
        n = len(t)
        d = collections.defaultdict(list)
        raw = []
        if paired:
            for k, r in t.items():
                diff = float(r["points"]) - float(tab[baseline][k]["points"])
                d[r["profile"]].append(diff)
                raw.append(diff)
        v = [statistics.mean(z) for z in d.values()]
        se = 25 * statistics.stdev(v) / math.sqrt(len(v)) if len(v) > 1 else float("nan")
        gap = 25 * statistics.mean(raw) if raw else float("nan")
        wlt = "/".join(str(sum(((e > 1e-8) - (e < -1e-8)) == s for e in raw)) for s in (1, -1, 0))
        print(
            f"{a:9} {n:3} {points:12.6f} {25 * points / n:10.5f} {gap:+9.5f} {se:8.5f} {wlt:>10} {sum(r['status'] != 'OK' for r in t.values()):4} {max(float(r['time']) for r in t.values()):9.4f} {max(float(r['rss']) for r in t.values()):8.2f}"
        )


def run(
    tc,
    versions,
    inputs,
    tag,
    mode="sim",
    workers=None,
    share="sample",
    rate=None,
    seed="default",
    shuffle=87331,
    seconds=None,
    quantum=1 / 64,
    baseline="v27b",
    control=True,
    block_cases=None,
):
    workers = worker_count(workers)
    if not re.fullmatch("[a-zA-Z0-9_+-]+", tag):
        raise ValueError("Use a simple run name")
    directory = OUT / "runs" / tag
    if directory.exists():
        raise FileExistsError(f"Existing run {directory}. Pick another name.")
    if mode == "screen" and (seconds is None or not 0 < seconds <= LIMIT):
        raise ValueError("Supply --seconds in (0,5] for screen mode")
    if mode != "sim" and (rate is not None or share != "sample"):
        raise ValueError("Clock scaling applies only to simulations")
    if mode == "release" and (seed != "default" or seconds is not None):
        raise ValueError("Release mode uses solver defaults")
    if mode != "screen" and seconds is not None:
        raise ValueError("--seconds applies to screen mode only")
    sources = collect(inputs)
    labels = list(dict.fromkeys((["v20", "v27b"] if control else []) + list(versions)))
    if not labels:
        raise ValueError("No solver was requested")
    arms = [build_arm(tc, v, mode) for v in labels]
    if len({r["name"] for r in arms}) != len(arms):
        raise ValueError("Duplicate solver names")
    if mode == "release" and any(not a["fits"] for a in arms):
        raise ValueError("Submission exceeds 65,536 CRLF bytes")
    scorer = tc.scorer()
    measured = mode == "sim" and rate is None
    if block_cases is None:
        block_cases = max(1, workers * 28 // len(arms)) if measured else 0
    if block_cases < 0 or (block_cases and not measured):
        raise ValueError("Live calibration requires sim mode and no rate override")
    if mode == "sim":
        if rate is None:
            rate = get_rate(tc)
        if not 0.1 <= rate <= 30 or not 0 <= quantum <= 0.1:
            raise ValueError("Invalid clock settings")
        shares = load_profile(share)
    else:
        rate = 1.0
        shares = [1.0]
    common = dict(
        rate=rate,
        quantum=quantum,
        seconds=seconds,
        standard=tc.standard,
        directory=directory,
        scorer=scorer,
        env=clean_env(),
    )
    tasks = plan(arms, sources, shares, seed, shuffle, common)
    names = [x["id"] + "_" + a["name"] for a, x, *_ in tasks]
    if len(set(names)) != len(names):
        raise ValueError("Output name collision")
    probe = make_probes(tc)["base"] if block_cases else None
    directory.mkdir(parents=True)
    meta = dict(
        format=3,
        blocks=[],
        block_cases=block_cases,
        simulator_sha=sha(Path(__file__)),
        speed=json.loads(probe_path(tc).read_text()) if measured else None,
        schedule=[(x["id"], a["name"], s) for a, x, s, *_ in tasks],
        toolchain=tc.metadata(),
        mode=mode,
        arms=arms,
        seed=seed,
        shuffle=shuffle,
        workers=workers,
        inputs=str(Path(inputs).resolve()),
        sources=[{**s, "path": str(s["path"])} for s in sources],
        scorer=sha(SCORER),
        scorer_binary=sha(scorer),
        share=share if mode == "sim" else "actual",
        rate=rate,
        quantum=quantum,
        seconds=seconds,
        baseline=baseline,
    )
    write_json(directory / "plan.json", meta)
    print(
        "run",
        tag,
        tc.tag,
        mode,
        "rate",
        round(rate, 4),
        "workers",
        workers,
        "jobs",
        len(tasks),
        flush=True,
    )
    rows = []
    with (directory / "scores.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=FIELDS)
        w.writeheader()
        size = block_cases * len(arms) if block_cases else len(tasks)
        active = workers
        for offset in range(0, len(tasks), size):
            part = tasks[offset : offset + size]
            with concurrent.futures.ThreadPoolExecutor(active) as pool:
                if probe:
                    report = batch_speed(probe, pool, active, meta["speed"])
                    report["cases"] = [x["id"] for _, x, *_ in part[:: len(arms)]]
                    meta["blocks"].append(report)
                    common["rate"] = report["rate"]
                    print(
                        "work check",
                        len(meta["blocks"]),
                        "rate",
                        round(report["rate"], 4),
                        "host cpu share",
                        round(report["host_share"], 3),
                        "workers",
                        active,
                        flush=True,
                    )
                    write_json(directory / "plan.json", meta)
                for k, row in enumerate(pool.map(run_one, part), offset + 1):
                    rows.append(row)
                    w.writerow(row)
                    if k % len(arms) == 0:
                        f.flush()
                    if k % 100 == 0:
                        print(k, "/", len(tasks), flush=True)
            if probe:
                # Only reduce parallelism between complete case groups. No case
                # or observed score can affect the allocation on its own.
                available = report["host_share"]
                if available < 0.75 and active > 1:
                    active = max(1, int(active * available + 0.1))
                elif available > 0.975 and active < workers:
                    active += 1
    write_json(directory / "checksums.json", {f: sha(directory / f) for f in ("plan.json", "scores.csv")})
    stats(rows, baseline)
    return rows


def verify(tc, tag, workers=None, inputs=None):
    path = OUT / "runs" / tag
    from .effects import read_panel

    plan, rows = read_panel(tag)
    if plan["scorer"] != sha(SCORER):
        raise ValueError("Scorer changed")
    scorer = tc.scorer()
    sources = {r["id"]: r for r in collect(inputs or plan["inputs"])}
    for r in plan["sources"]:
        t = sources.get(r["id"])
        if not t or any(t[f] != r[f] for f in ("profile", "sibling", "sha")):
            raise ValueError("Input differs from launch plan " + r["id"])
    if len(sources) != len(plan["sources"]):
        raise ValueError("Case count changed")
    expected = {(r["id"], a["name"]) for r in plan["sources"] for a in plan["arms"]}
    if len(rows) != len(expected) or {(r["file"], r["arm"]) for r in rows} != expected:
        raise ValueError("Incomplete or duplicated attempt")

    rates = checked_rates(plan)

    def check(r):
        s = sources[r["file"]]
        stem = r["file"] + "_" + r["arm"]
        p, err, raw = [path / (stem + ext) for ext in (".out", ".err", ".score")]
        if (
            sha(p) != r["sha256"]
            or s["sha"] != r["input_sha"]
            or sha(err) != r["log_sha"]
            or sha(raw) != r["score_sha"]
        ):
            raise ValueError("Hash mismatch " + str(p))
        meta = dict(
            profile=s["profile"],
            sibling=s["sibling"],
            mode=plan["mode"],
            rate=rates[r["file"]],
            standard=plan["toolchain"]["standard"],
            seed=plan["seed"],
        )
        if any(str(v) != r[k] for k, v in meta.items()):
            raise ValueError("Changed metadata " + stem)
        dt, cpu, rate, share = map(float, (r["time"], r["cpu"], r["rate"], r["share"]))
        code = int(r["exit"])
        clock = clock_data(r["mode"], err, code, cpu, dt, rate, share)
        if tuple(float(r[k]) for k in ("virtual_cpu", "virtual_wall", "reported_cpu")) != clock:
            raise ValueError("Changed timing " + stem)
        z, _ = score(scorer, s["path"], p)
        if z["valid"] != r["scorer_status"]:
            raise ValueError("Inconsistent legality")
        status = verdict(
            code,
            int(r["expired"]),
            dt,
            cpu,
            int(r["rss_bytes"]),
            clock[0],
            r["mode"],
            z["valid"] == "yes",
        )
        if plan["format"] == 2 and status == "HOST_TIMEOUT":
            status = "TLE"
        if status != r["status"] or (status == "OK") != int(r["valid"]):
            raise ValueError("Inconsistent verdict " + stem)
        if z["valid"] == "yes":
            if z["cost"] != r["cost"] + " / " + r["B"] or z["risk"] != r["E"] or z["gain"] != r["G"]:
                raise ValueError("Score terms changed")
        points = z["points"] if status == "OK" else ZERO
        if abs(Decimal(points) - Decimal(r["points"])) > Decimal("0.0000000001"):
            raise ValueError("Score mismatch")

    with concurrent.futures.ThreadPoolExecutor(worker_count(workers)) as pool:
        list(pool.map(check, rows))
    print(
        "Verified",
        len(rows),
        "saved attempts including",
        sum(x["status"] != "OK" for x in rows),
        "zeroed failures",
    )
    stats(rows, plan["baseline"])
