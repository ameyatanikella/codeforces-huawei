from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 costs=defaultdict(list);groups=defaultdict(list);modes=set();rows=0
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   n=r['name']
   if not n.startswith('quarry:'):continue
   assert 0<float(r['points']) and float(r['time'])<3
   row=(b/tag/(r['case']+'_'+n+'.log')).read_text().splitlines()
   z=next(t.split()for t in row if t.startswith('quarry '))
   _,mode,it,ac,cost,count=z
   mode=int(mode);assert int(n.split(':')[1])==mode and int(it)>=int(ac)>0
   assert 0<=float(cost)<1
   if not(mode&8192):assert int(count)>0 and float(cost)>0
   rows+=1;modes.add(n)
   costs[8192 if mode&8192 else mode&128].append(1000*float(cost))
   groups[tag,r['case']].append((mode,int(it)))
 print('complete sensitivity traces',rows)
 for g,v in sorted(costs.items()):print('cost category',g,'n',len(v),'median %.2f ms mean %.2f ms peak %.2f ms'%(st.median(v),st.mean(v),max(v)))
 if len(tags)>1:
  assess(tags,['dunlin_min','thrush_min','jay_min','bittern_min','v36d','v38_original','spinnaker']+sorted(modes))
  for mode in [0,1,2050,396,2079,8192]:
   v=[100*math.log(dict(a)[mode]/dict(a)[8192]) for a in groups.values()if mode in dict(a)]
   if v:print('log proposals percent',mode,'%.2f SE %.2f'%(st.mean(v),st.stdev(v)/len(v)**.5))
if __name__=='__main__':analyze(sys.argv[1:])
