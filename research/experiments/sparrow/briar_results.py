"""Compare draw shapes and the two directions of feedback."""
from paired import *
b=Path('bin/sparrow')
def analyze(tags):
 a=stack(tags,'dunlin_min')
 record=defaultdict(list)
 for (tag,c),q in a.items():
  for nm,v in q.items():
   if not nm.startswith('briar:'):continue
   assert v
   k=int(nm.split(':')[1])
   line=next(t for t in (b/tag/(c+'_'+nm+'.log')).read_text().splitlines()if t.startswith('briar '))
   m,it,ac,n,checks,mass,drops,shifts,flow=map(float,line.split()[1:])
   assert m==k and 0<=n<=ac and ((k&4096)==0 or n==checks)
   assert mass>=.419999*n and mass<=1.840001*n and 0<=drops<=n and math.isfinite(shifts+flow)
   record[k].append([it,ac,n,checks,mass,drops,shifts,flow])
 print('briar valid',sum(map(len,record.values())),'transition checks',int(sum(v[3]for r in record.values()for v in r)))
 print('policy n stepsM acceptsK multiplier downhill% mean absolute change')
 for k in sorted(record):
  it,ac,n,checks,mass,drops,shifts,flow=map(sum,zip(*record[k]))
  print('%5d %3d %6.2f %6.2f %6.3f %5.1f %5.3f'%(k,len(record[k]),it/len(record[k])/1.e6,ac/len(record[k])/1.e3,mass/max(1,n),drops*100/max(1,n),shifts/max(1,n)))
 def key(k):return k if isinstance(k,str)else 'briar:'+str(k)
 def measure(label,i,j):
  vals=[]
  for q in a.values():
   if not all(key(t)in q for t in i+j):continue
   def score(arms):return st.mean(q[key(t)]for t in arms)
   vals.append(25*(score(i)-score(j)))
  if len(vals)>1:print('%-27s %3d %+.4f (%.4f) %d+'%(label,len(vals),st.mean(vals),st.stdev(vals)/len(vals)**.5,sum(x>0 for x in vals)))
 base=[0,1024,2048]
 for k in range(1,8):
  measure('law '+str(k)+' vs exp',[t+k for t in base],base)
 measure('shorter vs longer tail',[j+k for j in base for k in (1,2)],[j+k for j in base for k in (3,4)])
 x=[0,32,64,128,256,512,1024,2048,2,3,66,67]
 measure('allow vs reverse',[t+8 for t in x],[t+16 for t in x])
 measure('allow vs no change',[t+8 for t in x],[t&3079 for t in x])
 for v in ['v38_original','v36d','spinnaker','toucan_min','snipe_min','magpie_min',0,2,3,72,3072]:
  measure(str(v)+' vs Dunlin',[v],['dunlin_min'])
if __name__=='__main__':analyze(sys.argv[1:])
