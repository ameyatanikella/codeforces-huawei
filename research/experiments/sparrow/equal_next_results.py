from progress_results import *
def compare(tags):
 a=order0();keys=list(a)[63:90];y=[a[k]for k in keys]
 timed=collect(tags,'observe_');fixed=collect(tags,'equal_')
 print('same inputs, same prior proposal targets. Versions',keys[0],keys[-1])
 for t in tags:
  for c,v in fixed[t].items():
   assert set(v)==set(timed[t][c])==set(keys)and len(set(s['steps'] for s in v.values()))==1
 def measure(table,key,rank=False):
  values=[]
  for t in tags:
   rows=[[c[k][key]for k in keys]for c in table[t].values()]
   if rank:rows=[ranks(r)for r in rows]
   values.append(list(map(st.mean,zip(*rows))))
  return values
 out={}
 print('metric                 corr     rho   pairs   omit-one   split r  panel r')
 for h,v,name in [(timed,'steps','speed'),(timed,'walk','timed'),(timed,'finish','polished'),(fixed,'walk','equal'),(fixed,'late','late fixed')]:
  for rank in ([False]if v=='steps'else[False,True]):
   g=measure(h,v,rank);x=list(map(st.mean,zip(*g)))
   a,b,_,lo,hi,pairs,p=corrs(x,y)
   lab=name+(' rank'if rank else '');out[lab]=x
   print('%-22s %+.3f %+.3f %8s %+.3f %+.3f'%(lab,a,b,pairs,lo,hi),
    '%+.3f'%corr(g[0],g[-1])if len(g)>1 else '-',
    *['%+.3f'%corr(z,y)for z in g])
 if len(tags)>1:
  with (d/'equalNext90.csv').open('w')as f:
   w=csv.writer(f);w.writerow(['version','official']+list(out))
   for j,k in enumerate(keys):w.writerow([k,y[j]]+[z[j]for z in out.values()])
if __name__=='__main__':compare(sys.argv[1:])
