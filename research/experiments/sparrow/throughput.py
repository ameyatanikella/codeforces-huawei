from ship import *
def timed(s,id='baseline',duration=4.75):
 s=s[:s.index('// A beam over arbitrary')] + s[s.index('int main(){'):]
 s=s[:s.index(' readAll();',s.index('int main(){'))]+''' int modeCF=1;int ignored=scanf("%d",&modeCF);
 (void)ignored;
 N=465;
 RNG sim(67893439);
 lo.resize(N);hi.resize(N);PIN.resize(N);POUT.resize(N);O.resize(N);
 L0=3500;ll prior=0;
 for(int i=0;i<N;i++){
  PIN[i]=100+sim.range(2001);POUT[i]=200+sim.range(1800);O[i]=100+sim.range(5300);
  anchorCost+=PIN[i]*L0+O[i]*POUT[i];Qsum+=20+sim.range(56);
  B+=prior*PIN[i];prior+=O[i];lo[i]=0;hi[i]=N-1;
 }
 B=(B+anchorCost)*11/10;
 SR.resize(N*N);
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){
  int g=sim.range(100001),e=sim.range(1001);SR[i*N+j]=g+(e<<17);
 }
 succ.resize(N);pred.resize(N);
 int M=modeCF==2?4*N:modeCF?N:0;
 for(int i=0;i<M;i++){
  int x=sim.range(N),y=sim.range(N);
  if(x==y)continue;
  if(x>y)swap(x,y);
  if(find(succ[x].begin(),succ[x].end(),y)==succ[x].end()){
   succ[x].push_back(y);pred[y].push_back(x);
  }
 }
 if(modeCF)for(int i=0;i<N;i++){
  if(modeCF==1&&sim.range(3)==0)continue;
  int z=1+sim.range(modeCF==2?93:270);
  lo[i]=max(0,i-sim.range(z));hi[i]=min(N-1,i+sim.range(z));
 }
 '''+s[s.index(' U=Qsum+100.0*(N-1);',s.index('int main(){')):]
 s=s[:s.index(' bool exact=N<=10')]+''' int mobility=0;for(int i=0;i<N;i++)mobility+=hi[i]-lo[i];
   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;
   printf("'''+id+''' p%d %d %d init %.4f score %.5f ",modeCF,N,M,elapsed(),100*exp(BEST_F)/U);
   anneal(cur,rng,TL*cutoff,.7);
   printf("T %.4f it %ld ac %ld chains %ld accepted %ld pts %.6f ok %d\\n",elapsed(),iterations,accepted0,tries0,win0,100*exp(BEST_F)/U,int(validOrder(BEST.p)&&fullCost(BEST.p)<=B));
   return 0;
}
'''
 s=s.replace('static void anneal(', 'static long iterations,accepted0,tries0,win0;\nstatic void anneal(')
 s=s.replace('     prevDepth=fraction>=origin?layers:0;', '     ++tries0;prevDepth=fraction>=origin?layers:0;')
 s=s.replace('      ++accepted;if(!win.total)offerBest(s);','      ++accepted;++win0;if(!win.total)offerBest(s);')
 s=s.replace(' closeWindows();\n offerBest(s);', ' iterations=iters;accepted0=accepted;closeWindows();\n offerBest(s);')
 s=s.replace('envs("ROUTE_TL","4.75")','envs("ROUTE_TL","'+str(duration)+'")')
 return s
def make(name,z):
 raw=b/(name+'_raw.cpp');raw.write_text(timed(z,name))
 dest=b/(name+'.cpp')
 os.environ['SHRINK']='125'
 pack(raw,dest)
 print(name,len(dest.read_bytes()),sum(1 for _ in dest.open()))
if __name__=='__main__':make('cf_bench',s)
