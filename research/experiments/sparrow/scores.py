import csv,statistics as s,collections,sys
from pathlib import Path
d=Path(__file__).parent
scores=collections.defaultdict(list)
for r in csv.DictReader(open('research/results/official_results.csv')):scores[r['version']].append(float(r['points']))
def summarize():
 a=[r for r in scores.values() if len(r)==25 and sum(r)>912.68]
 z=[r for r in scores.values() if len(r)==25 and 909<sum(r)<911.9]
 print(len(a),len(z),sum(map(max,zip(*a))))
 V='v0 spinnaker_g23 sparrow_g23 jackdaw_g23 rook_g23'.split()+sys.argv[1:];q=scores['spinnaker_g23']
 print(' # Score0  Gain    SD Potential Max  sp  spr  jak  rk')
 for i,y in enumerate(zip(*a)):
  avg=s.mean(y)
  print('%2d%7.3f %6.3f %4d %4d %4d'%(i+1,q[i],avg-scores[V[0]][i],s.stdev(y)*1000,(avg-s.mean(x[i]for x in z))*1000,(max(y)-avg)*1000),*['%3d'%round((scores[k][i]-avg)*1000) for k in V[1:]])
if __name__=='__main__':summarize()
