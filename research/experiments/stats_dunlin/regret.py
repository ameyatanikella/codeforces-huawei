import sys,math,collections
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from routes import analyse
C='bin/cf_local/cases/s1217a/'
best={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(sys.argv[1])}
ref_dir,ref_tag=sys.argv[2],sys.argv[3]
prof=collections.defaultdict(list)
for c,row in sorted(best.items()):
    b=analyse(C+c+'.in',row[4]); r=analyse(C+c+'.in',f'{ref_dir}/{c}{ref_tag}.out')
    dq=b['lnq']-r['lnq']; dc=-(b['cb']-r['cb']); dr=-(b['rr']-r['rr'])
    prof[c[:3]].append((math.log(b['pts']/r['pts']),dq,dc,dr,b['used']-r['used'],b['pts']-r['pts']))
print('| profile | Δpts (best-known − ref) | Δln P | from quality | from cost | from risk | Δ elite links |')
print('|---|---|---|---|---|---|---|')
tot=[0]*6
for p,v in sorted(prof.items()):
    m=[sum(x[i] for x in v)/len(v) for i in range(6)]
    tot=[a+b for a,b in zip(tot,m)]
    print(f'| {p} | {m[5]:+.3f} | {m[0]:+.4f} | {m[1]:+.4f} | {m[2]:+.4f} | {m[3]:+.4f} | {m[4]:+.1f} |')
print(f'| **sum/25** | **{tot[5]:+.3f}** | | {tot[1]:+.3f} | {tot[2]:+.3f} | {tot[3]:+.3f} | |')
