"""Construct disjoint sibling instances from a frozen collection of feasible families."""

import concurrent.futures
import hashlib
import importlib.util
import json
import math
import random
from pathlib import Path

from . import HERE, RESEARCH, sha, worker_count, write_json

# Keep the original generator intact for the paired reference suite.
path = RESEARCH / "experiments/calib/gen_param.py"
spec = importlib.util.spec_from_file_location("legacy_cf_generator", path)
legacy = importlib.util.module_from_spec(spec)
spec.loader.exec_module(legacy)
DEFAULTS = {
    **legacy.DEFAULTS,
    "free": 0.0,
    "locked": 0.0,
    "locality": 0.0,
    "shared": 1.0,
    "hubs": 0.0,
    "qshape": 1.0,
    "zero": 0.0,
    "bands": 0,
    "riskanti": 0.0,
    "jitter": 0.25,
}


def key(*parts):
    return int.from_bytes(hashlib.sha256("/".join(map(str, parts)).encode()).digest()[:8], "big")


def legacy_config():
    path = RESEARCH / "experiments/research_shadow"
    old = json.loads((path / "picks2.json").read_text())
    sizes = json.loads((path / "targets.json").read_text())
    return dict(
        format=1,
        engine="legacy",
        profiles=[
            dict(profile=i, n=sizes[str(i)]["N"], family="old" + str(i), params=old[str(i)][0])
            for i in range(1, 26)
        ],
    )


def load_config(choice=None):
    if str(choice) == "legacy":
        return legacy_config()
    p = Path(choice) if choice else HERE / "profiles.json"
    d = json.loads(p.read_text())
    if d["format"] != 1 or d["engine"] not in ("legacy", "physical"):
        raise ValueError("Unsupported generator description")
    return d


def order_cost(order, ot, pi, po, initial):
    cost = 0
    ctx = initial
    for u in order:
        cost += pi[u] * ctx + po[u] * ot[u]
        ctx += ot[u]
    return cost


