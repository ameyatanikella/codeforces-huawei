"""Out-of-sample effects by component, with each input weighted equally."""
from lab import *
def compare(tags,arms):
 rows=read(tags)
 for s in tags:
  meta=json.load((g/s/'info.json').open());assert len(meta['inputs'])==25
  for n in arms:
   src=Path('versions/compact')/(n+'.cpp')
   if src.exists():
    assert digest(g/n)==meta['exes'][n] and digest(src)==digest(g/(n+'.cpp'))
 print('candidate totals in units of 25. Each panel, mean, SE, drop two, bill, risk, gain, better/worse than both')
 for n in arms:
  vs={s:[]for s in tags};bill=[];risk=[];above=below=0
  for (s,c),r in rows.items():
   x=r[n]
   deltas=[];bc=0;rc=0
   for y in (r['dunlin'],r['dunlin~']):
    v=float(y['points']);u=float(x['points']);d0=(u-v)
    deltas.append(d0)
    k=(u+v)/2 if abs(d0)<1e-8 else d0/math.log(u/v)
    bc+=-12.5*k*(int(x['cost'])-int(y['cost']))/int(x['budget'])
    rc+=-12.5*k*.002*(float(x['risk'])-float(y['risk']))
   vs[s].append(25*st.mean(deltas));above+=min(deltas)>1e-8;below+=max(deltas)< -1e-8
   bill.append(bc);risk.append(rc)
  w=sum(vs.values(),[])
  print(n,' '.join('%+.3f'%a for a in [*[st.mean(y)for y in vs.values()],st.mean(w),st.stdev(w)/math.sqrt(len(w)),st.mean(sorted(w)[:-2]),st.mean(bill),st.mean(risk),st.mean(w)-st.mean(bill)-st.mean(risk)]),above,below)
if __name__=='__main__':compare(sys.argv[1:]or ['confirm1a','confirm1b'],['base','dunlin01','dunlin02','dunlin03'])
