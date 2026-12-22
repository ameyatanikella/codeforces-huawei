from pathlib import Path
import sys,os,subprocess as sp,shutil
d=Path(__file__).parent
b=Path('bin/kestrel915')
def change(s,old,new):
 assert s.count(old)==1,(old,s.count(old))
 return s.replace(old,new)
def build(name,z,release=False):
 raw=b/(name+'.cpp')
 raw.write_text(z)
 if release:
  sys.path.insert(0,'research/experiments/sparrow')
  import dictionary as light
  light.b=b
  light.squeeze(name,z,565,67200)
  raw=b/(name+'_min.cpp')
  assert raw.stat().st_size+raw.read_bytes().count(b'\n')<=65536
  lex=Path('research/experiments/sparrow/lexcmp.py').read_text().replace('bin/sparrow',str(b))
  sp.run([sys.executable,'-c',lex,name],check=True)
 sp.run(['g++-16','-std=c++23','-march=native','-O3',raw,'-o',b/name],check=True)
 if release:
  for src,dst in [(raw,Path('versions/compact')/(name+'.cpp')),(b/(name+'.cpp'),Path('research/sources/former_names')/('solver_'+name+'.cpp'))]:
   with dst.open('xb') as f:f.write(src.read_bytes())
 print('built',name,flush=True)
def base():
 return Path('research/sources/former_names/solver_kagu.cpp').read_text()
def bridge(z):
 z=change(z,'static bool chainStep', '''// Rank possible closing edges after removing a short chain.
struct Splice{
 int right[505],left[505];
 void sample(const State&s){
  double a[505],b[505];
  fill_n(a,N,-1e9);fill_n(b,N,-1e9);
  for(int i=0;i<N;i++){
   int x=i?s.p[i-1]:N,u=s.p[i];
   for(int j=i+1;j<=min(i+12,N);j++){
    int v=s.p[j-1],y=j<N?s.p[j]:N;
    unsigned e=junction[x][y],f=junction[x][u]+junction[v][y];
    double key=((e&524287)-.63*(f&524287))*.001*s.invQG-
        ((e>>19)-.63*(f>>19))*.000002-.023*scal*(j-i);
    if(key>a[u])a[u]=key,right[u]=v;
    if(key>b[v])b[v]=key,left[v]=u;
   }
  }
 }
} splice0;
static bool chainStep''')
 z=change(z,'   int k0=i>j?', '''   int k0=i>j?''')
 z=change(z,'    if(k==a||k==b)continue;', '''    if(t>=0&&gap==2){
     // Choose the other end of the piece by the edge it leaves behind.
     int q=side?s.pos[splice0.right[yj]]+1:s.pos[splice0.left[xi]];
     if((i<j?(side?q>j:q<i):(j<q&&q<i))&&abs(q-(side?j:i))<=16)k=q;
    }
    if(k==a||k==b)continue;''')
 z=change(z,'if((iters&8191)==0)updateCoalitions(s,rng);','if((iters&8191)==0)updateCoalitions(s,rng);\n    if(!(iters&4095))splice0.sample(s);')
 # Ensure mirrored indexing remains valid before proposals.
 z=change(z,'high=-1e20;','high=-1e20;splice0.sample(s);')
 return z
def pair(z):
 z=change(z,'  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  // The cuts on either side of the weak edge can both be selected by
  // preferred directed arcs. Only a cyclically ordered triple is a path.
  for(int x=0;x<min(3,limit);x++){
   int j=s.pos[PREF[u*24+x]&65535];
   if(j==g||j==g-1)continue;
   for(int y=0;y<min(3,n);y++){
    int k=s.pos[invQ[v][y]]+1;
    if(g<j?(k>j||k<g):(k>j&&k<g))
     options[tc++]={g,j,k};
   }
  }''')
 return z
def fast(z):
 z=change(z,'int trials=span?nextK:0;', 'int trials=span?(depth==prevDepth?20:10):0;')
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=base()
  for k in name.split('_'):z=globals()[k](z)
  build(name,z,'RELEASE'in os.environ)
