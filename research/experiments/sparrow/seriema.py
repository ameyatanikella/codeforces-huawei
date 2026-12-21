"""Separate allocation to quick repairs and short scans. A reuse
variant follows a shared path to its nearest differing transition."""
from hemlock import *
def seriema():
 return design(kagu(),dict(rescue='.86',ramp='.60',extension='1.98',depth='13',cuts='36'))
def grosbeak():
 return design(kagu(),dict(quick_archive='high',fan_archive='low',rescue='.81',
                           ramp='.76',movement='1.68',coal='7',relief='.914',cuts='34'))
def boundary(z,quick=False,both=True):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,t)
 sub('static int oldP=', '''// Substitute a broken link at the boundary of an intact path.
static inline int border(const State&s,int u,int ref,int dir){
 int at=s.pos[u];
 for(int k=0;k<10;k++){
  at+=dir;
  if(at<0||at>=N)break;
  int a=s.p[at],v=recent.next[a][ref];
  if(v!=s.at(at+1))return v<0?u:a;
 }
 return u;
}
static int oldP=''')
 if both:
  sub('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  int ref=(a>>56)*recent.count>>8;
  v=recent.next[u][ref];
  if(v==s.at(i)){
   u=border(s,u,ref,a&128?1:-1);
   i=s.pos[u]+1;v=recent.next[u][ref];
  }
  if(v<0)return false;''')
 if quick:
  sub('  v=recent.next[u][id];\n  if(v<0||s.at(x+1)==v){','''  v=recent.next[u][id];
  if(v==s.at(x+1)&&(r&4096)){
   u=border(s,u,id,r&8192?1:-1);
   x=s.pos[u];v=recent.next[u][id];
  }
  if(v<0||s.at(x+1)==v){''')
 return z
def fantail():return boundary(kagu(),True)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'envs("MODE"'not in z and 'hemlock.'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
