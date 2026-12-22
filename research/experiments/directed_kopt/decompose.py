"""Within-input decomposition of score deviations. All cases have the same weight."""
from regime_profile import *
def components():
 records=collect()
 data=defaultdict(list)
 for row in records:data[row['name']].append(row)
 ans=[]
 for tag,rows in data.items():
  meta=json.load((g/tag/'info.json').open())
  arms=[t for t in meta['tags']if t.startswith('pathlk')and t[6:].isdigit()and int(t[6:])>=26]+[q for q in ['dunlin','dunlin~','spoonbill','judge403035776']if q in meta['tags']]
  cases=defaultdict(dict)
  for z in csv.DictReader((f/(tag+'.csv')).open()):cases[z['id']][z['tag']]=z
  for r in rows:
   vs=[];x=attrs(tag)[r['idx']]
   for q in arms:
    a=cases[r['idx']][q];score=float(a['points']);cost=int(a['cost'])/int(a['budget']);risk=.002*float(a['risk'])
    gain=math.log(x['qsum']+float(a['gain']))
    vs.append([math.log(score),gain,-cost,-risk])
   mu=list(map(st.mean,zip(*vs)))
   dv=[[r['score']*(u-v)for u,v in zip(t,mu)]for t in vs]
   assert all(abs(sum(v[1:])-v[0])<.001 for v in dv)
   ans.append((r,dv))
 return ans
def showparts(q):
 def run(label,a):
  alts=[(v,len(vs))for row,vs in a for v in vs]
  def cov(i,j):return sum(v[i]*v[j]/n for v,n in alts)/len(a)
  sd=[math.sqrt(cov(i,i))for i in range(4)]
  win=[max(vs)for row,vs in a]
  v=list(map(st.mean,zip(*win)))
  print('%12s %3d'% (label,len(a)),'sd',*['%.3f'%s for s in sd],'cov%',*[round(100*cov(0,i)/cov(0,0))for i in range(1,4)],'best25',*['%+.3f'%(25*s)for s in v])
 run('all',q)
 for k,f in [('n',400),('density',2),('span',.45),('bill',.60),('risk',.13),('sd',.025)]:
  for label,rule in [('lo',False),('hi',True)]:
   run(k+' '+label,[(r,x)for r,x in q if (r[k]>f)==rule])
if __name__=='__main__':showparts(components())
