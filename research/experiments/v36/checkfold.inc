static Folding solver;
static long long tests,full,legal,changed,many,triple,large;
static void one(State &s,WindowPenalty &w,int l,int r,bool rev,int serial){
 int n=r-l;
 int width=solver.size=serial%2?1+randomBits.range(16):1+randomBits.range(5);
 int cap=solver.reach=serial%3?1+randomBits.range(48):randomBits.range(8);
 double heat=serial%2?.00063:0.,price=.5+.04*randomBits.range(45),pressure=serial%4?.00012:0.;
 unsigned seed=randomBits.next();
 B=s.cost+(serial%3?randomBits.range(50000):10000000000000LL);INV_B=1./B;
 auto measure=[&](const vector<int>&p){
  if(!precedence(p))return -1.e60;
  int sum=checkPenalty(p,w);
  if(sum==w.forbidden)return -1.e60;
  double d=-fullCost(p)*price/B-pressure*sum;
  for(int j=-1;j<N;j++){
   int x=j<0?N:p[j],y=j==N-1?N:p[j+1];
   d+=Folding::noise(heat,seed,x,y);
   if(x<N&&y<N)d+=sv(x,y)*s.invQG-.002*rv(x,y);
  }
  return d;
 };
 ++tests;
 double initial=measure(s.p),best=initial;
 assert(best> -1.e50);
 if(n<=13){
  vector<int> list(s.p.begin()+l,s.p.begin()+r);
  if(rev)reverse(list.begin(),list.end());
  for(int split=0;split<(1<<(n-1));split++){
   int lft=0,rt=n,moved=0;
   auto p=s.p;
   bool ok=true;
   for(int i=0;i<n;){
    int j=i;
    while(j+1<n&&(split&(1<<j)))++j;
    int d=j-i;moved+=d;
    if(d>width||moved>cap){ok=false;break;}
    rt-=d;
    for(int k=0;k<d;k++)p[l+i+k]=list[rt+k];
    p[l+j]=list[lft++];
    i=j+1;
   }
   if(!ok)continue;
   assert(lft==rt);
   if(rev)reverse(p.begin()+l,p.begin()+r);
   ++full;double z=measure(p);best=max(best,z);legal+=z> -1.e50;
  }
 }else ++large;
 Folding::Pick ans;
 assert(solver.solve(s,w,l,r,rev,price,pressure,heat,seed,ans));
 auto p=s.p;copy_n(ans.route,n,p.begin()+l);
 double final=measure(p);
 if(abs(final-initial-ans.upper)>1.e-8||ans.upper< -1.e-11||(n<=13&&abs(final-best)>1.e-8)){
  fprintf(stderr,"Mismatch n=%d N=%d test=%lld l=%d direction=%d width=%d cap=%d old=%.16g solve=%.16g opt=%.16g val=%.16g\n",n,N,tests,l,rev,width,cap,initial,ans.upper,best,final);abort();
 }
 ll g,e;fullGEi(p,g,e);
 assert(checkPenalty(p,w)==w.total+ans.penalty);
 assert(g==s.Gi+ans.m.dGi&&e==s.Ei+ans.m.dEi&&fullCost(p)==s.cost+ans.m.dC);
 double d=dlogqFast(s.G,s.invQG,.001*(g-s.Gi))-.000002*(e-s.Ei)-price*INV_B*(fullCost(p)-s.cost)-pressure*ans.penalty;
 if(fullCost(p)>B)assert(ans.profit< -1.e40);
 else assert(abs(ans.profit-d)<1.e-10);
 assert((p!=s.p)==(ans.groups>0));assert(ans.taken<=cap);
 if(ans.groups){
  ++changed;many+=ans.groups>=2;triple+=ans.groups>=3;
  State z=s;auto penalty=w;
  Folding::apply(z,penalty,ans);assert(p==z.p);assertState(z,penalty);
 }
}
int main(){
 T_START=chrono::steady_clock::now();
 for(int z=0;z<500;z++){
  int n=z<420?3+randomBits.range(11):(z==420?500:15+randomBits.range(486));
  State s=generateCase(n,z,false);
  for(int t=0;t<3*n;t++){
   int k=randomBits.range(n-1);
   swap(s.p[k],s.p[k+1]);
   if(!precedence(s.p)||WindowPenalty::distance(s.p[k],k)>8||WindowPenalty::distance(s.p[k+1],k+1)>8)
    swap(s.p[k],s.p[k+1]);
  }
  s.init(vector<int>(s.p));
  for(double&x:shock)x=(randomBits.range(20000)-9000)*.00024;
  WindowPenalty w;w.freeAll=z%12==0;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);for(int k=0;k<n;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];w.total=w.prefix[n];assertState(s,w);
  for(int t=0;t<8;t++){
   int m=min(n,160);if(t%2)m=1+randomBits.range(m);
   int l=randomBits.range(n-m+1);
   for(int rev=0;rev<2;rev++)one(s,w,l,l+m,rev,t+z);
  }
  B=1000000000000000LL;INV_B=1./B;
  for(int j=0;j<10;j++){
   solver.kind=j;solver.direction=j%3;solver.span=1+randomBits.range(160);
   if(j==1)refreshBad(s);
   solver.drive(s,w,randomBits,1.,.00001,1000.);assertState(s,w);
  }
 }
 printf("Checked %lld folding decisions, %lld large, %lld full permutations, %lld feasible, %lld changed, %lld multi-pull, %lld three or more, %lld accepted updates.\n",tests,large,full,legal,changed,many,triple,solver.changed);
 assert(changed>300&&many>20&&triple>5&&solver.changed>20);
}
