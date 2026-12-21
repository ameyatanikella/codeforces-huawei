from paired import *
from leader import by_panel
def summarize(tags,base):
 table=stack(tags,base);r=defaultdict(list);ctl=defaultdict(lambda:defaultdict(list))
 for (tag,c),x in table.items():
  if 'falcon_min' not in x:continue
  for k,y in x.items():
   if not k.startswith('fringe:'):continue
   f=Path('bin/sparrow',tag,c+'_'+k+'.log')
   z=next(l.split()for l in f.read_text().splitlines()if l.startswith('fringe '))
   it,ac,at,h,legal,w,g,partial,best,delta,spent,links=map(float,z[1:])
   row=[25*(y-x[base]),25*(y-x['falcon_min']),at,h,w,partial,best,1.e3*spent,links,delta]
   r[k].append(row)
   v=int(k.split(':')[1])
   target='passive' if v&16777216 else 'late' if v&64 else 'early' if v&16 else 'hard' if v&4096 else 'frequent' if v&1 else 'standard'
   ctl[target][tag,c].append(row)
 def avg(a):return [st.mean(v)for v in zip(*a)]
 def format0(name,obs):
  y=avg(obs)
  se=st.stdev(v[1]for v in obs)/math.sqrt(len(obs))
  s='%-16s %3d %+6.3f %+6.3f %.3f %5.1f %5.1f %5.1f %5.1f %4.2f %4.1f %5.1f %.4f'%(name,len(obs),*y[:2],se,*y[2:])
  return y[1]-.9*se,s
 print('method             n   primary Falcon SE  tried mixed used debt best ms links gain')
 for name,t in ctl.items():
  if len(t)>2:print(format0(name,[avg(v)for v in t.values()])[1])
 top=[format0(k,g)for k,g in r.items()if len(g)>4]
 for a,s in sorted(top,reverse=True)[:6]:print(s)
if __name__=='__main__':summarize(sys.argv[1:],by_panel(sys.argv[1:]))
