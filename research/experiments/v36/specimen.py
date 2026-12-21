"""An instance with a strict local maximum for any rerouting of six or fewer arcs."""
from pathlib import Path
import itertools,os,math,subprocess
base=Path(os.environ['D']);folder=Path('witness');folder.mkdir(exist_ok=True)
n=8;start=tuple(range(n));end=(0,2,4,6,1,3,5,7)
def links(w):return set(zip(w,w[1:]))
I=links(start);J=links(end);assert not I&J
def edge(x,y):return 95 if (x,y)in I else 100 if(x,y)in J else 0
def gain(p):return sum(edge(x,y)for x,y in zip(p,p[1:]))
def points(g):return 100*math.exp(-44/100)*(g+200)/900
def show(p):return ' '.join(str(i+1)for i in p)+'\n'
pin=folder/'arc7.in';warm=folder/'arc7_initial.out';test=folder/'arc7_optimum.out'
lines=['8 1 100']+['25 1 1 1']*8+[' '.join(str(edge(i,j))for j in start)for i in start]+['0 0 0 0 0 0 0 0']*8+['0']+['1 8']*8
pin.write_text('\n'.join(lines)+'\n');warm.write_text(show(start));test.write_text(show(end))
if __name__=='__main__':
 bychanges=[-1]*8;choices=[0]*8
 for a in itertools.permutations(start):
  x=len(I-links(a));v=gain(a);bychanges[x]=max(bychanges[x],v);choices[x]+=1
  assert a==start or a==end or v<gain(start)
 print('broken counts, gain optima',choices,bychanges)
 def rotations(p):return set(p[:i]+p[j:k]+p[i:j]+p[k:] for i,j,k in itertools.combinations(range(n+1),3))
 once=rotations(start)
 twice={u for q in once for u in rotations(q)}-{start}
 swap={start[:i]+start[j:j+1]+start[i+1:j]+start[i:i+1]+start[j+1:]for i,j in itertools.combinations(range(n),2)}
 four={start[:i]+start[k:l]+start[j:k]+start[i:j]+start[l:] for i,j,k,l in itertools.combinations(range(n+1),4)}
 print('attempted 0 2 1 3 ...',gain((0,2,1,3,4,5,6,7)))
 for a in [[start],once,swap,four,twice,[end]]:print('size, best G, best points',len(a),max(map(gain,a)),round(points(max(map(gain,a))),10))
 for i,k in enumerate([warm,test]):
  v=float(subprocess.check_output([base/'score',pin,k],text=True).split()[-1])
  print(k,v);assert abs(v-points(gain([start,end][i])))<1e-8
 for name in ['rapid','hist','fullhist']:
  out=folder/(name+'.out')
  with pin.open('rb')as fi:
   t=subprocess.run([base/name,warm],stdin=fi,env=dict(os.environ,ROUTE_TL='.008',SAVE=str(out)),capture_output=True,text=True,check=True)
  assert out.read_text().split()==test.read_text().split()
  print(name,t.stdout.strip())
