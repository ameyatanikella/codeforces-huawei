from bench import *
v=collections.defaultdict(dict)
tag=sys.argv[1]
for row in csv.DictReader((D/(tag+'.csv')).open()):
 c=row['case']
 p=B/tag/(c.replace('/','-')+'_'+row['arm']+'.out.log')
 if not p.is_file():continue
 w=p.read_text().strip().split()
 if len(w)!=7 or w[0]!='a':continue
 v[c][row['arm']]=tuple(map(float,w[2:4]))
base=sys.argv[2]if len(sys.argv)>2 else 'lean'
print('solver   n    speedup  ±    accept*  G1 G2 G3')
names=sorted({a for m in v.values()for a in m});groups=sorted({c.split('/')[0]for c in v})
for a in names:
 pairs=[(k,q[a][0]/q[base][0],q[a][1]/q[base][1])for k,q in v.items()if a in q and base in q and q[base][0]*q[base][1]>0]
 if len(pairs)<3:continue
 x,y=[list(z)for z in list(zip(*pairs))[1:]]
 print('%-20s %3d %.3f %.3f %.3f'%(a,len(x),st.mean(x),st.stdev(x)/len(x)**.5,st.mean(y)),*['%.3f'%st.mean([p for k,p,f in pairs if k.startswith(g)]or[0])for g in groups])
