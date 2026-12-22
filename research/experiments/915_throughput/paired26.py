import csv,random,statistics as st,collections,sys
tag,arm=sys.argv[1:]
d=collections.defaultdict(dict)
ends=[]
for row in csv.DictReader(open(tag+'.csv')):
 v=row['arm'];k=row['case'],int(row['seed'])
 if tag=='raw25r' and v==arm:assert 'wide=6' in row['timing']
 assert v not in d[k] and float(row['points'])>0
 d[k][v]=float(row['points'])
 ends.append(float(row['timing'].split()[9]))
x=collections.defaultdict(list);samples=[]
for (c,k),z in sorted(d.items()):
 if arm not in z or 'base' not in z:continue
 x[c].append(z[arm]-z['base']);samples.append((k,z[arm]-z['base']))
for i in [0,1]:
 y=[q for k,q in samples if k==i]
 if y:print(i,len(y),round(st.mean(y)*len({c.split("/")[1][:3] for c,k in d}),6))
fam=collections.defaultdict(list)
for c,p in x.items():
 if len(p)==2:fam[c.split('/')[1][:3]].append(st.mean(p))
if fam:
 r=random.Random(118)
 a=[t for f in fam.values() for t in f]
 for f,p in fam.items():print(f,len(p),round(st.mean(p),6))
 b=sorted(sum(st.mean(r.choices(v,k=len(v))) for v in fam.values()) for _ in range(10000))
 print('wins/losses',sum(t>0 for t in a),sum(t<0 for t in a),'mean sum',sum(st.mean(v) for v in fam.values()),'95%',b[250],b[9749],'max elapsed',max(ends))
