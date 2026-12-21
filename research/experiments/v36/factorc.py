"""Factorial contrasts of matched differences on a common panel.

The list of comparisons on each cell is fixed ahead of reading the table.
Components are computed for the specified pairs rather than by subtracting
two log means against a third arm.
"""
import csv
import itertools
import statistics as st
import sys
from pathlib import Path
from pairedc import measure, read_panel, intervals, signflips

def contrasts():
    a = lambda i,j,k: f"join{i}{j}{k}"
    six = list(itertools.product(range(2),range(3)))
    four = list(itertools.product(range(2),range(2)))
    out = {}
    out['long_history'] = [(a(1,g,c), a(0,g,c)) for c,g in six]
    out['refresh'] = [(a(b,g,1), a(b,g,0)) for b,g in six]
    for p,q,mode in [(1,0,'novelty'),(2,0,'early'),(1,2,'novelty_vs_early')]:
        out[mode]=[(a(b,p,c),a(b,q,c)) for b,c in four]
    # Each interaction is a difference of paired effects, with the same positive sign convention.
    pair=lambda a,b: (2,a,b)
    out['history_x_refresh']=[pair(a(1,g,1),a(0,g,1)) for g in range(3)]+[pair(a(0,g,0),a(1,g,0)) for g in range(3)]
    for gate in (1,2):
        out['refresh_x_gate'+str(gate)]=[pair(a(b,gate,1),a(b,gate,0)) for b in range(2)]+[pair(a(b,0,0),a(b,0,1)) for b in range(2)]
        out['history_x_gate'+str(gate)]=[pair(a(1,gate,c),a(0,gate,c)) for c in range(2)]+[pair(a(0,0,c),a(1,0,c)) for c in range(2)]
    return out

def analyze(tag, effects, suffix='factors',draws=65535):
    plan,rows=read_panel(tag)
    saved={}
    def diff(a,b):
        if (a,b) not in saved:
            s,_=measure([(tag,plan,rows)],a,b)
            saved[a,b]=s
        return saved[a,b]
    output=[]
    v=[]
    for label, comparisons in effects.items():
        pairs=[(float(x[0]) if len(x)==3 else 1.,diff(*x[-2:])) for x in comparisons]
        mean=lambda f:st.fmean(w*f(s) for w,s in pairs)
        byprofile=[mean(lambda s:s['profile_deltas'][str(p)]) for p in range(1,26)]
        parts={k:mean(lambda s:s['per25'][k]) for k in ('delta','gain','cost','risk','failure')}
        assert abs(sum(byprofile)-parts['delta'])<1e-6
        assert abs(sum(parts.values())-2*parts['delta'])<1e-6
        output.append(dict(effect=label,**parts,**intervals(byprofile)))
        v.append(byprofile)
    for row,(p,adj) in zip(output,signflips(v,64141,draws)):
        row.update(p=p,adj=adj)
    p=Path('cfstat',tag+'_'+suffix+'.csv')
    with p.open('w',newline='') as f:
        writer=csv.DictWriter(f,list(output[0]))
        writer.writeheader()
        writer.writerows(output)
    print('effect and per-25 contributions from paired orders')
    keys='delta gain cost risk failure se loo_min loo_max profile_wins profile_losses p adj'.split()
    print('effect', *keys)
    for row in output:
        print(row['effect'],*[round(row[k],5) for k in keys])

if __name__=='__main__':
    if sys.argv[1:]==['--test']:
        analyze('onset01',{'new_vs_depth469':[('O3','O0')],'opposite':[(2,'O3','O0'),(2,'O0','O3')]},'factorcheck',255)
    else:
        analyze(sys.argv[1],contrasts())
