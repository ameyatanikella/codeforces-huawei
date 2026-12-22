# slots.py OUT ARM.. : per official-test slot, mean difference to Crowd on the mirrored cases next to the judge's
import csv,sys,collections,statistics as st
sys.path.insert(0,'../sim')
import official
from btune import ref,H
fa={r[0]:float(r[3]) for r in csv.reader(open(H+'fast3ref.csv'))}
d=collections.defaultdict(dict)
for f in sys.argv[1].split(','):
    for c,a,y,i in csv.reader(open(f+'.csv')):d[a][c]=float(y)
d['fast3a']=fa;arms=['fast3a']+sys.argv[2:]
o=official.load();m,s=official.ref(o)
S=collections.defaultdict(list)
for c in ref:
    if c[0] in 'ABCD' and c[1:3].isdigit() and all(c in d[a] for a in arms):S[int(c[1:3])].append(c)
print('slot  crowd(local judge) | '+' '.join(a[:9].rjust(9) for a in arms)+' | judge fast3 hyb1u')
T=collections.defaultdict(float);E=collections.defaultdict(float)
for t in sorted(S):
    L=[]
    for a in arms:
        x=[d[a][c]-ref[c] for c in S[t]];L.append(st.mean(x));T[a]+=st.mean(x);E[a]+=(st.variance(x)/len(x) if len(x)>1 else 0)
    print(str(t).rjust(3),f'{st.mean(ref[c] for c in S[t]):8.3f} {m[t]:7.3f}   | '+' '.join(f'{x:+9.3f}' for x in L)+f" | {(o['fast3a'][t]+o['fast3b'][t])/2-m[t]:+.3f} {o['hyb1u'][t]-m[t]:+.3f}")
print('sum'.rjust(3),' '*18,'| '+' '.join(f'{T[a]:+.2f}±{E[a]**.5:.2f}'.rjust(9) for a in arms))
