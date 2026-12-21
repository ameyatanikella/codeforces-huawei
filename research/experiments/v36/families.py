import csv,sys,math,statistics as st,collections as co
def group(data):
 D=co.defaultdict(dict)
 for r in csv.DictReader(open(data+'.csv')):
  D[r['file']][r['arm']]=float(r['points'])
 return D
D=group(sys.argv[1]);A=sorted(next(iter(D.values())))
def parts(k):
 if '_N' not in k:return k.split('_')[0]
 return k.split('_')[0]
def gather(k):
 if '_N' not in k:return k.split('_')[0]
 return k.split('_')[1]
for a in A:
 if a.startswith('v27b') or a=='v20':continue
 d=co.defaultdict(list);c=co.defaultdict(list)
 for k,v in D.items():
  if a not in v or 'v27b' not in v:continue
  x=v[a]-v['v27b'];d[parts(k)].append(x);c[gather(k)].append(x)
 print(a,'panels',*[round(25*st.mean(t),3)for k,t in sorted(d.items())],
       'profiles WLT',*[sum((sum(t)>1.e-7)-(sum(t)<-1.e-7)==y for t in c.values())for y in [1,-1,0]])
opt=[max(v.values()) for k,v in D.items() if len(v)==len(A)]
print('diagnostic per-case best',len(opt),round(25*st.mean(opt),4))
