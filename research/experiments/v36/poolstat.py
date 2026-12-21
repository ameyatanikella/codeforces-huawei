import math,random,csv,statistics as st,sys,collections as co,os
from pathlib import Path
D=Path(os.environ['D'])
def comparisons(paths,test,base):
 per=co.defaultdict(list)
 for p in paths:
  data=co.defaultdict(dict)
  for r in csv.DictReader(open(p+'.csv')):
   if r['arm']not in [test,base]:continue
   k=r['file'];f=k.split('_');
   if len(f)!=3 or not f[1].isdigit() or not 1<=int(f[1])<=25 or f[0] in ['shh','slope']:continue
   data[k][r['arm']]=r
  if not data or not all(len(a)==2 for a in data.values()):continue
  values=[]
  for k,arms in data.items():
   u,v=arms[base],arms[test]
   ok=int(u['valid'])+int(v['valid'])
   z=float(u['points']);d=float(v['points'])-z
   w=d/math.log1p(d/z)if d and ok==2 else z if ok==2 else 0
   e=.002*(float(u['E'])-float(v['E']))*w
   c=(int(u['cost'])-int(v['cost']))/float(u['B'])*w
   values.append(d)
   per[k].append((d,d-c-e,c,e,d>0,d<0,ok!=2))
  print(p,len(values),round(25*st.mean(values),4),sum(x>0 for x in values),sum(x<0 for x in values))
 families=co.defaultdict(list);sz={}
 for k,z in per.items():
  a,b,c=k.split('_');b=int(b);sz[b]=int(c[1:]);families[b].append([st.mean(x)for x in zip(*z)])
 tab={k:[st.mean(u)for u in zip(*a)]for k,a in families.items()}
 if not tab:return
 print(test,'over',base,'matched rows, unique inputs, profiles',sum(map(len,per.values())),len(per),len(tab))
 if os.getenv('DETAIL'):
  for i,(d,g,c,e,x,y,k)in sorted(tab.items()):print(i,sz[i],len(families[i]),*[round(z,4)for z in (d,g,c,e,x,y,k)])
 for title,idx in [('All',list(tab)),('Big',[i for i in tab if sz[i]>=450]),('Mid',[i for i in tab if 200<=sz[i]<450]),('Other',[i for i in tab if sz[i]<200])]:
  if len(idx)<2:continue
  groups=[tab[i]for i in idx]
  v=[z[0]for z in groups]
  r=random.Random(459)
  vals=sorted(25*sum(r.choices(v,k=len(v)))/len(v) for _ in range(8000))
  print(title,len(groups),*[round(st.mean(z)*25,4)for z in zip(*groups)],'SE',round(st.stdev(v)*25/len(v)**.5,4),'95%',round(vals[199],4),round(vals[7799],4),'W L',sum(z>0 for z in v),sum(z<0 for z in v))
if __name__=='__main__':
 a,b,*names=sys.argv[1:]
 comparisons(names or 'localr1 frame1 harbor1 mesh1 paths1 chart1 field1 market1'.split(),a,b)
