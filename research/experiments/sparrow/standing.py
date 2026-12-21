from scores import *
def evaluate(keys):
 runs=[r for v,r in scores.items() if len(r)==25 and sum(r)>912.54 and v not in keys]
 avg=list(map(s.mean,zip(*runs)));sd=list(map(s.stdev,zip(*runs)))
 print('solver  points win loss mean z  med z  trim  best and worst')
 for k in keys:
  q=scores[k]
  if len(q)!=25:continue
  z=[(x-y)/max(.007,j)for x,y,j in zip(q,avg,sd)]
  w=[x-y for x,y in zip(q,avg)]
  print('%-14s %7.3f %2d %2d %+5.2f %+5.2f %+5.2f %+6.3f %+6.3f'%(k,sum(q),sum(v>.001 for v in w),sum(v<-.001 for v in w),s.mean(z),s.median(z),s.mean(sorted(z)[3:-3]),max(w),min(w)))
if __name__=='__main__':
 keys=['spinnaker_g23','v38_original_g23','v36d_g20']+[r.split('\t')[1]+'_g23'for r in (d/'runs.tsv').read_text().splitlines()]+sys.argv[1:]
 evaluate(keys)
