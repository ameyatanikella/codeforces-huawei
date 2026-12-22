# addrun.py NAME < "test ms mb points score" lines : store an official run and compare it with Crowd's official average
import sys,csv,statistics as st
sys.path.insert(0,'/Users/ameya/Downloads/files/research/experiments/915_throughput/sim')
import official
name=sys.argv[1];F='/Users/ameya/Downloads/files/research/experiments/915_throughput/sim/mine.csv'
if len(sys.argv)<3:
    rows=[l.split() for l in sys.stdin if l.strip()];assert len(rows)==25
    with open(F,'a') as h:
        for r in rows:h.write(f'{name},{r[0]},{r[4]}\n')
o=official.load();m,s=official.ref(o);v=o[name];f=[k for k in o if k.startswith('fast3a') or k.startswith('fast3b')]
fm={t:st.mean(o[k][t] for k in f) for t in m} if f else m
print(name,'total %.3f'%sum(v.values()),'Crowd avg %.3f'%sum(m.values()),'fast3 avg %.3f'%sum(fm.values()))
print('per test vs Crowd:',' '.join(f'{t}:{v[t]-m[t]:+.3f}' for t in sorted(m)))
print('better on',sum(v[t]>m[t] for t in m))
