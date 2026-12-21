from pathlib import Path
import os,subprocess,csv,statistics as st,concurrent.futures as cf,collections as co
root=Path(os.environ["D"]);orders=co.defaultdict(list)
for r in csv.DictReader(open('grid1.csv')):
 if r['file'].startswith('study') and r['valid']=='1':
  orders[r['file']].append((float(r['points']),r['arm']))
def run(k):
 if int(k.split('_N')[1])<180:return 0
 p=root/k.split('_')[0]/(k+'.in')
 a=next((root/'ledger').glob(k+'_trellis*.bin'))
 out=root/'features'/(k+'.bin')
 choice=sorted(orders[k],reverse=True)[:10]
 subprocess.run([root/'learnfeat',a]+[root/'grid1'/(k+'_'+t+'.out')for f,t in choice],stdin=p.open('rb'),stdout=out.open('wb'),check=True)
 return out.stat().st_size
(root/'features').mkdir(exist_ok=True)
with cf.ThreadPoolExecutor(6)as w:print('bytes',sum(w.map(run,sorted(orders))))
