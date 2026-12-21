from officialcomp import cases,val
from panel import csv,defaultdict,st
times=defaultdict(dict)
for v,i,t,m,x in list(csv.reader(open('research/results/official_results.csv')))[1:]:
 times[v.removesuffix('_g23')][int(i)]=int(t)
def diagnose(thresh):
 rows=[k for k,v in cases.items()if len(times[k])==25 and val(v)>=thresh and st.median(times[k].values())>4500]
 print(len(rows),'runs above',thresh)
 order=list(range(1,26))
 y=[st.mean(float(cases[x][j])for x in rows)for j in order]
 X=[];y0=[]
 for x in rows:
  r=[y[i-1]-float(cases[x][i])for i in order]
  s=[int(times[x][i]<4250)for i in order]
  X.append([a-st.mean(s) for a in s]);y0.append([a-st.mean(r) for a in r])
 # Remove fixed effects of both variant and judge case.
 b=[st.mean(v)for v in zip(*X)]
 def cross(a,b):return sum(i*j for i,j in zip(a,b))
 x2=[[v-k for v,k in zip(w,b)]for w in X]
 xy=[cross(x,y)for x,y in zip(x2,y0)]
 xx=[cross(x,x)for x in x2]
 if sum(xx)==0:return
 est=sum(xy)/sum(xx);sd=sum((prod-X*est)**2 for prod,X in zip(xy,xx))**.5/sum(xx)
 print('short tests',sum(times[x][i]<4250 for i in order for x in rows),'loss per short test %.5f SE %.5f'%(est,sd))
 for name in ('mr86','dunlin','kagu','kagu_repeat402987961','mr36'):
  affected=[i for i in order if times[name][i]<4250]
  print(name,len(affected),round(sum(y[i-1]-float(cases[name][i])for i in affected),4))
if __name__=='__main__':
 for v in (913,913.4,913.6):diagnose(v)
