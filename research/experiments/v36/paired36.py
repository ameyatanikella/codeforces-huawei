"""Report one paired effect, keeping related seeds in the same resampling unit."""
import math,random,csv,collections as co,statistics as st,sys,os
def calc(names,trial,base='v27b'):
 data=[];groups=co.defaultdict(list);panels=co.defaultdict(list)
 for g in names.split(','):
  samples=co.defaultdict(dict)
  for r in csv.DictReader(open(g+'.csv')):samples[r['file']][r['arm']]=r
  for case,rows in sorted(samples.items()):
   assert trial in rows and base in rows
   a=rows[trial];b=rows[base]
   x=float(a['points']);y=float(b['points']);d=x-y
   v=d/math.log1p(d/y)if d and min(x,y)>0 else y
   c=v*(int(b['cost'])-int(a['cost']))/int(b['B']);e=.002*v*(float(b['E'])-float(a['E']))
   data.append([d,d-e-c,c,e,x,y])
   group=case.split('_')[1] if '_N' in case else (g,case)
   groups[group].append(d);panels[g+'_'+case.split('_')[0]].append(d)
 tr=[st.mean(u)*25 for u in groups.values()]
 count=len(tr)
 r=random.Random(366001)
 mean=st.mean(tr);se=st.stdev(tr)/math.sqrt(len(tr))
 assert len(set(map(len,groups.values())))==1, 'unbalanced group counts'
 wlt=lambda v:[sum((d>1e-8)-(d<-1e-8)==k for d in v)for k in [1,-1,0]]
 win,loss,tie=wlt(tr)
 p=min(1.,2*sum(math.comb(win+loss,i)for i in range(min(win,loss)+1))/2**(win+loss))
 print(names,trial,base,'rows,groups',len(data),count,'Δ/G/C/E/treatment/base',*[round(25*st.mean(v),5)for v in zip(*data)],'SE',round(se,5))
 print('rows WLT',wlt([v[0]for v in data]),'groups WLT',win,loss,tie,'2-sided grouped sign p',format(p,'.3g'))
 print('panels',*[round(st.mean(u)*25,4)for k,u in sorted(panels.items())])
 z=sorted((r/25,k)for r,k in zip(tr,groups.keys()))
 print('worst, best',z[:2],z[-2:],'minimum w/o one',round((mean*count-max(tr))/(count-1),5))
 if os.getenv('QUICK'):return
 b=sorted(sum(r.choices(tr,k=count))/count for _ in range(20000))
 print('95% group bootstrap',round(b[499],5),round(b[19499],5))
if __name__=='__main__':calc(*sys.argv[1:])