def made(n, seed, params):
    """The latent feasible route supplies windows, dependencies and a reference cost.
    Separate random streams stop price changes from changing the directed matrices.
    """
    if not 1 <= n <= 500:
        raise ValueError(n)
    if set(params) - DEFAULTS.keys():
        raise ValueError(set(params) - DEFAULTS.keys())
    p = DEFAULTS | params

    def stream(label):
        return random.Random(key("physical-1", seed, label))

    gen = stream("agents")
    draw = gen.random
    initial = int(p["L0"])
    cap = int(p["omax"])
    if not 1 <= initial <= 200000 or not 0 <= cap <= 50000:
        raise ValueError("agent bounds")
    if p["otail"]:
        ot = [int(min(cap, math.exp(p["omu"] - 1.5) * gen.paretovariate(p["otail"]))) for i in range(n)]
    else:
        ot = [int(min(cap, gen.lognormvariate(p["omu"], p["osig"]))) for i in range(n)]
    if p["zero"]:
        ot = [0 if draw() < p["zero"] else t for t in ot]

    def price(k):
        limit = int(p[k])
        if not 1 <= limit <= 10000:
            raise ValueError(k)
        if p["pinlog"]:
            return [max(1, int(math.exp(draw() * math.log(limit)))) for i in range(n)]
        return [gen.randint(1, limit) for i in range(n)]

    pi, po = price("pin"), price("pout")
    Q = [legacy.fmt(p["qmax"] * draw() ** p["qshape"], 100) for _ in range(n)]
    route = sorted(range(n), key=lambda i: math.log((ot[i] + 1) / pi[i]) + gen.gauss(0, p["hnoise"]))
    at = [0] * n
    for j, u in enumerate(route):
        at[u] = j
    sched = stream("window")
    half = int(n * p["win"])
    windows = []
    for t in at:
        width = sched.randint(0, half)
        left = max(0, t - sched.randint(0, width))
        r = min(n - 1, t + sched.randint(0, width))
        v = sched.random()
        if v < p["locked"]:
            left = r = t
        elif v < p["locked"] + p["free"]:
            left = 0
            r = n - 1
        elif p["bands"]:
            size = max(1, int(p["bands"]))
            left = min(t, (t // size) * size)
            r = min(n - 1, left + size - 1)
        windows.append((left + 1, r + 1))
    edge = stream("arcs")
    width = min(n - 1, int(p["span"]) or n - 1)
    m = min(int(n * p["edges"]), 5000, width * n - width * (width + 1) // 2)
    needed = set()
    if m > 0:
        if m * 3 > width * n - width * (width + 1) // 2:
            pairs = [(i, j) for i in range(n) for j in range(i + 1, min(n, i + width + 1))]
            needed = set(edge.sample(pairs, m))
        else:
            # Uniform among all ordered pairs of positions that satisfy the span.
            while len(needed) < m:
                x = edge.randrange(n)
                y = x + edge.randint(1, width)
                if y < n:
                    needed.add((x, y))
    arcs = sorted((route[x], route[y]) for x, y in needed)
    witness = route
    cash = order_cost(witness, ot, pi, po, initial)
    if p["bmode"]:
        greedy = legacy.greedy_smith(n, ot, pi, arcs, windows)
        if greedy is not None and order_cost(greedy, ot, pi, po, initial) < cash:
            witness = greedy
            cash = order_cost(greedy, ot, pi, po, initial)
    budget = min(10**15, max(cash, int(cash * p["slack"])))
    if cash > budget or budget < 1:
        raise ValueError("No witness within legal budget range")
    r = stream("affinity")
    topics = max(1, int(p["ncl"]))
    labels = [r.randrange(topics) for i in range(n)]
    needs = [v if r.random() < p["shared"] else r.randrange(topics) for v in labels]
    pos = [r.random() for i in range(n)]
    hub = [r.random() for i in range(n)]
    weight = p["clus"]
    smooth = p["smooth"]
    loc = p["locality"]
    rm = p["rmax"]
    rc = p["rcorr"]
    anti = p["riskanti"]
    hubs = p["hubs"]
    exponent = p["gexp"]
    scale = p["gscale"]
    gen = stream("values")
    uniform = gen.random
    # Format independently, exactly three or fewer digits after the decimal point.
    G = []
    E = []
    fmt = legacy.fmt
    for i in range(n):
        g = []
        e = []
        cl = labels[i]
        z = pos[i]
        ri = at[i]
        for j in range(n):
            if i == j:
                g.append("0")
                e.append("0")
                continue
            raw = uniform() ** exponent
            if weight:
                raw = (1 - weight) * raw + weight * (cl == needs[j]) * (0.8 + 0.2 * uniform())
            if smooth:
                raw = (1 - smooth) * raw + smooth * (1 - abs(z - pos[j]))
            if loc:
                raw = (1 - loc) * raw + loc * math.exp(-abs(ri - at[j]) / (n * 0.087))
            if hubs:
                raw = (1 - hubs) * raw + hubs * hub[j]
            raw = min(1.0, scale * raw)
            hazard = (1 - rc) * uniform() + rc * ((1 - anti) * raw + anti * (1 - raw))
            g.append(fmt(100.0 * raw, 100))
            e.append(fmt(rm * hazard, 1))
        G.append(g)
        E.append(e)
    join = stream("chains")
    if p["plant"] and n > 1:
        seq = route[:]
        for _ in range(int(p["jitter"] * n)):
            k = join.randrange(n - 1)
            seq[k], seq[k + 1] = seq[k + 1], seq[k]
        for a, b in zip(seq, seq[1:]):
            if join.random() < p["plant"]:
                G[a][b] = fmt(join.uniform(95, 100), 100)
                E[a][b] = fmt(join.uniform(0, 0.02), 1)
    length = int(p["chain"])
    if length > 1:
        pool = list(range(n))
        join.shuffle(pool)
        pool = pool[: int(p["chainfrac"] * n)]
        for j in range(0, len(pool) - 1, length):
            group = pool[j : j + length]
            if p["anti"] in (0, 1):
                group.sort(key=lambda u: (1 + ot[u]) / pi[u], reverse=bool(p["anti"]))
            for a, b in zip(group, group[1:]):
                G[a][b] = fmt(join.uniform(90, 100), 100)
                E[a][b] = fmt(join.uniform(0, 0.02), 1)
    lines = [f"{n} {initial} {budget}"]
    lines.extend(f"{Q[i]} {ot[i]} {pi[i]} {po[i]}" for i in range(n))
    lines.extend(" ".join(row) for row in G)
    lines.extend(" ".join(row) for row in E)
    lines.append(str(len(arcs)))
    lines.extend(f"{u + 1} {v + 1}" for u, v in arcs)
    lines.extend(f"{left} {h}" for left, h in windows)
    return (
        "\n".join(lines) + "\n",
        witness,
        dict(
            anchors=cash,
            budget=budget,
            qsum=round(sum(map(float, Q)), 3),
            arcs=len(arcs),
            mean_span=sum(h - left + 1 for left, h in windows) / n,
        ),
    )


def make_job(job):
    directory, engine, model, i, master = job
    f, n = model["profile"], int(model["n"])
    family = model["family"]
    # Profile number only distinguishes random streams. No order or score can be used to admit a seed.
    seed = key("cf-local/1", master, f, i)
    label = f"p{f:02}_s{i:02}_N{n}"
    p = directory / (label + ".in")
    cfg = model["params"]
    if engine == "legacy":
        a = legacy.parse([f"{k}={x}" for k, x in cfg.items()])
        raw = legacy.make(n, str(seed), a)
        facts = {}
    elif engine == "physical":
        raw, order, facts = made(n, seed, cfg)
        proof = directory / "witness" / (label + ".out")
        proof.write_text(" ".join(str(u + 1) for u in order) + "\n")
        facts["witness_sha"] = sha(proof)
    else:
        raise ValueError(engine)
    p.write_text(raw)
    return dict(id=label, profile=f, n=n, family=family, sibling=i, seed=seed, sha=sha(p), **facts)


def generate(models, master, siblings, folder, workers=None):
    directory = Path(folder).resolve()
    profiles = models["profiles"]
    if len({m["profile"] for m in profiles}) != len(profiles) or not profiles:
        raise ValueError("Duplicated or missing profile")
    if siblings < 1 or siblings > 1000:
        raise ValueError("Expected 1..1000 siblings")
    info = dict(
        engine=models["engine"],
        seed=master,
        siblings=siblings,
        format=1,
        config=models,
        generator_sha=sha(Path(__file__)),
        legacy_sha=sha(path),
    )
    if directory.exists():
        infofile = directory / "manifest.json"
        if infofile.exists():
            a = json.loads(infofile.read_text())
            if (
                all(a[k] == v for k, v in info.items())
                and len(a["cases"]) == len(profiles) * siblings
                and all(sha(directory / (x["id"] + ".in")) == x["sha"] for x in a["cases"])
            ):
                print("Verified existing inputs", directory, len(a["cases"]), flush=True)
                return directory
        raise FileExistsError(
            "Input directory exists or has changed. Choose a new path. " + str(directory)
        )
    directory.mkdir(parents=True)
    (directory / "witness").mkdir()
    jobs = [(directory, models["engine"], p, j, master) for j in range(siblings) for p in profiles]
    with concurrent.futures.ProcessPoolExecutor(worker_count(workers)) as pool:
        rows = list(pool.map(make_job, jobs))
    if len({r["seed"] for r in rows}) != len(rows):
        raise ValueError("Seed collision")
    write_json(directory / "manifest.json", dict(**info, cases=rows))
    print("Generated", len(rows), "inputs at", directory, flush=True)
    return directory
