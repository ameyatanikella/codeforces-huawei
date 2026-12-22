from common import *
import inspect
speeds=[.88,1.7,6.8,13.6]
def scale_trial():
 z=inspect.getsource(trial).replace('def trial(','def mixed_trial(')
 z=z.replace('str(tl),ROUTE_RNG','str(speeds[int(m)-1] if m else tl),ROUTE_RNG').replace('tl*3+6','tl*6+6')
 ns=globals()
 exec(z,ns)
 ns['mixed_trial']('lkbudget','nine',0,['dunlin:'+str(i+1)for i in range(len(speeds))]+['pathlk01'],3.4)
def results():
 report(['lkbudget'])
 d=read(['lkbudget'])
 for tag in ['dunlin:1','dunlin:2','dunlin','dunlin:3','dunlin:4']:
  v=[z[tag]for z in d.values()];a=[float(x['elapsed'])for x in v]
  print(tag,'runtime',st.mean(a),max(a))
if __name__=='__main__':
 scale_trial();results()
