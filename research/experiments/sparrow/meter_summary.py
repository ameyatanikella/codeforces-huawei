"""Equal weights per input. Free case has no window terms."""
import csv,sys,statistics as st
from pathlib import Path
d=Path(__file__).parent
def report(p):
 tab=list(csv.DictReader(p.open(),delimiter='\t'))
 assert len(tab)==5 and len({x['mode']for x in tab})==5
 for x in tab:
  assert int(x['ok'])==1 and int(x['n'])==465
  assert int(x['iter'])//16384 in [int(x['groups']),int(x['groups'])+1]
  assert int(x['ms'])<5000 and int(x['KB'])<262144
 rows=[x for x in tab if x['mode']!='0']
 print('windowed groups',sum(int(x['groups']) for x in rows),'all',sum(int(x['groups'])for x in tab))
 for j in range(1,8):
  values=[float(x['change'+str(j)])for x in rows]
  print('%d avg %+.3f, scatter %.3f, positive %d/%d'%(j,st.mean(values),st.stdev(values),sum(a>0 for a in values),len(values)))
if __name__=='__main__':
 p=d/'meter3.tsv'
 if 'save'in sys.argv:
  inp=[l.split()for l in sys.stdin if l.strip()]
  keys='mode n arcs init seed_points iter ac groups'.split()+[t+str(j)for j in range(8)for t in ['change','se']]+'points ok ms KB'.split()
  assert len(inp)==5 and all(len(x)==len(keys) for x in inp)
  with p.open('x')as f:
   w=csv.writer(f,delimiter='\t');w.writerow(keys);w.writerows(inp)
 report(p)
