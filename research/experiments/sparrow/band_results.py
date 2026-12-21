from release_pairs import *
b=Path('bin/sparrow')
def evaluate(tags):
 cells=defaultdict(dict)
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   n,c=r['name'],r['case']
   assert float(r['points'])>0
   rows=(b/tag/(c+'_'+n+'.log')).read_text().splitlines()
   line=next(l for l in rows if l.startswith('band '))
   width,call,steps,pop,moves,init,finish,t=map(float,line.split()[1:])
   assert int(n.split(':')[1])==width and call>0 and steps>0 and pop>0
   assert .37<=t<.47 and finish>=init
   s=float(r['points'])
   gain=25*s*(-math.expm1(init-finish))
   cells[tag,c][n]=(call/t,steps/t,pop/t,moves,gain,init,25*s)
 keys=sorted(next(iter(cells.values())))
 assert all(sorted(k)==keys for k in cells.values())and len(cells)==25*len(tags)
 assert all(len({v[-2]for v in C.values()})==1 for C in cells.values())
 print(len(cells),'same starting routes. Per second, average gain on 25, paired gain and SE vs O1 width 244')
 print('policy          scans  steps  population   accepts gain  diff SE W/L')
 for k in keys:
  v=[e[k]for e in cells.values()]
  q=[r[k][-1]-r['band_low:244'][-1]for r in cells.values()]
  print('%-14s %6.1f %7.0f %10.0f %.3f %+.4f %+.4f %.4f %d/%d'%(k,*[st.mean(x[i]for x in v)for i in range(5)],st.mean(q),st.stdev(q)/len(q)**.5,sum(x>1.e-6 for x in q),sum(x< -1.e-6 for x in q)))
 for k in [244,320,360]:
  print(k,'O3/O1 geometric speed and median',*[round(q,3)for i in [0,2]for q in (st.geometric_mean(r['band_high:'+str(k)][i]/r['band_low:'+str(k)][i]for r in cells.values()),st.median(r['band_high:'+str(k)][i]/r['band_low:'+str(k)][i]for r in cells.values()))])
if __name__=='__main__':evaluate(sys.argv[1:])
