from both import *
b=Path('bin/sparrow')
def report(tags):
 z=defaultdict(dict)
 for tag in tags:
  for r in csv.DictReader(open(d/(tag+'.csv'))):
   p=float(r['points']);assert p>0
   n=r['name'];c=r['case']
   if not n.startswith('glacier:'):continue
   i=int(n.split(':')[1])
   line=next(h.split()for h in (b/tag/(c+'_'+n+'.log')).read_text().splitlines() if h.startswith('ice '))
   it,ac,fan,ask,tried,test,won,paid=map(int,line[1:])
   assert it>=fan>=ask>=tried>=won+paid and ac>=won+paid
   assert test==(tried//128 if i&4096 else 0)
   z[tag,c][i&4095]=[p,100*math.log(it),100*math.log(ac),test,fan,ask,tried,won,paid,100*(won+paid)/ac]
 modes=sorted(next(iter(z.values())))
 assert all(sorted(u)==modes for u in z.values())
 print(len(z),'cases',sum(row[3]for a in z.values()for row in a.values()),'full validations')
 print('mode v0 SE vMatched SE W L logIt% logAc%  fan  explore  tried  repairs  direct  share%')
 for i in modes:
  j=i&28
  if j not in modes:j=0
  rows=[u[i] for u in z.values()]
  def contrast(j):
   return list(zip(*[[a-b for a,b in zip(u[i],u[j])]for u in z.values()]))
  p,t,a=contrast(j)[:3]
  print('%4d %+.3f %.3f %+.3f %.3f %2d %2d %+.1f %+.1f'%(i,*effect(contrast(0)[0])[:2],*effect(p)[:4],st.mean(t),st.mean(a)),*('%.1f'%st.mean(u)for u in list(zip(*rows))[4:]))
if __name__=='__main__':report(sys.argv[1:])
