"""Run checks for the actual frozen d submission. Use earlier confirmation formulas unchanged."""
import argparse,csv,json
from pathlib import Path
from readout36c import summary, read_panel, RESEARCH, sha, FROZEN

D=RESEARCH/'results/v36d'
frozen=json.loads(Path('v36d.lock.json').read_text())


def save(name,data):
    with (D/(name+'.csv')).open('w',newline='') as stream:
        c=csv.DictWriter(stream,list(data[0]));c.writeheader();c.writerows(data)


def results(spec):
    records=[];details=[];panel={}
    for field in spec:
        label,arm,base,tags=field.split(':')
        assert label not in panel
        paths=tags.split(',')
        for tag in paths:
            plan,_=read_panel(tag)
            sources={e['name']:e['source_sha']for e in plan['arms']}
            assert sources[arm]==frozen['sha256'] and sources[base]==FROZEN['sha256']
        refs=['v27b',base,'v36','v36b','v20']
        r,t=summary(paths,arm,label,refs=refs,frozen=frozen)
        for row in r:
            row["comparison"]="v36c" if row["baseline"]==base else row["baseline"]
            row["valid_pair_effect"]=row["ok_sum"]*25/row["ok_pairs"] if row["ok_pairs"] else None
        records+=r;details+=t;panel[label]=r[0]
    save('local_summary',records)
    save('local_comparisons',details)
    return records,panel


def render(records,panels):
    lines=['## Local recheck of the exact v36d file',
           'Each difference uses the same input, seed and time policy in both arms. Intervals resample the 25 family means. The changes in quality, token cost and risk are measured in points per 25. A failed run scores zero. Its contribution is separate from those three columns. The default-time shadow cases were used in past research. Keep them distinct from generated siblings and from the judge.',
           '| Group | Cases | Total per 25 | Control | Change | 95% family interval | Wins / losses / ties | Quality | Token | Risk | Failures (d / control) |\n|---|---:|---:|---|---:|---:|---:|---:|---:|---:|---:|']
    failed=[]
    for r in records:
        if r['comparison'] not in ('v27b','v36c'):continue
        lines[-1]+='\n| {label} | {n} | {points:.4f} | {comparison} | {delta:+.4f} | {low:+.4f} to {high:+.4f} | {wins} / {losses} / {ties} | {gain:+.4f} | {cost:+.4f} | {risk:+.4f} | {fail} / {control_fail} |'.format(**r)
        if r['fail']or r['control_fail']:
            failed.append('On {label} the {ok_pairs} mutually valid pairs against {comparison} gave {valid_pair_effect:+.4f} per 25.'.format(**r))
    if failed:lines.append(' '.join(failed)+' This sensitivity check is conditional on completion.')
    for k,r in panels.items():
        if r['mode']=='release':
            lines.append('The {label} release test used compiler mode {toolchain}. The slowest measured wall time was {wall_peak:.3f} s. Peak memory was {rss_peak:.2f} MiB.'.format(**r))
        else:
            lines.append('In {label}, v36d beat v27b on {panels_up} of {panels} panels. Omitting any one family gave {loo_min:+.4f} to {loo_max:+.4f} per 25. The largest gain was {best:+.4f} on {best_file}. The largest loss was {worst:+.4f} on {worst_file}.'.format(**r))
    lines.append('The [full checks](v36d/local_summary.csv) include v20, v36 and v36b. The [paired data](v36d/local_comparisons.csv) retain each attempt. The [diff from v27b](../experiments/v36/release/v36d_vs_v27b.diff) and [diff from v36c](../experiments/v36/release/v36d_vs_v36c.diff) use readable sources.')
    return '\n\n'.join(lines)


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--extra',nargs='+',default=[])
    a=ap.parse_args()
    rows,panels=results(['coherent01:rotary:blue2:coherent01','shadow:v36d:v36c:shh36d',*a.extra])
    text=render(rows,panels)
    path=RESEARCH/'results/analyses/v36d_analysis.md'
    before=path.read_text().partition('## Local recheck of the exact v36d file')[0].rstrip()
    path.write_text(before+'\n\n'+text+'\n')
    print(text)
