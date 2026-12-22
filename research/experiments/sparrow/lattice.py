"""Identical-input, same trajectory test of adding missing prefix sets."""
from workshop import *
modes=[0,1,2,4,7,8,9,12,15,17,23,31,33,36,69]
def make(z,m=None,shadow=False):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 live=m is None
 assert live or not shadow
 ext=(d/'lattice.inc').read_text()
 conf=('int mode=0;long long found=0,audited=0,nodes=0,original=0,processed=0;int batch=0;'if live else 'static constexpr int mode='+str(m)+';')
 ext=ext.replace('CONF_LATTICE',conf)
 ext=ext.replace('VERIFY_PAIR','''for(int i=1;i<N;i++)for(int j=0;j<i;j++)if(i!=lookup(key[i]^key[j]))abort();'''if live else'')
 ext=ext.replace('VERIFY_LINK','''++found;
  if((mode&32768)&&!(found&63)){
   int seen[505]={};
   for(int h=0;h<k+2;h++)seen[p[b+offset][h]]++;
   for(int h=0;h<k;h++)seen[p[a+offset][h]]--;
   for(int h=0;h<N;h++)if(seen[h]!=(h==i||h==j))abort();
   ++audited;
  }'''if live else'')
 key=' void solve(State&s,double stop,int offset=0,double price=1.){'
 sub(key,ext+'\n'+key+'\n  if(mode)prepare();')
 point='   int q=0;\n   int ref=s.p[k],prior=k?s.p[k-1]:N;'
 ins=('   int before=y->count;original+=before;\n'if live else'')+'   extend(y,r,k,offset);\n'
 if live:ins+='   nodes+=y->count-before;processed++;\n'
 sub(point,ins+point)
 if shadow:
  sub('static bool CPU_BUDGET=false;','static bool CPU_BUDGET=false;\nstatic double excluded=0;')
  assert z.count('if(!CPU_BUDGET)return wall;')==2
  z=z.replace('if(!CPU_BUDGET)return wall;','if(!CPU_BUDGET)return wall-excluded;')
  # Observation-only runs always have an explicit Mac time setting.
  ml=','.join(map(str,modes))
  add='''
 void compare(State&s,double stop,int offset=0){
  if(CPU_BUDGET||!validOrder(s.p)||fullCost(s.p)>B)abort();
  int check=atoi(envs("MODE","0"))&32768;
  double start=elapsed();
  ++batch;
  State old=BEST;
  double oldf=BEST_F,normal=-1.;
  auto points=[](double f){return 100.*exp(f)/U;};
  for(int i:{MODES}){
   if(check&&i!=0&&i!=15)continue;
   BEST=old;BEST_F=oldf;
   mode=i?i|check:0;
   found=audited=nodes=original=processed=0;
   State z=s;
   double beg=elapsed();
   solve(z,beg+2.,offset);
   double spent=elapsed()-beg;
   if(!validOrder(z.p)||fullCost(z.p)>B||!validOrder(BEST.p)||fullCost(BEST.p)>B||z.F()+1e-9<s.F())abort();
   if(!i)normal=points(z.F());
   fprintf(stderr,"lattice %d %d %d %d %d %lld %lld %lld %lld %lld %.7f %.12f %.12f %.12f\\n",
    batch,i,(int)mirrored,n,offset,original,nodes,found,audited,processed,spent,points(s.F()),points(z.F()),points(z.F())-normal);
  }
  BEST=old;BEST_F=oldf;mode=0;
  excluded+=elapsed()-start;
  solve(s,stop,offset);
 }
'''.replace('MODES',ml)
  sub('\n};\n\nstatic Trellis net;',add+'\n};\n\nstatic Trellis net;')
  assert z.count('net.solve(')==3
  z=z.replace('net.solve(','net.compare(')
 elif live:
  sub(' T_START=chrono::steady_clock::now();',' net.mode=atoi(envs("MODE","0"));\n T_START=chrono::steady_clock::now();')
  sub(' fputs(buf.c_str(),stdout);',' fprintf(stderr,"nodes %lld %lld %lld %lld\\n",net.original,net.nodes,net.found,net.audited);\n fputs(buf.c_str(),stdout);')
 return z
if __name__=='__main__':
 for n in sys.argv[1:]:
  assert n in ('lattice','latcomp')
  save(n,safe(make(dunlin(),shadow=n=='latcomp')))
