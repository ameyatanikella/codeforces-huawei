from bench import *
for g in sys.argv[2:] or ['']:
 ns=[0]*12;nums=[0]*12;span=[0]*12;total=it=acc=runs=0
 for p in (B/sys.argv[1]).glob(g+'*_micro.out.log'):
  for line in p.read_text().splitlines():
   if line.startswith('time'):
    a,b,c,d=map(float,line.split()[1:]);total+=b-a;it+=c;acc+=d;runs+=1
   if line.startswith('micro'):
    for i,s in enumerate(line.split()[1:]):
     u,v,w=map(int,s.split('/'));ns[i]+=u;nums[i]+=v;span[i]+=w
 if not total:continue
 print(g,runs,round(it/total/1e6,2),'M/s',round(acc/it*100,2),'% accept',round(ns[8]*32/31*1e-7/total,2),'% chain',round(ns[8]/nums[8],1),'ns/root',round(100*span[8]/nums[8],2),'% win')
 print('per-chain',*[round(m/nums[7],2)for m in nums[:7]],'turn',round(100*ns[2]/ns[7],2),round(ns[2]/nums[2],1),'ns',round(span[2]/nums[2],1),'len reverse',round(100*ns[3]/ns[7],2))
