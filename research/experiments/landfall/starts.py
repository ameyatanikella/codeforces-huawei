"""Counterfactual comparison. Compare independent runs without choosing the
seeds after seeing their scores. Include all pairs, always retain max."""
from compare_seeds import rows,seeds
from collections import defaultdict
import csv,math,statistics as st,sys
from pathlib import Path
d=Path(__file__).parent
def measure(tag,reference,ref2):
 x=rows(tag);a=rows(reference);b=rows(ref2)
 fs=sorted({k for k,s in a['tempo']})
 assert len(fs)==50
 with (d/(tag+'_paired.csv')).open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['a','b','delta25','mean_half','premium','lo95','hi95','min_pair','max_pair','family_wins','family_losses'])
  for i,left in enumerate(sorted(x)):
   for right in sorted(x)[i:]:
    groups=defaultdict(list)
    for k in fs:
     base=st.mean([a['tempo'][k,j]for j in seeds]+[b['tempo'][k,j]for j in seeds])
     assert min([x[key][k,s]for s in seeds for key in [left,right]])>0
     v=[max(x[left][k,j],x[right][k,t])-base for j in seeds for t in seeds if j!=t]
     h=st.mean(x[arm][k,t]-base for arm in [left,right]for t in seeds)
     groups[k[:3]].append([st.mean(v),h,*v])
    v=[[st.mean(z)for z in zip(*a0)]for a0 in groups.values()]
    assert len(v)==25
    mean,half,*pair=map(sum,zip(*v))
    err=2.064*5*st.stdev(row[0]for row in v)
    r=[left,right,*[round(z,5)for z in [mean,half,mean-half,mean-err,mean+err,min(pair),max(pair)]],sum(z[0]>1e-7 for z in v),sum(z[0]<-1e-7 for z in v)]
    w.writerow(r);print(*r)
if __name__=='__main__':
 if len(sys.argv)==1:measure('halves','slots_A','delta_A')
 else:measure(*sys.argv[1:])
