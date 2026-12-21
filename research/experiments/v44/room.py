from panel import *
import math
def measure(tags):
 data=collections.defaultdict(lambda:collections.defaultdict(list))
 for tag in tags:
  meta=json.loads((b/tag/'manifest.json').read_text())
  if meta['input']!=str(b/'dev'):continue
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   if r['status']!='OK':continue
   arm=r['arm'];category='base' if arm in ('v38_original','repeat','counter')else('v36d'if arm=='v36d'else 'others')
   name=r['name'];et=b/tag/(name+'.'+str(meta['arms'].index(arm))+'.out')
   p=list(map(int,et.read_text().split()));r['e']=set(zip(p,p[1:]));r['v']=float(r['score'])
   data[name][category].append(r)
 groups=collections.defaultdict(list)
 for name,cat in sorted(data.items()):
    ctrl=cat['base'];extra=cat['others'];allrows=sum(cat.values(),[])
    if len(ctrl)<2:continue
    best=max(allrows,key=lambda r:r['v']);score=[r['v']for r in ctrl]
    ave=st.mean(score);gap=best['v']-ave
    loss=sum((best['v']-r['v'])*.5 for r in ctrl)/len(ctrl)
    n=int(name.split('_N')[1])
    pairs=[(r,e)for i,r in enumerate(ctrl)for e in ctrl[:i]]
    var=st.mean(len(r['e']-e['e'])for r,e in pairs)
    def mean(k):return st.mean(float(r[k])for r in ctrl)
    cost=(mean('cost')-float(best['cost']))*ave;risk=(mean('risk')-float(best['risk']))*ave*.002
    groups[name[:3]].append([ave,st.stdev(score),gap,var,gap-cost-risk,cost,risk])
 print('profile score stdev oracle distance quality cost risk')
 allout=[]
 for key,q in sorted(groups.items()):
    avg=[st.mean(x)for x in zip(*q)];allout.append(avg)
    print(key,*[f'{x:.3f}'for x in avg])
 print('sum',*[round(sum(z),4)for z in zip(*allout)])
if __name__=='__main__':measure(sys.argv[1:])
