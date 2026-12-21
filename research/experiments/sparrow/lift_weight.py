from resample import *
ref=['dunlin','spinnaker','v38_original','v36d']
def evaluate(start,end,tags):
 a=order0();keys=[v for v in list(a)[start:end]if v not in ref]
 assert len(a)>=end
 y=[a[k]for k in keys];g=fields(tags,keys)
 allrows=defaultdict(list)
 for name in tags:
  source=next(iter(fields([name],keys).values()))
  control=panel(name,ref)
  if name.startswith('observe'):
   source=dict(zip(dict.fromkeys(r['case']for r in csv.DictReader((d/(name+'.csv')).open())if r['name'].startswith('observe_')and r['name'][8:]in keys),source))
  else:source=panel(name,keys)
  assert len(source)==len(control)==25 and set(source)==set(control)
  gap=[25*(control[k]['dunlin'][0]-st.mean(control[k][v][0]for v in ref[1:]))for k in source]
  rank=[t/25-.50 for t in ranks(gap)]
  z={'observeL':'bondL','observeM':'juniperM'}.get(name,name)
  for i,v in enumerate(source.values()):
   score=[v[k][0]for k in keys];avg=st.mean(score)
   allrows[z].append((rank[i],[(t-avg)*25 for t in score],ranks(score)))
 cells=list(allrows.values());n=len(cells);count=sum(map(len,cells));splits=[]
 for j in range(n):
  for r in combinations(range(1,n),j):
   t=[0,*r]
   if sum(len(cells[i])for i in t)*2==count:splits.append((t,[i for i in range(n)if i not in t]))
 print('versions',len(y),'from',keys[0],'to',keys[-1],count,'cases',len(splits),'splits with equal sizes')
 print('method   weight      CF r  rho    pairs    %      halves r / agreement')
 for ix,label in [(1,'score'),(2,'rank')]:
  for weight in [0,1,-1]:
   groups=[[sum((1+t[0]*weight)*t[ix][k]for t in row)for k in range(len(keys))]for row in cells]
   def mean(sel):return [sum(v[i]for i in sel)for v in zip(*groups)]
   r,rho,_,low,high,w,p=corrs(mean(range(n)),y)
   x=[];b=c=0
   for m,h in splits:
    u,v=mean(m),mean(h)
    f,j=concord(u,v);b+=f;c+=j;x.append(corr(u,v))
   print('%s   %-10s %+.3f %+.3f %8s %5.1f  %+.3f / %.1f'%(label,['plain','higher','lower'][weight],r,rho,w,p,st.mean(x) if x else 0,100*b/max(c,1)))
if __name__=='__main__':
 if len(sys.argv)>1:
  for u,v in [(22,50),(51,63),(63,75),(51,75)]:
   evaluate(u,v,sys.argv[1:])
 else:
  initial='rowanP rowanT juniperV juniperM wakeD wakeF bondC bondL observeL observeM'.split()
  evaluate(22,50,initial);evaluate(51,63,initial[-4:])
