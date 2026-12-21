from bench import *
def summarize(root,coll):
 data=collections.defaultdict(lambda:[0]*10)
 ns=[0]*4
 for p in (B/'methods').glob(root+'*_method.out.log'):
  for line in p.read_text().splitlines():
   if not line.startswith('m '):continue
   q,*v=map(int,line.split()[1:]);mode=q>>10;f=(q>>8)&3;t=(q>>5)&7;c=q&31
   if not t or t>3 or q>=3072:continue
   fields=dict(stage=str(f),family=['','quick','fan','other'][t],old=('old' if c&1 else 'row') if t!=3 else '-',coal=('block' if c&2 else 'ran') if t!=3 else '-',root=['any','active','bad'][c>>2]if t!=3 else '-',method=['direct','repair','lift'][mode])
   k=' '.join(fields[a]for a in coll.split(','))
   data[k]=[a+b for a,b in zip(data[k],v)];ns[f]+=v[4]
 print(root,coll,'tries(M) us/try share viable% chain% acc% touched/acc new% stay(%) born(%) reach/s settled/s')
 stats=list(zip(*data.values()))
 su=list(map(sum,stats))
 for k,(n,m,r,d,dt,b,g,a,s,y)in sorted(data.items()):
  if not n:n=1
  print('%-20s'%k,*('%6.2f'%v for v in [n/1e6,dt*16e-3/n,100*dt/max(1,su[4]),100*m/n,100*r/n,100*d/n,b/max(1,d),100*g/max(1,b),100*s/max(1,su[8]),100*y/max(1,su[9]),1.e9*y/(max(1,dt)*16),1.e9*s/(max(1,dt)*16)]))
if __name__=='__main__':
 for k in sys.argv[2:] or ['stage,family','family,old,coal','root','method']:summarize(sys.argv[1],k)
