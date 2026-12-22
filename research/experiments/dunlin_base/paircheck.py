"""Compare judged and new local runs. Unit of comparison is a paired case.
Prefer changes with consistent movements, not single leaderboard snapshots."""
from lab import *
def show(name):
 entries=list(csv.reader((f/'official.tsv').open(),delimiter='\t'))
 by={a[1]:a[0]for a in entries}
 data={n:[float(a['points'])for a in csv.DictReader((f/(idx+'.csv')).open())]for n,idx in by.items()}
 data['dunlin']=[float(a['dunlin'])for a in csv.DictReader((f/(by[name]+'.csv')).open())]
 for n,y in data.items():
  if name==n:continue
  x=data[name];ds=[a-b for a,b in zip(x,y)]
  assert len(y)==len(x)==25
  ties=sum(abs(k)<1e-8 for k in ds);w=sum(k>1e-8 for k in ds)
  rng=random.Random(89053422)
  # Resample adjacent-family scenarios together as a sensitivity check.
  # No pairing is assumed in the ordinary case bootstrap.
  case=[sum(rng.choices(ds,k=25))for i in range(5000)]
  totals=[ds[i]+(ds[i+13]if i<12 else 0)for i in range(13)]
  family=[sum(rng.choices(totals,k=13))for i in range(5000)]
  print(name,'vs',n,w,25-w-ties,ties,'raw %+.4f median %+.4f no best %+.4f no worst %+.4f SE %.3f pair sensitivity %.3f'%(sum(ds),st.median(ds)*25,sum(ds)-max(ds),sum(ds)-min(ds),st.stdev(case),st.stdev(family)))
  print('largest 3 gains / losses',*[round(v,4)for v in sorted(ds)[-3:]],'/',*[round(v,4)for v in sorted(ds)[:3]])
if __name__=='__main__':show(sys.argv[1])
