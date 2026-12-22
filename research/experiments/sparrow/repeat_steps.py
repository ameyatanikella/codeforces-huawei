from duels import *
from forecast_next import blueprint
def check(f):
 rows=read(['stepHold'+f]);meta,plan=blueprint(f)
 assert {p for t,p in rows}==set(meta)
 count=0
 for arm,old in [('equal_dunlin','equal'),('equal_kagu','equalNext')]:
  reference={p:g for (tag,p),g in read([old+f]).items()}
  diffs=[];matches=0;work=0
  for (tag,c),g in rows.items():
   x=reference[c][arm];r=g[arm]
   assert int(r['budget'])==int(x['budget'])==meta[c]['budget']
   a=b/tag/(c+'_'+arm+'.out');h=b/(old+f)/(c+'_'+arm+'.out')
   matches+=a.read_bytes()==h.read_bytes()
   for src in (a,h):
    trace=src.with_suffix('.log').read_text()
    n=int(next(line.split()[3]for line in trace.splitlines()if line.startswith('observe ')))
    assert n==plan[c];work+=n
   diffs.append(float(r['points'])-float(x['points']))
  print(f,arm,'same route',matches,'same score',diffs.count(0),'of',len(rows),'MAE',round(st.mean(map(abs,diffs)),7),'iterations',work//2)
  count+=matches
 return count
if __name__=='__main__':print('Total identical',sum(map(check,sys.argv[1:]or 'LM')))
