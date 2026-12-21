"""Validate displacement price estimates and compare the full time budget."""
from release_pairs import *
b=Path('bin/sparrow')
def report(tags):
 q=defaultdict(list)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   k=r['name']
   if not k.startswith('expense:'):continue
   assert float(r['points'])>0 and float(r['time'])<3,(t,r)
   f=b/t/(r['case']+'_'+k+'.log')
   a=next(l.split()[1:]for l in f.read_text().splitlines()if l.startswith('expense '))
   mode,it,ac,ch,total=map(int,a[:5]);mass,dis=map(float,a[5:])
   assert int(k.split(':')[1])==mode and it>=ac>=0 and mass+1.e-5>=dis>=0 and total>=ch>=0
   if mode&65536:assert ch==int((total+63)/64)
   q[k].append([it,ac,ch,total,mass,dis])
 print('expense runs',sum(map(len,q.values())),'bills verified',sum(r[2]for a in q.values() for r in a))
 for k in sorted(q):
  if not any(r[2]for r in q[k])and k.split(':')[1] not in ['0','1024','8192','16384','17408','262144','263168']:continue
  it,ac,ch,total,mass,dis=map(st.mean,zip(*q[k]))
  print(k,len(q[k]),'steps M %.2f cost conflict %.4f'%(it/1.e6,dis/max(mass,1.e-9)))
 if q and all(int(k.split(':')[1])<65536 or int(k.split(':')[1])>131071 for k in q):
  assess(tags,['dunlin_min','v38_original','v36d','coot_min','egret_min','drongo_min','kiwi_min']+sorted(q))
if __name__=='__main__':report(sys.argv[1:])
