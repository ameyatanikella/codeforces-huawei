from paired import *
b=Path('bin/sparrow')
def names():
 return [0,2050,2060]+list(range(1,13))+[k+j for k in [16,32] for j in [1,2,3,5,8,10,11,12]]+[k+j for k in [64,128,256,512,1024]for j in [2,11]]
def summary(tags):
 groups=stack(tags,'dunlin_min')
 byMode=defaultdict(list)
 for (tag,case),scores in groups.items():
  for name in scores:
   if not name.startswith('rowan_live:'):continue
   lines=(b/tag/(case+'_'+name+'.log')).read_text().splitlines()
   m,it,ac,n,t=map(int,next(x for x in lines if x.startswith('rowanLive ')).split()[1:])
   assert m==int(name.split(':')[1]) and 0<=ac<=it and n>=0 and t>=0
   if not m:assert n==t==0
   byMode[m].append((it,ac,n,t))
 print('mode stepsM acceptedK decisionsK offers/decision')
 for m in [0,2,5,8,11,18,27,66,130,258,514,1026,2050,2060]:
  if m not in byMode:continue
  i,a,n,t=map(st.mean,zip(*byMode[m]))
  print('%5d %6.2f %7.2f %6.2f %5.2f'%(m,i*1.e-6,a*.001,n*.001,t/max(n,1)))
 def compare(a,b):
  delta=[]
  for r in groups.values():
   def get(z):return [r['rowan_live:'+str(x)]for x in z if 'rowan_live:'+str(x)in r]
   if len(get(a))==len(a)and len(get(b))==len(b):delta.append(25*(st.mean(get(a))-st.mean(get(b))))
  if len(delta)>1:print(a,b,len(delta),'%+.3f (%.3f)'%(st.mean(delta),st.stdev(delta)/math.sqrt(len(delta))))
 for q in [[0],[2050,2060],[1026,1035],[1,10],[3,12],[18,27],[34,43],[5,8]]:compare([2,11],q)
if __name__=='__main__':summary(sys.argv[1:])
