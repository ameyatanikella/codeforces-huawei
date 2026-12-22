"""Reweight independent releases or blocks, never individual pairs."""
from pathlib import Path
import csv,random,sys,statistics as st,math
d=Path(__file__).parent
def test(file,keys):
 rows=list(csv.DictReader((d/(file+'.csv')).open()))
 for key in keys:
  if key not in rows[0]:continue
  p=[float(v[key])for v in rows];t=[float(v['actual'])for v in rows]
  pairs=[(i,j,b-a,t[j]-t[i])for i,a in enumerate(p)for j,b in enumerate(p[:i])if t[i]!=t[j]]
  def rates(z):
   total=sum((1. if v*l>0 else .5 if not v else 0.)for i,j,v,l in z)
   return total/len(z)
  small=[q for q in pairs if abs(q[3])<=.15]
  blocks=(len(t)+2)//3
  passed=[[0.]*blocks for _ in range(blocks)]
  den=[[0.]*blocks for _ in range(blocks)]
  for i,j,q,v in pairs:
   a=i//3;b=j//3
   passed[a][b]+=1 if q*v>0 else .5 if q==0 else 0
   den[a][b]+=1
  rng=random.Random(8927004);boot=[]
  for it in range(2500):
   draw=rng.choices(list(range(blocks)),k=blocks)
   hits=sum(passed[i][j]for i in draw for j in draw);all0=sum(den[i][j]for i in draw for j in draw)
   if all0:boot.append(hits/all0)
  boot.sort()
  print(key,'all, lower and upper block bootstrap, close pairs',len(small),*[round(x,3)for x in (rates(pairs),boot[62],boot[-63],rates(small))])
if __name__=='__main__':
 test(sys.argv[1],sys.argv[2:]or ['joint','raw_on_record','progress','wins','fixed','mix'])
