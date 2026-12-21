#define main baseline_main
#include "subset_probe.cpp"
#undef main
int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();CPU_BUDGET=false;RNG rng(9302026);long checked=0;
 for(int trial=0;trial<60;++trial){
  int len=1+trial%2,k=6+trial%2;N=k*(len+1);L0=1+rng.range(100);Qsum=0;
  O.resize(N);PIN.resize(N);POUT.resize(N);Qv.resize(N);lo.resize(N);hi.resize(N);succ.assign(N,{});pred.assign(N,{});SR.assign(N*N,0);
  for(int i=0;i<N;++i){O[i]=rng.range(150);PIN[i]=1+rng.range(70);POUT[i]=1+rng.range(70);Qv[i]=rng.range(100);Qsum+=Qv[i];lo[i]=max(0,i-int(rng.range(N)));hi[i]=min(N-1,i+int(rng.range(N)));}
  for(int i=0;i<N;++i)for(int j=0;j<N;++j)if(i!=j)SR[i*N+j]=rng.range(100001)|(rng.range(1001)<<17);
  if(trial%3)for(int i=0;i<N;++i)for(int j=i+1;j<N;++j)if(rng.range(15)==0){succ[i].push_back(j);pred[j].push_back(i);}
  vector<int> p(N),slots(k),perm(k);iota(p.begin(),p.end(),0);iota(perm.begin(),perm.end(),0);for(int j=0;j<k;++j)slots[j]=j*(len+1);
  B=fullCost(p)*(1.0+.05*(trial%4));INV_B=1.0/B;U=Qsum+100.0*(N-1);BEST_F=-1e100;BEST=State();State state;state.init(p);double best=state.F();
  do{vector<int> v=p;for(int j=0;j<k;++j)copy_n(p.begin()+slots[perm[j]],len,v.begin()+slots[j]);++checked;if(validOrder(v)&&fullCost(v)<=B)best=max(best,scoreF(v));}while(next_permutation(perm.begin(),perm.end()));
  subsetSlots(state,slots,len,0,10000);
  if(abs(state.F()-best)>1e-9){fprintf(stderr,"FAIL trial=%d diff=%.15f\n",trial,state.F()-best);return 1;}
 }
 printf("PASS 60 cases %ld permutations; exact Pareto subset repair agrees with brute force.\n",checked);
}
