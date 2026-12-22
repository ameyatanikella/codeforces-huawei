from both import *
b=Path('bin/sparrow')
def report(tags):
 grp=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n=r['name'];c=r['case'];q=float(r['points']);assert q>0
   if not n.startswith('saddle:'):continue
   g=next(l.split()for l in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('saddle '))
   it,ac,offered,paired,tried,first,second,won,ok=map(int,g[1:])
   m=int(n.split(':')[1])
   assert won==first+second and offered>=paired>=tried and won<=ac
   if m&4096:assert ok==won//16
   grp[t,c][m&4095]=[q,100*math.log(it),100*math.log(ac),100*second/max(1,won),100*tried/max(1,offered),ok]
 print(len(grp),'cases',sum(h[-1]for a in grp.values()for h in a.values()),'full checks')
 print('mode  v0  se  win loss logIt% logAc% second% tried%')
 for k in sorted(next(iter(grp.values()))):
  p,t,w=map(list,zip(*[[a0-b0 for a0,b0 in zip(a[k],a[0])][:3]for a in grp.values()]))
  print('%4d %+.3f %.3f %2d %2d %+.1f %+.1f %.1f %.1f'%(k,*effect(p)[:4],st.mean(t),st.mean(w),*[st.mean(a[k][j]for a in grp.values())for j in [3,4]]))
if __name__=='__main__':report(sys.argv[1:])
