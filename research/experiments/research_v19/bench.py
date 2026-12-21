#!/usr/bin/env python3
from pathlib import Path
from collections import defaultdict
import concurrent.futures as cf
import csv, os, random, re, statistics as st, subprocess as sp, sys, tempfile

def main():
    if len(sys.argv) < 7:
        sys.exit("usage: bench.py OUT_PREFIX ROOT TL NUM_PER_FAM SEEDS ARM0 ARM1 [ARM2 ...]")
    out, root, tl, num, ss, *arms = sys.argv[1:]
    ps = []
    for d in sorted(Path(root).glob("*")):
        if d.is_dir():
            files = sorted(d.glob("*.in"))
            if files:
                n = int(num)
                step = max(1, len(files) // n)
                ps += files[::step][:n]

    def solve(job):
        p, seed, arg = job
        exe, *par = arg.split(":")
        env = dict(os.environ, ROUTE_VERBOSE="1", ROUTE_RNG=str(seed))
        if tl != "full":
            env["ROUTE_TL"] = tl
        else:
            env.pop("ROUTE_TL", None)
        for kv in par:
            k, v = kv.split("=")
            env[k] = v
        with open(p, "rb") as f, tempfile.NamedTemporaryFile() as g:
            q = sp.run(["./" + exe], stdin=f, stdout=g, stderr=sp.PIPE, env=env, check=True, timeout=25)
            z = sp.check_output(["./score", str(p), g.name], text=True)
            assert "valid: yes" in z, f"INVALID on {p} {arg}: {z}"
            a = re.findall(r"iters=(\d+) accepted=(\d+)", q.stderr.decode())
            it0, ac0 = a[0] if a else ("0", "0")
            pts = float(z.split("points: ")[1].split()[0])
            cost = z.split("cost: ")[1].split(" /")[0]
            gain = z.split("gain: ")[1].split()[0]
            risk = z.split("risk: ")[1].split()[0]
            match = re.search(r"forced_join: tried=(\d+) improved=(\d+)(?: available=(\d+) accepted=(\d+))?", q.stderr.decode())
            tried, improved, available, accepted = (int(x or 0) for x in match.groups()) if match else (0, 0, 0, 0)
            return (p.parent.name, p.stem, seed, arg, pts, int(it0), int(ac0), cost, gain, risk, tried, improved, available, accepted)

    seeds = ss.split(",")
    jobs = [(p, s, a) for p in ps for s in seeds for a in arms]
    random.Random(192026).shuffle(jobs)
    workers = int(os.getenv("J", "5"))
    print(f"Running {len(jobs)} jobs across {len(ps)} instances x {len(seeds)} seeds x {len(arms)} arms (J={workers}, TL={tl})...", flush=True)
    rows = []
    with open(out + ".csv", "w", newline="") as f, cf.ThreadPoolExecutor(workers) as pool:
        w = csv.writer(f)
        w.writerow("family instance seed arm points iters accepts cost gain risk join_attempts join_improvements join_available join_accepted".split())
        for r in pool.map(solve, jobs):
            w.writerow(r)
            f.flush()
            rows.append(r)

    summarize(rows, arms[0], arms)

def summarize(rows, base_arm, arms):
    # Aggregate mean across seeds per (family, instance, arm)
    by_inst = defaultdict(lambda: defaultdict(list))
    iters_by_arm = defaultdict(list)
    for fam, inst, seed, arm, pts, it0, ac0, *_ in rows:
        by_inst[(fam, inst)][arm].append(float(pts))
        iters_by_arm[arm].append(int(it0))

    fams = sorted(set(fam for fam, _ in by_inst))
    rng = random.Random(473)
    print(f"\nBaseline: {base_arm}")
    for arm in arms:
        fam_pairs = defaultdict(list)
        for (fam, inst), d in sorted(by_inst.items()):
            if base_arm in d and arm in d:
                fam_pairs[fam].append((st.mean(d[base_arm]), st.mean(d[arm])))
        all_pairs = sum((fam_pairs[f] for f in fams), [])
        if not all_pairs:
            continue
        b_sum = sum(x for x, _ in all_pairs)
        a_sum = sum(y for _, y in all_pairs)
        pct = 100.0 * (a_sum / b_sum - 1.0)
        w = sum(y - x > 1e-8 for x, y in all_pairs)
        l = sum(x - y > 1e-8 for x, y in all_pairs)
        t = len(all_pairs) - w - l
        # Stratified bootstrap 95% CI
        boots = []
        for _ in range(4000):
            sb = sa = 0.0
            for f in fams:
                samp = rng.choices(fam_pairs[f], k=len(fam_pairs[f]))
                sb += sum(x for x, _ in samp)
                sa += sum(y for _, y in samp)
            boots.append(100.0 * (sa / sb - 1.0))
        boots.sort()
        ci_lo, ci_hi = boots[100], boots[3900]
        f_strs = []
        for f in fams:
            fb = sum(x for x, _ in fam_pairs[f])
            fa = sum(y for _, y in fam_pairs[f])
            fw = sum(y - x > 1e-8 for x, y in fam_pairs[f])
            fl = sum(x - y > 1e-8 for x, y in fam_pairs[f])
            f_strs.append(f"{f}:{100*(fa/fb-1):+.4f}%({fw}W/{fl}L)")
        mit = st.mean(iters_by_arm[arm]) / 1e6
        print(f"  {arm:20s}: ALL {pct:+.4f}% [{ci_lo:+.4f}%, {ci_hi:+.4f}%] ({w}W/{l}L/{t}T) | {' '.join(f_strs)} | {mit:.2f}M it")

if __name__ == "__main__":
    main()
