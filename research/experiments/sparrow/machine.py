"""Check if aggregate score follows runtime or memory within an era.
Within each test and era, compare resource changes to the deviation in
score. Remove version means too to target fluctuations within a run."""
from predict import *
def flatten(x):return [z for q in x for z in q]
def centered(x):
 mu=sum(flatten(x))/len(x)/len(x[0])
 a=[sum(z)/len(z)for z in x]
 b=[sum(z)/len(x)for z in zip(*x)]
 return [[u-a[i]-b[j]+mu for j,u in enumerate(row)]for i,row in enumerate(x)]
def analyze(start,end):
 r=[q.split() for q in (d/'runs.tsv').read_text().splitlines()[start:end]]
 keys=[z[1]for z in r];total=[float(z[2]) for z in r];m=[list(csv.DictReader((d/(s[0]+'.csv')).open()))for s in r]
 read=lambda name:[[float(z[name])for z in p]for p in m]
 x=read('time_ms');p=read('points');h=read('mem_mb')
 y=centered(p);v=flatten(y)
 print(keys[0],keys[-1],len(r),'versions',len(v),'judge results',sum(t<4500 for t in flatten(x)),'under 4500ms')
 print('metric        corr totals  within  slope/1000  score SE versions  SE tests')
 for lab,q,mul in [('ms',x,1000),('capped ms',[[max(4500,t)for t in row]for row in x],1000),('low runtime',[[int(t<4500)for t in row]for row in x],1),('memory MB',h,1)]:
  means=[st.mean(row)for row in q];u=centered(q);z=flatten(u)
  if not cross(z,z):continue
  beta=cross(z,v)/cross(z,z);err=[[a*(b-beta*a)for a,b in zip(x0,y0)]for x0,y0 in zip(u,y)]
  def uncertainty(mat):
   sums=[sum(v)for v in mat]
   return mul*math.sqrt(cross(sums,sums)*len(sums)/(len(sums)-1))/cross(z,z)
  print('%-12s %+.3f  %+.3f  %+.5f  %.5f  %.5f'%(lab,corr(means,total),corr(z,v),beta*mul,uncertainty(err),uncertainty(zip(*err))))
 for cut in [4500,4400]:
  gap=[]
  for times,score in zip(zip(*x),zip(*p)):
   other=st.mean(t for w,t in zip(times,score)if w>=cut)
   gap.extend(t-other for w,t in zip(times,score)if w<cut)
  if len(gap)>1:print('below',cut,'n',len(gap),'case residual %+.5f SE %.5f measured at test level'%(st.mean(gap),st.stdev(gap)/len(gap)**.5))
if __name__=='__main__':
 for a,b in [(0,22),(22,51),(22,9999)]:analyze(a,b)
