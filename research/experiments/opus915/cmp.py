import csv,collections,sys,statistics as st
d=collections.defaultdict(dict)
for c,a,s,p in csv.reader(open(f'runs/{sys.argv[1]}.csv')): d[a][c,s]=float(p)
_n=max(len(v) for v in d.values());d={a:v for a,v in d.items() if len(v)>=len(d["base"])};
ctl=[a for a in d if a.startswith(('base','rep'))];cs=list(d['base']);b={c:st.mean(d[a][c] for a in ctl) for c in cs};F=sorted({c[0].split('/')[1][:3] for c in cs})
print('|arm|'+'|'.join(F)+'|sum±se|wins|\n|'+'-|'*(len(F)+3))
for a in d:
    m=[];se=0
    for f in F: v=[d[a][c]-b[c] for c in cs if c[0].split('/')[1][:3]==f];m.append(st.mean(v));se+=st.variance(v)/len(v) if len(v)>1 else 0
    v=[d[a][c]-b[c] for c in cs];print(f'|{a}|'+'|'.join(f'{x:+.3f}' for x in m)+f'|{sum(m):+.3f}±{se**.5:.3f}|{sum(x>0 for x in v)}/{len(v)}|')
