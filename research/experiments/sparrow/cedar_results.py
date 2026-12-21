from paired import *
b=Path('bin/sparrow')
def modes():
 x=[0,1,2,3,4,8,16,32,64,96,128,256,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,524288,1048576,2097152]
 x.extend(a+h for a in [128,256,512,1024,2048,4096,8192]for h in [4,8,96])
 x.extend([128+256,128+512,128+1024,512+256,96+128+256,96+128+512,96+256+1024,96+512+256,128+2048,128+4096])
 return list(dict.fromkeys(x))
def report(tags):
 p=stack(tags,'loon_min')
 times=[];mass=[];logs=[]
 for (tag,case),scores in p.items():
  for name in scores:
   if not name.startswith('cedar_live:'):continue
   raw=(b/tag/(case+'_'+name+'.log')).read_text().splitlines()
   line=next(t for t in raw if t.startswith('cedar '));_,k,it,ac,tick,arcs,m,f,q=line.split()
   assert int(name.split(':')[1])==int(k) and 0<=int(ac)<=int(it)
   if int(k)&2097152:assert int(arcs)==0;continue
   if not int(arcs):logs.append(case);continue
   times.append(1000.*float(q))
   if not int(k)&(2048|4096):mass.append(float(m))
 if times:print(len(times),'builds',len(logs),'no build','time ms %.2f max %.2f'%(st.mean(times),max(times)),'probability per vertex %.3f'%st.mean(mass))
 def check(x,y):
  diffs=[]
  for r in p.values():
   a,b0=[[r['cedar_live:'+str(j)] if j>=0 else r['loon_min'] for j in v if j<0 or 'cedar_live:'+str(j)in r]for v in [x,y]]
   if len(a)==len(x)and len(b0)==len(y):diffs.append(25*(st.mean(a)-st.mean(b0)))
  if len(diffs)>1:print(x,y,len(diffs),'%+.3f (%.3f)'%(st.mean(diffs),st.stdev(diffs)/len(diffs)**.5))
 check([0,4,8],[2048,2052,2056])
 check([0,4,8],[4096,4100,4104])
 check([0,4,8],[128,132,136])
 check([0,4,8],[1048576])
 check([0,4,8],[-1])
 check([0,4,8],[16])
 check([1048576],[2097152])
 check([2097152],[-1])
if __name__=='__main__':report(sys.argv[1:])
