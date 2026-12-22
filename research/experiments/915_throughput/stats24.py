import sys,statistics as st,csv,collections,random,math
def read(tag):
 d=collections.defaultdict(dict)
 for r in csv.DictReader(open(tag+'.csv')):
  key=(r['case'],r['seed'])
  assert float(r['points'])>0 and r['arm'] not in d[key]
  t=r['timing'].split()
  d[key][r['arm']]=float(r['points']),float(t[1]),int(t[7]),float(t[9])
 return d
if __name__=='__main__':
 d=read(sys.argv[1])
 if len(sys.argv)>2:
  for k,v in read(sys.argv[2]).items():
   for a,t in v.items():d[k][a]=t
 arms=sorted(set(a for v in d.values() for a in v))
 for a in arms:
  z=collections.defaultdict(list);time=[];over=0;zero=0
  for (c,s),v in d.items():
   if not {a,'base','rep'}<=set(v):continue
   p,start,it,end=v[a]
   z[c.split('/')[1][:3]].append(p-(v['base'][0]+v['rep'][0])/2)
   time.append(start);over+=end>2.001;zero+=it==0
  if not time: continue
  x=[st.mean(r) for r in z.values()]
  se=math.sqrt(sum(st.variance(r)/len(r) for r in z.values() if len(r)>1))
  print(a,len(time),'start/over/zero',round(st.mean(time),3),over,zero,'sum,se',round(sum(x),4),round(se,4),'wins',sum(q>0 for r in z.values() for q in r), ' '.join('%+.3f'%st.mean(z[f]) for f in sorted(z)))
