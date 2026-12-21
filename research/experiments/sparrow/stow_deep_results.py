from release_pairs import *
b=Path('bin/sparrow')
def records(tags):
 totals=defaultdict(list)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n=r['name'];assert float(r['points'])>0
   if not n.startswith('stowDeep:'):continue
   lines=(b/t/(r['case']+'_'+n+'.log')).read_text().splitlines()
   launches,complete,solved,higher,late=map(int,next(l.split()[1:]for l in lines if l.startswith('project ')))
   z=next(l.split()[1:]for l in lines if l.startswith('stow '))
   mode,calls,done,changed,improved,total,cells,checks=map(int,z[:8])
   assert mode==int(n.split(':')[-1])
   assert calls>=launches>=complete>=solved>=higher>=late>=0 and done>=complete
   if mode&65536:assert done-complete+solved==checks,(r,z,complete,solved)
   totals[n].append([launches,complete,solved,higher,late,1000*float(z[-1]),checks])
 for k,a in sorted(totals.items()):
  print('%-16s %3d  attempted %5d complete %5d legal %5d better %5d late %4d  ms/case %6.2f verified %d'%(k,len(a),*map(sum,list(zip(*a))[:5]),st.mean(z[5]for z in a),sum(z[6]for z in a)))
if __name__=='__main__':records(sys.argv[1:])
