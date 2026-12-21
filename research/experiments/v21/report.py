import statistics as st,csv,sys,math,collections as co
def stats(f):
 rows=list(csv.DictReader(open(f)))
 score=co.defaultdict(lambda:co.defaultdict(list))
 for r in rows:
  score[r['arm']][r['family'],r['file'],r['seed']].append(float(r['points']))
 print(f,len(rows),'invalid',sum(r['valid']!='1' for r in rows))
 base=score['v20']
 fams=sorted(set(k[0] for k in base))
 print('arm | n | 25 equiv | % ± se | wins | '+' | '.join(fams))
 for a,vs in score.items():
  if a=='v20':continue
  vals=co.defaultdict(list);pts=co.defaultdict(list)
  for k in vs.keys()&base.keys():
   vals[k[:2]].append(st.mean(vs[k])-st.mean(base[k]))
   pts[k[:2]].append(st.mean(base[k]))
  d={k:st.mean(v) for k,v in vals.items()};x=list(d.values());n=len(x)
  if n<2:continue
  fac=100*n/sum(map(st.mean,pts.values()))
  print(f"{a:22} | {n} | {25*st.mean(x):+.3f} | {fac*st.mean(x):+.3f} ±{fac*st.stdev(x)/n**.5:.3f} | {sum(i>1e-8 for i in x)} | "+' | '.join('%+.3f'%(100*sum(v for k,v in d.items() if k[0]==fam)/max(1,sum(st.mean(v) for k,v in pts.items() if k[0]==fam))) for fam in fams))
if __name__=='__main__':
 for arg in sys.argv[1:]: stats(arg)
