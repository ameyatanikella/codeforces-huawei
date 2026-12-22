from both import *
def run(tags):
 z=defaultdict(dict)
 b=Path('bin/sparrow')
 for t in tags:
  for r in csv.DictReader(open(d/(t+'.csv'))):
   n=r['name'];c=r['case'];s=float(r['points'])
   assert s>0,(t,c,n)
   if not n.startswith('fireline:'):continue
   h=next(q.split()for q in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if q.startswith('fireline '))
   k=int(n.split(':')[1]);it,ac,reg,trig,tries,chk,paid,won=map(int,h[1:])
   assert it>=ac>0 and reg>=0 and trig>=tries>=paid+won and ac>=paid+won
   if k&4096:assert tries//64==chk
   z[t,c][k]=[s,math.log(it)*100,math.log(ac)*100,reg,trig,tries,chk,paid,won,(paid+won)*100/max(1,ac)]
 first=sorted(next(iter(z.values())))
 assert all(sorted(v)==first for v in z.values())
 print('n',len(z),'checked',sum(r[6]for a in z.values()for r in a.values()))
 print('mode     dSE W/L logIt logAc registered triggered tried checked direct chain percent')
 for m in first:
  values=[a[m] for a in z.values()]
  if 0 in first:
   diff,steps,wins=map(list,zip(*[[u-v for u,v in zip(a[m],a[0])][:3] for a in z.values()]))
   row=effect(diff)
   print('%4d %+6.3f %.3f %2d/%2d %+.1f %+.1f'%(m,*row[:4],st.mean(steps),st.mean(wins)),end=' ')
  else:print(m,end=' ')
  print(*['%.1f'%st.mean(x) for x in list(zip(*values))[3:]])
if __name__=='__main__':run(sys.argv[1:])
