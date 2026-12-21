import statistics as st,math,csv,sys,collections as co,random
def report(path,detail=False):
 rows=co.defaultdict(dict)
 for r in csv.DictReader(open(path)):
  rows[r['file']][r['arm']]=r
 n=max(map(len,rows.values()))
 keys=[k for k in rows if len(rows[k])==n and 'v27b' in rows[k]]
 if not keys:return
 print(path,len(keys),'arm score/25 delta SE gain cost risk W/L/T N>=450 delta (sum / siblings) maxT RSS invalid')
 for arm in sorted(rows[keys[0]]):
  grouped=co.defaultdict(list);terms=[];raw=[]
  for k in keys:
   x,y=rows[k]['v27b'],rows[k][arm]
   p,t=float(x['points']),float(y['points'])-float(x['points'])
   w=t/math.log1p(t/p) if min(p,float(y['points']))>0 and t else p
   e=.002*(float(x['E'])-float(y['E']))*w;c=(int(x['cost'])-int(y['cost']))/float(x['B'])*w
   terms.append([p+t,t,t-c-e,c,e])
   grouped[k.split('_')[1] if '_N' in k else k].append(t)
   raw.append(y)
  av=[st.mean(z) for z in grouped.values()]
  big=[d[1] for k,d in zip(keys,terms) if '_N' in k and int(k.split('_N')[1])>=450]
  z=[25*st.mean(t) for t in zip(*terms)]
  z.insert(2,25*st.stdev(av)/len(av)**.5 if len(av)>1 else 0)
  print(arm,*('%+.4f'%v for v in z),'/'.join(str(sum((t[1]>0)-(t[1]<0)==i for t in terms))for i in (1,-1,0)),'%+.3f'%(sum(big)*25/len(keys)),*[round(max(float(r[k]) for r in raw),3) for k in ('time','rss')],sum(r['valid']!='1' for r in raw))
  if detail and arm not in ['v27b','v20']:
   rng=random.Random(131);samples=sorted(25*st.mean(rng.choices(av,k=len(av))) for _ in range(10000))
   v=sorted((st.mean(z),k)for k,z in grouped.items())
   print('95% CI',round(samples[249],4),round(samples[9749],4),'worst/best',v[0],v[-1],'min/max without one',*(round(25*(sum(av)-u)/(len(av)-1),4)for u in (max(av),min(av))))
if __name__=='__main__':
 for p in sys.argv[1:]:
  if p!='-d':report(p,'-d' in sys.argv)
