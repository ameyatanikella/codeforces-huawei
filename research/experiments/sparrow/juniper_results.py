from paired import *
b=Path('bin/sparrow')
def report(tags):
 p=stack(tags,'dunlin_min')
 stats=defaultdict(list);cases=0
 for (tag,case),scores in p.items():
  for name,val in scores.items():
   if not name.startswith('juniper_live:'):continue
   assert val>0 and math.isfinite(val),(tag,case,name,val)
   path=b/tag/(case+'_'+name+'.log')
   q=next(l for l in path.read_text().splitlines()if l.startswith('juniperLive '))
   mode,it,ac,roots,tries,used,choices,steps,wins,total,hits,checked=map(int,q.split()[1:])
   assert int(name.split(':')[1])==mode
   assert 0<=ac<=it and 0<=steps<=used<=tries<=total<=roots and 0<=wins<=total
   assert 0<=hits<=choices and 0<=checked<=choices
   if not mode:assert not choices
   if mode&16384 and not mode&8192:assert checked==choices
   stats[mode].append([it,ac,roots,tries,used,choices,steps,wins,total,hits,checked]);cases+=1
 print('valid instrumented',cases,'audited alternatives',sum(r[-1]for rows in stats.values()for r in rows))
 print('mode cases stepsM successesK revised%  win% hit%')
 for i in sorted(stats):
  if i not in [0,2,5,8,11,21,37,69,133,517,1029,2053,32773,65541]and i<16384:continue
  it,ac,roots,tries,used,choices,steps,wins,total,hits,checked=map(st.mean,zip(*stats[i]))
  print('%5d %d %.3f %.1f %.2f %.2f %.2f'%(i,len(stats[i]),it*.000001,wins*.001,100*steps/max(1,total),100*wins/max(1,total),100*hits/max(1,choices)))
 def pair(a,b):
  deltas=[]
  for v in p.values():
   def get(x):
    if isinstance(x,int):return v['juniper_live:'+str(x)]
    return v[x]
   try:deltas.append(25*(st.mean(get(i)for i in a)-st.mean(get(i)for i in b)))
   except KeyError:pass
  if len(deltas)>1:print(a,b,len(deltas),'%+.3f (%.3f)'%(st.mean(deltas),st.stdev(deltas)/len(deltas)**.5))
 for z in [[0],[69],['dunlin_min'],[133],[32773,65541],[4,6],[1,2,3],[8],[21,37]]:pair([5,11],z)
if __name__=='__main__':report(sys.argv[1:])
