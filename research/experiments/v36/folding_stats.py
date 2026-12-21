"""Compare work and movement counts on matched walks. Restrict only this view to active jobs."""
from pathlib import Path
from collections import defaultdict
import csv, sys
import statistics as st
from pairedc import read_panel
from cfbench import OUT, sha


def usage(tag):
    _, obs = read_panel(tag)
    groups = defaultdict(dict)
    for r in obs:
        name = r['arm']
        if name.startswith('v') or r['status'] != 'OK':
            continue
        path = OUT / 'runs' / tag / (r['file'] + '_' + name + '.err')
        assert sha(path) == r['log_sha']
        log = {line.split()[0]: line.split()[1:] for line in path.read_text().splitlines() if line.strip()}
        if 'LOOP' not in log:
            continue
        it, ac, roots, ch, clos, tm = map(float, log['LOOP'])
        calls, won, multi, triple, record, taken = map(int, log.get('FOLD', [0]*6))
        assert 0<=triple<=multi<=won<=calls and 0<=record<=won<=taken
        groups[name][r['file']] = dict(trials=it, accepted=ac, roots=roots, chains=ch, closed=clos, calls=calls,
                                      won=won, multi=multi, triple=triple, taken=taken, record=record, rss=float(r['rss']))
    ref=groups['studyc']
    out=[]
    for name, values in sorted(groups.items()):
        scope=sorted(values.keys() & ref.keys())
        d=dict(name=name, n=len(scope))
        for k in next(iter(ref.values())):
            sample=[values[f][k] for f in scope]
            d[k]=st.fmean(sample)
            d[k+'_max']=max(sample)
            base=sum(ref[f][k] for f in scope)
            if base:d[k+'_ratio']=sum(sample)/base
        d['multiple_share']=d['multi']/max(.00000001,d['won'])
        d['taken_mean']=d['taken']/max(.00000001,d['won'])
        out.append(d)
    with Path('cfstat',tag+'_usage.csv').open('w', newline='') as f:
        writer=csv.DictWriter(f,list(out[0]))
        writer.writeheader()
        writer.writerows(out)
    fields='n chains_ratio roots_ratio trials_ratio calls won multi triple record multiple_share taken_mean rss_max'.split()
    print('arm',*fields)
    for r in out:
        print(r['name'],*[round(r[k],4)for k in fields])


if __name__=='__main__':
    usage(sys.argv[1])
