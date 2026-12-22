"""Keep the two primary controls side by side. Show the repeat of Kagu
separately to distinguish a best run from evidence for a different cap."""
from pathlib import Path
import math,csv,statistics as st,sys
from collections import defaultdict
from decimal import Decimal as D
from reported import tally
from leader import results,values,triplet
d=Path(__file__).parent
def effect(x):
 assert len(x)>=2
 w=sum(i>1e-8 for i in x);l=sum(i< -1e-8 for i in x);n=len(x)
 return (25*st.mean(x),25*st.stdev(x)/n**.5,w,l,n-w-l)
def obs():
 base={v:(sid,score,list(map(float,values(sid))))for score,v,sid in results()}
 g=[r for r in csv.DictReader(open('research/results/official_results.csv'))if r['version']=='kagu_repeat402987961_g23']
 g.sort(key=lambda r:int(r['test']))
 assert [int(r['test'])for r in g]==list(range(1,26))
 base['kagu_repeat']=('402987961',tally([r['points']for r in g],'913.524'),[float(r['points'])for r in g])
 return base
def judge():
 base=obs()
 refs='dunlin kagu kagu_repeat'.split()
 with (d/'vs_dunlin_kagu.csv').open('w',newline='')as file:
  w=csv.writer(file)
  w.writerow(['solver','submission','total']+[a+'_'+h for a in refs for h in ('display_delta','paired_se','wins','losses','ties')])
  for v,(sid,y,z)in base.items():
   row=[v,sid,y]
   for h in refs:
    sid0,y0,z0=base[h];diff=[u-t for u,t in zip(z,z0)];_,e,n,l,t=effect(diff)
    row.extend([f'{y-y0:+.3f}',f'{e:.4f}',n,l,t])
   w.writerow(row)
 q=(d/'runs.tsv').read_text().splitlines()[-1].split()[1]
 for line in (d/'vs_dunlin_kagu.csv').read_text().splitlines():
  if line.split(',')[0]in ('solver','dunlin','kagu','kagu_repeat',q):print(line)
def local(tags):
 from duels import report
 report(tags)
if __name__=='__main__':
 if len(sys.argv)>1:local(sys.argv[1:])
 else:judge()
