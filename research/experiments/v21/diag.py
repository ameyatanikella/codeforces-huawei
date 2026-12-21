import csv,statistics as st,collections as co,re,sys
d=co.defaultdict(list)
for r in csv.DictReader(open(sys.argv[1])):
 if r['arm']=='v20':continue
 m=re.search(r'first (\S+) total (\S+) (\d+)/(\d+)',r['log'])
 if m:d[r['arm']].append(list(map(float,m.groups())))
for a,vs in d.items():
 print(a,len(vs),' '.join('%.4f'%(k*st.mean(x)) for x,k in zip(zip(*vs),(100,100,1,1))))
