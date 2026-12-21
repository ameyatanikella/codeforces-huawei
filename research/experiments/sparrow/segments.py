from aggregate import *
def flags(path):
 with path.open()as f:
  n=int(f.readline().split()[0])
  for _ in range(n):f.readline()
  g=f.readline();e=None
  for _ in range(2*n-1):e=f.readline()
  m=int(f.readline().strip())
  for _ in range(m):f.readline()
  widths=[(int(b)-int(a))/n for a,b in (f.readline().split() for _ in range(n))]
 return dict(mob=st.mean(widths),n=n,free=sum(w>.95 for w in widths)/n,pins=sum(w<.03 for w in widths)/n,edge=m/n)
def evaluate(root,tags,arms,base='spinnaker'):
 b=read(tags,base);m={k:flags(root/(k+'.in')) for k in b}
 for var,threshold in [('mob',[.15,.28,.5,.8,1.1]),('pins',[.04,.1,.2,1.1]),('edge',[.1,1.3,3.5,20]),('n',[240,390,480,501])]:
  lo=-1
  for hi in threshold:
   p={k:v for k,v in b.items() if lo<=m[k][var]<hi}
   lo=hi
   r=[stat(p,a,base) for a in arms]
   if p:print('%4s<%5s %2d:'%(var,hi,len(p)),*('%+.2f'%u[1] if u else '-' for u in r))
if __name__=='__main__':
 cfg={'B':('bin/sparrow/broad','broad1,inter1,isoB,chrB'),'M':('bin/stride/crestR3_100','initial,interM,isoM,chrM'),'X':('bin/sparrow/mixed','mix1')}
 if sys.argv[1]in cfg:root,tags=cfg[sys.argv[1]]
 else:root,tags=sys.argv[1].split('@')
 evaluate(Path(root),tags.split(','),sys.argv[2:],os.getenv('BASE','spinnaker'))
