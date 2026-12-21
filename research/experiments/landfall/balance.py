from paired_cpu import *
def calc(arm):
 allprof=defaultdict(list)
 for experiment,prior,compare in [('slots_A','delta_A','tempo'),('slots_B','slots_B','repeat')]:
  profiles=ensure(experiment,prior)
  x=rows(experiment); y=rows(prior)
  for f,j in profiles.items():
   v=[[data[label][f,key]for key in seeds]for data,label in [(x,arm),(x,'tempo'),(y,compare),(y,'eddy')]]
   assert min(map(min,v))>0
   t,b,c,e=v
   r=[a-(m+n)/2 for a,m,n in zip(t,b,c)]
   allprof[j].append([st.mean(r),min(t)-(min(b)+min(c))/2,*r,st.mean(t)-st.mean(e),st.mean(b)-st.mean(c),st.mean(t),.5*(st.mean(b)+st.mean(c)),min(t),.5*(min(b)+min(c))])
 assert len(allprof)==25 and all(len(v)==4 for v in allprof.values())
 vals=[[st.mean(c) for c in zip(*g)]for g in allprof.values()]
 totals=list(map(sum,zip(*vals)))
 se=5*st.stdev(x[0]for x in vals)
 return [arm,*map(lambda x:round(x,6),[*totals,totals[0]-2.064*se,totals[0]+2.064*se]),sum(x[0]>1e-7 for x in vals),sum(x[0]<-1e-7 for x in vals)]
if __name__=='__main__':
 with (p/'twocontrol.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['arm','delta25','delta_worst25',*seeds,'vs_Eddy','tempo_run_difference','candidate','tempo','candidate_worst','tempo_worst','lo95','hi95','wins','losses'])
  for k in ('channel','strait'):
   r=calc(k);print(*r);w.writerow(r)
