import statistics as st,csv,sys
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
def show(records):
 print('comparisons',len(records))
 def summary(v):
  return '%+.3f (%.3f)'%(st.mean(v),st.stdev(v)/len(v)**.5)if len(v)>1 else str(v)
 a=[lst for lst in records if len(lst)==16]
 assert a and all(r[0]==0 for r in a)
 for key in (1,2,4,8):
  print(key,summary([st.mean(u for i,u in enumerate(r)if i&key)-st.mean(u for i,u in enumerate(r)if not i&key)for r in a]))
 print(' '.join('%d %+.3f'%(i,st.mean(x))for i,x in enumerate(zip(*a))))
if __name__=='__main__':
 for tag in sys.argv[1:]:
  if tag=='judge':
   groups=[list(map(float,x.split()[1:]))for x in (d/'meter4.tsv').read_text().splitlines()]
   show([g[::2]for g in groups]);continue
  data=list(csv.DictReader((d/(tag+'.csv')).open()))
  assert data and all(float(x['points'])>0 for x in data)
  cnt=0;cache=0;records=[]
  for r in data:
   if not r['name'].startswith('windbreak:'):continue
   text=(b/tag/(r['case']+'_'+r['name']+'.log')).read_text().splitlines()
   log=next(l.split()for l in text if l.startswith('wind '))
   a,k=map(int,log[-2:]);cnt+=a;cache+=k
   if int(log[1])&32:continue
   vals=next((l.split()for l in text if l.startswith('steps ')),None)
   if vals and int(vals[5])>10:records.append(list(map(float,vals[6::2])))
  print('total',len(data),'exact window tests',cnt,'stored charges checked',cache)
  assert cnt and cache
  show(records)
