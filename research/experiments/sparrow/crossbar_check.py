from both import *
b=Path('bin/sparrow')
def report(tags):
 grp=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n=r['name'];c=r['case'];p=float(r['points']);assert p>0
   if not n.startswith('crossbar:'): continue
   line=next(h.split() for h in(b/t/(c+'_'+n+'.log')).read_text().splitlines()if h.startswith('crossbar '))
   calls,visits,updates,won,checks,adj,broad,nodes,added,msec=map(float,line[1:])
   assert nodes>=broad and nodes>=adj and calls>=updates>=won
   if int(n.split(':')[1])&4096:assert checks>=updates
   grp[t,c][int(n.split(':')[1])&4095]=[p,calls,visits/1000,updates,won,checks,adj,broad,nodes,25*added,1000*msec]
 print('cases',len(grp),'checks',sum(h[5]for r in grp.values()for h in r.values()))
 print('mode  diff  SE  W L calls visitsK changed records checked coupled swaps intervals rawGain25 ms')
 for m in sorted(next(iter(grp.values()))):
  vals=[g[m]for g in grp.values()]
  print('%4d %+.3f %.3f %2d %2d'%(m,*effect([z[m][0]-z[0][0]for z in grp.values()])[:4]),*('%.3f'%st.mean(k)for k in list(zip(*vals))[1:]))
if __name__=='__main__':report(sys.argv[1:])
