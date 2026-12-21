from release_pairs import *
b=Path('bin/sparrow')
def report(tags):
 stat=defaultdict(list)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   k=r['name']
   if not k.startswith('bond:'):continue
   assert float(r['points'])>0 and float(r['time'])<3,(t,r)
   f=b/t/(r['case']+'_'+k+'.log')
   a=next(l.split()[1:]for l in f.read_text().splitlines()if l.startswith('bond '))
   mode,it,ac,verified=map(int,a[:4]);mass=float(a[4])
   assert int(k.split(':')[1])==mode and it>=ac>=0 and verified>=0 and mass>=0
   if mode&65536:assert verified>0
   stat[k].append([it,ac,verified,mass])
 print('runs',sum(map(len,stat.values())),'price checks',sum(r[2]for a in stat.values()for r in a))
 if not any(int(k.split(':')[1])&65536 for k in stat):
  assess(tags,['dunlin_min','v36d','v38_original','starling_min','dipper_min','robin_min','coot_min','egret_min','drongo_min','kiwi_min']+sorted(stat))
if __name__=='__main__':report(sys.argv[1:])
