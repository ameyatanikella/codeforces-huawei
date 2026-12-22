with open('research/sources/former_names/solver_v27.cpp') as f:
    src = f.read()

# Replace main() to load a saved route from argv[1], then test how much
# extended diagram / reinsertK / assignFragments / mergeChains / frontierSearch
# can improve a converged v27 route in 1.0s each!
idx = src.index('int main(){')
head = src[:idx]

tail = '''
int main(int argc, char** argv){
 T_START=chrono::steady_clock::now();
 CPU_START=clock();
 CPU_BUDGET=false;
 RNG rng(12345ULL*2654435761ULL+1);
 readAll();
 N=(int)readInt(); L0=readInt(); B=readInt();
 Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
 Qsum=0;
 for(int i=0;i<N;i++){Qv[i]=readReal();O[i]=readInt();PIN[i]=readInt();POUT[i]=readInt();Qsum+=Qv[i];}
 SR.assign((size_t)N*N,0);
 for(size_t i=0;i<(size_t)N*N;i++)SR[i]=min(readMilli(),100000u);
 for(size_t i=0;i<(size_t)N*N;i++)SR[i]|=min(readMilli(),1000u)<<17;
 int M=(int)readInt();
 succ.assign(N,{}); pred.assign(N,{});
 for(int e=0;e<M;e++){int u=(int)readInt()-1,v=(int)readInt()-1;succ[u].push_back(v);pred[v].push_back(u);}
 lo.resize(N); hi.resize(N);
 for(int i=0;i<N;i++){lo[i]=(int)readInt()-1;hi[i]=(int)readInt()-1;}
 U=Qsum+100.0*(N-1);
 INV_B=1.0/(double)B;
 propagateWindows();
 double maxRowS=0;
 for(int a=0;a<N;a++){double m=0;for(int b=0;b<N;b++)m=max(m,sv(a,b));maxRowS+=m;}
 QG_EST=max(1.0,Qsum+0.7*maxRowS);
 toll=.15;slotPrices();edgePrices(1.0/QG_EST);makeCandidates();

 vector<int> p(N);
 ifstream rf(argv[1]);
 for(int i=0;i<N;i++){rf>>p[i]; p[i]--;}
 State base; base.init(p);
 auto toPts=[&](double f){return 100.0*exp(f)/U;};
 double basePts = toPts(base.F());

 // Test 1: reinsertK (0.4s)
 State s1=base; BEST=s1; BEST_F=s1.F();
 double t1=elapsed()+0.4;
 for(int it=0;elapsed()<t1;it++){
  int K=(N<=250&&(it&2))?6:((it&1)?5:4);
  reinsertK(s1,rng,K,1.0,t1);
 }
 double g1 = toPts(BEST_F) - basePts;

 // Test 2: diagram W=128 (0.4s)
 State s2=base; BEST=s2; BEST_F=s2.F();
 double t2=elapsed()+0.4;
 for(int it=0;elapsed()<t2;it++){
  int m=12+rng.range(10);
  int n=min(N,m*(1+rng.range(6)));
  int l=rng.range(N-n+1);
  diagram(s2,rng,l,l+n,m,128,t2,1.0);
 }
 double g2 = toPts(BEST_F) - basePts;

 // Test 3: assignFragments (0.4s)
 State s3=base; BEST=s3; BEST_F=s3.F();
 double t3=elapsed()+0.4;
 for(int it=0;elapsed()<t3;it++) assignFragments(s3,rng,1+rng.range(4),1.0);
 double g3 = toPts(BEST_F) - basePts;

 // Test 4: chart (0.4s)
 State s4=base; BEST=s4; BEST_F=s4.F();
 double t4=elapsed()+0.4;
 for(int it=0;elapsed()<t4;it++){
  int x=chart(s4,rng,32,3,it?2+rng.range(4):1,t4,1.0);
  if(x<0)break;
 }
 double g4 = toPts(BEST_F) - basePts;

 // Test 5: short warm SA restart from base with heat=0.35 (0.5s)
 State s5=base; BEST=s5; BEST_F=s5.F();
 double t5=elapsed()+0.5;
 anneal(s5,rng,t5,0.35,0.0);
 double g5 = toPts(BEST_F) - basePts;

 printf("base=%.4f reins=%+.5f diag=%+.5f asgn=%+.5f chrt=%+.5f sa35=%+.5f\\n", basePts, g1, g2, g3, g4, g5);
 return 0;
}
'''

with open('research/experiments/v29/lns_audit.cpp', 'w') as f:
    f.write(head + tail)
print("Wrote lns_audit.cpp")
