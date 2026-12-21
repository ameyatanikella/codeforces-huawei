static int checkFord(){
 T_START=chrono::steady_clock::now();
 RNG gen(1224811);static Ford test;
 ll count=0,allowed=0;
 for(int rep=0;rep<740;rep++){
  int m=rep%50==0?9:3+gen.range(6);
  int cuts[12]={};
  for(int i=0;i<m;i++)cuts[i+1]=cuts[i]+1+(rep%3?gen.range(5):0);
  N=cuts[m];B=130000000+gen.range(191112391);INV_B=1./B;anchorCost=53120191;
  O.resize(N);PIN.resize(N);SR.resize(N*N);
  succ.assign(N,{});pred.assign(N,{});
  lo.resize(N);hi.resize(N);Qsum=1;U=1;
  vector<int>p(N);iota(p.begin(),p.end(),0);
  for(int j=N-1;j>0;j--)swap(p[j],p[gen.range(j+1)]);
  for(int j=0;j<N;j++){
   int u=p[j];O[u]=1+gen.range(500);PIN[u]=1+gen.range(3500);
   Qsum+=gen.range(101);lo[u]=(rep%2)?gen.range(j+1):0;hi[u]=(rep%2)?j+gen.range(N-j):N-1;
   for(int i=0;i<j;i++)if(gen.range(19)<rep%4){
    succ[p[i]].push_back(u);pred[u].push_back(p[i]);
   }
  }
  for(unsigned &e:SR)e=gen.range(100001)+(gen.range(1001)<<17);
  State s;s.init(p);if(!validOrder(p))abort();
  int width=1+gen.range(m);
  test.mode=32768;test.split(s,cuts,m,width);
  double mult=rep%3==1?1.58:1.;
  double high=test.solve(s,mult,1e8),opt=-1e30;
  int idx[10];iota(idx,idx+m,0);
  do{
   ++count;
   // Check the neighborhood from scratch using the selected prefix.
   int bits=0;bool ok=true;
   for(int i=0;i<m&&ok;i++){
    bits|=1<<idx[i];int diff=bits^((2<<i)-1);
    if(diff&&(__builtin_popcount(diff)!=2||31-__builtin_clz(diff)-__builtin_ctz(diff)>width))ok=false;
   }
   if(!ok)continue;
   vector<int>z;
   for(int i=0;i<m;i++)z.insert(z.end(),p.begin()+cuts[idx[i]],p.begin()+cuts[idx[i]+1]);
   if(validOrder(z)!=test.allowed(idx))abort();
   if(!test.allowed(idx))continue;
   allowed++;
   double g,e;fullGE(z,g,e);
   double val=(g-s.G)*s.invQG-.002*(e-s.E)-mult*INV_B*(fullCost(z)-s.cost);
   opt=max(opt,val);
  }while(next_permutation(idx,idx+m));
  if(abs(opt-high)>1e-9){
   fprintf(stderr,"FORD failure %d %d %d %.12g %.12g\n",rep,m,width,opt,high);abort();
  }
 }
 printf("ford check %lld tests %lld permutations %lld admissible\n",test.checks,count,allowed);
 return 0;
}
