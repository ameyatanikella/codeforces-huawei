#!/usr/bin/env python3
"""Render one or more cf_local runs as a static HTML report.

usage: report_html.py OUT.html BASELINE RUN_DIR [RUN_DIR ...]
Arms with the same name in several runs must share inputs (matched cases).
"""
import csv, html, math, sys
from collections import defaultdict

out, base, dirs = sys.argv[1], sys.argv[2], sys.argv[3:]
pts = defaultdict(dict)          # arm -> file -> points
meta = {}                        # file -> (profile, N)
tag = {}
for i, d in enumerate(dirs):
    t = d.rstrip("/").rsplit("/", 1)[-1]
    for r in csv.DictReader(open(f"{d}/scores.csv")):
        arm = r["arm"] if i == 0 or r["arm"] not in tag or tag[r["arm"]] == t else f'{r["arm"]}@{t}'
        pts[arm][r["file"]] = float(r["points"]) if r["status"] == "OK" else 0.0
        meta[r["file"]] = (int(r["profile"]), r["file"].rsplit("_N", 1)[-1])
        tag[arm] = t
files = sorted(pts[base])
arms = [base] + [a for a in pts if a != base and set(files) <= set(pts[a])]

def stats(a):
    d = [pts[a][f] - pts[base][f] for f in files]
    n = len(d); m = sum(d) / n
    sd = math.sqrt(sum((x - m) ** 2 for x in d) / max(1, n - 1))
    k = n / 25
    return dict(total=sum(pts[a][f] for f in files) / k, delta=sum(d) / k,
                se=sd * math.sqrt(n) / k,
                w=sum(x > 1e-9 for x in d), l=sum(x < -1e-9 for x in d))

S = {a: stats(a) for a in arms}
prof = sorted({meta[f][0] for f in files})
def pdelta(a, p):
    fs = [f for f in files if meta[f][0] == p]
    return sum(pts[a][f] - pts[base][f] for f in fs) / len(fs)

colors = ["#2a6fdb", "#d9822b", "#2e9d6a", "#b5467e", "#7a5cc7"]
others = arms[1:]
W, H, pad = 900, 260, 40
mx = max([abs(pdelta(a, p)) for a in others for p in prof] + [1e-6])
bw = (W - 2 * pad) / len(prof)
svg = [f'<svg viewBox="0 0 {W} {H}" width="100%" role="img" aria-label="Per-profile mean delta vs {base}">',
       f'<line x1="{pad}" x2="{W-pad}" y1="{H/2}" y2="{H/2}" stroke="#999"/>']
for i, p in enumerate(prof):
    for j, a in enumerate(others):
        v = pdelta(a, p); h = abs(v) / mx * (H / 2 - 20)
        x = pad + i * bw + 2 + j * (bw - 4) / max(1, len(others))
        y = H / 2 - h if v > 0 else H / 2
        svg.append(f'<rect x="{x:.1f}" y="{y:.1f}" width="{(bw-4)/max(1,len(others))-1:.1f}" height="{h:.1f}" '
                   f'fill="{colors[j%5]}"><title>{a} p{p:02d}: {v:+.4f}</title></rect>')
    svg.append(f'<text x="{pad+i*bw+bw/2:.1f}" y="{H-4}" font-size="10" text-anchor="middle">{p}</text>')
svg.append(f'<text x="4" y="14" font-size="11">±{mx:.3f}</text></svg>')
legend = " ".join(f'<span style="color:{colors[j%5]}">■ {html.escape(a)}</span>' for j, a in enumerate(others))

rows = "".join(
    f"<tr><td>{html.escape(a)}</td><td>{html.escape(tag[a])}</td><td>{s['total']:.4f}</td>"
    f"<td class={'pos' if s['delta']>0 else 'neg' if s['delta']<0 else ''}>{s['delta']:+.4f}</td>"
    f"<td>{s['se']:.4f}</td><td>{s['w']}/{s['l']}/{len(files)-s['w']-s['l']}</td></tr>"
    for a, s in S.items())
cases = "".join(
    f"<tr><td>{html.escape(f)}</td><td>{meta[f][0]}</td><td>{meta[f][1]}</td><td>{pts[base][f]:.4f}</td>"
    + "".join(f"<td class={'pos' if pts[a][f]>pts[base][f]+1e-9 else 'neg' if pts[a][f]<pts[base][f]-1e-9 else ''}>"
              f"{pts[a][f]-pts[base][f]:+.4f}</td>" for a in others) + "</tr>"
    for f in files)
open(out, "w").write(f"""<!DOCTYPE html><html><head><meta charset="utf-8"><title>Routing bench vs {html.escape(base)}</title>
<style>body{{font:14px system-ui;margin:24px;max-width:1000px}}table{{border-collapse:collapse;margin:12px 0}}
td,th{{padding:3px 10px;border-bottom:1px solid #ddd;text-align:right}}td:first-child,th:first-child{{text-align:left}}
.pos{{color:#1a7f37}}.neg{{color:#c62828}}h2{{margin-top:28px}}</style></head><body>
<h1>Bench results vs {html.escape(base)}</h1>
<p>{len(files)} matched cases; totals scaled to 25 tests. SE is the paired standard error of the 25-test delta.</p>
<table><tr><th>arm</th><th>run</th><th>total/25</th><th>Δ vs {html.escape(base)}</th><th>SE</th><th>W/L/T</th></tr>{rows}</table>
<h2>Mean delta per profile</h2><p>{legend}</p>{''.join(svg)}
<h2>Per case</h2><table><tr><th>case</th><th>profile</th><th>N</th><th>{html.escape(base)}</th>
{''.join(f'<th>{html.escape(a)}</th>' for a in others)}</tr>{cases}</table></body></html>""")
print(out)
