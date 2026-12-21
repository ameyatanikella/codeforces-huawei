"""Three solvers with one common phase schedule. Loon uses the Skua gate.
Dunlin estimates how much gain is recovered for the work consumed in repair.
Scoter instead tries to install another edge of the same archived route."""
from skua import *
from gradient import combine
from spray import spray

def schedule0(z):
 return combine(z,dict(old='3',memoryRamp='1',rate='.72',target='1.82',fade='.058',
                        coal='6',rebate='.855',expiry='3',aversion='.30',
                        mirror='.385',lateFan='11',memoExtra='.024'))
def loon():return schedule0(skua())
def dunlin():return schedule0(spray(skua(),fixed=5))

def install(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 sub(' int next[505][16];',' int next[505][16],parent[505][16];')
 sub(' void indexRows(){',''' void indexRows(){
  for(int u=0;u<N;u++)fill_n(parent[u],count,-1);
  for(int u=0;u<N;u++)for(int i=0;i<count;i++)
   if(next[u][i]>=0)parent[next[u][i]][i]=u;''')
 a=z.index(' int parent[505][16],slot=')
 h=z.index(' struct Trio{',a)
 z=z[:a]+' int slot=0;bool active=false;\n'+z[h:]
 sub('int a=parent[v][t],b=recent.next[u][t]','int a=recent.parent[v][t],b=recent.next[u][t]')
 assert z.count('chronicle.index();')==2
 z=z.replace('chronicle.index();','')
 sub(' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;', ' int ref=-1;int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;')
 sub('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '  ref=(a>>56)*recent.count>>8;v=recent.next[u][ref];if(v<0)return false;')
 return z
def scoter(base=None):
 z=install(loon() if base is None else base)
 key='  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;'
 assert z.count(key)==1
 # A rotation at i,j,w installs u->v, y->order[w] and order[w-1]->x.
 # The second and third requests are independent. Neither skips a check.
 return z.replace(key,'''  if(ref>=0&&t>=2){
   int g=-1;
   if((t==2)==side){
    if(y!=N){int p=recent.next[y][ref];g=p<0?N:s.pos[p];}
   }else if(x!=N){int p=recent.parent[x][ref];g=p<0?0:s.pos[p]+1;}
   if(g>=0&&(i<j?(g<i||g>j):(j<g&&g<i)))w=g;
  }
'''+key)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert 'testBit('not in z and 'gradientMask'not in z and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
