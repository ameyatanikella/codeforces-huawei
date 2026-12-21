// Independent tiny search. Enumerate all separated rotations that include
// at least one violation each. Score the reconstructed route, under the
// same fixed slope as the dynamic program, using a pair-sum token bill.
static void projectionCheck(){
 RNG rng(3599107);int feasible=0,none=0,found=0;
 for(int rep=0;rep<3000;rep++){
  N=3+rng.range(8);int width=2+rng.range(N-1);
  B=2000000000000LL;INV_B=1./B;Qsum=30*N;U=Qsum+100*(N-1);L0=130;
  O.resize(N);PIN.resize(N);POUT.resize(N);lo.resize(N);hi.resize(N);
  succ.assign(N,{});pred.assign(N,{});SR.resize(N*N);
  vector<int> a(N);iota(a.begin(),a.end(),0);
  vector<int> q=a;
  for(int i=0;i<N-1;i++)if(!rng.range(3))swap(q[i],q[i+1]);
  for(int i=0;i<N;i++){
   int v=q[i];lo[v]=i-rng.range(i+1);hi[v]=i+rng.range(N-i);
   if(!rng.range(3))lo[v]=hi[v]=i;
   O[v]=rng.range(50001);PIN[v]=1+rng.range(10000);POUT[v]=1+rng.range(10000);
   for(int j=0;j<N;j++){
    SR[v*N+j]=rng.range(100001)|(rng.range(1001)<<17);
    if(j<i&&q[j]<v&&!rng.range(4)){succ[q[j]].push_back(v);pred[v].push_back(q[j]);}
   }
  }
  if(validOrder(a))continue;
  State s;s.init(a);
  auto V=[&](vector<int> p){
   ll c=0;double g=0,e=0;
   for(int i=0;i<N;i++){
    c+=PIN[p[i]]*L0+O[p[i]]*POUT[p[i]];
    for(int j=0;j<i;j++)c+=O[p[j]]*PIN[p[i]];
    if(i){g+=sv(p[i-1],p[i]);e+=rv(p[i-1],p[i]);}
   }
   return g*s.invQG-.002*e-c*INV_B;
  };
  double best=-1e20;vector<int> x=a;
  auto brute=[&](auto&&self,int l)->void{
   if(l>=N){if(validOrder(x))best=max(best,V(x));return;}
   self(self,l+1);
   for(int r=l+2;r<=min(N,l+width);r++){
    bool bad=false;
    for(int k=l;k<r;k++)bad|=lo[k]>k||hi[k]<k;
    if(!bad)continue;
    for(int b=l+1;b<r;b++){
     rotate(x.begin()+l,x.begin()+b,x.begin()+r);
     self(self,r+1);
     copy(a.begin()+l,a.begin()+r,x.begin()+l);
    }
   }
  };
  brute(brute,0);BEST_F=-1e10;BEST=State{};
  bool ok=project(s,width,1e8);
  assert(ok==(best>-1e19));
  if(!ok){++none;continue;}
  ++feasible;
  assert(validOrder(BEST.p)&&fabs(V(BEST.p)-best)<1e-10);
  if(!found&&N>=6&&BEST.p!=q){found=1;
   printf("Witness N=%d width=%d, gain in linearized objective %.9g, windows",N,width,best-V(a));
   for(int v:a)printf(" [%d,%d]",lo[v],hi[v]);
   printf(" order");for(int v:BEST.p)printf(" %d",v);puts("");
  }
 }
 printf("DP reference %d feasible %d unreachable\n",feasible,none);
}
