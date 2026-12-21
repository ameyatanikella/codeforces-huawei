// Rebuild both disjoint rotations on every legal choice of five cuts.
// Do not use a partial bill, an endpoint estimate or a feasibility shortcut.
static Pivot test;
int main(){
 T_START=chrono::steady_clock::now();
 long long cases=0,all=0,legal=0,won=0,pairs=0,unpaid=0,bwins=0,relaxed=0;
 for(int rep=0;rep<260;rep++){
  State s=generateCase(4+randomBits.range(24),rep,false);
  for(int g=0;g<80;g++){
   int a=randomBits.range(N-1);
   swap(s.p[a],s.p[a+1]);
   if(!precedence(s.p)||WindowPenalty::distance(s.p[a],a)>8||WindowPenalty::distance(s.p[a+1],a+1)>8)
    swap(s.p[a],s.p[a+1]);
  }
  s.init(vector<int>(s.p));
  for(double&x:shock)x=(randomBits.range(64000)-32000)/35000.;
  WindowPenalty w;w.freeAll=rep%12==0;
  for(int x=0;x<N;x++)w.multiplier[x]=4+randomBits.range(17);
  w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];w.total=w.prefix[N];assertState(s,w);
  for(int r=0;r<23;r++){
   ++cases;
   B=s.cost+(r%3==1?1000000000000LL:randomBits.range(10000));INV_B=1./B;
   int h=1+randomBits.range(N-1);
   int n=test.extent=1+randomBits.range(8),limit=test.outer=1+randomBits.range(5);
   if(!r)n=test.extent=12,limit=test.outer=7;
   int mode=test.mode=1+randomBits.range(3);
   unsigned seed=randomBits.next();
   double coin=r%2?.0012:.023,pressure=r%3?.0001:0,price=.65+randomBits.range(180)/100.,amp=r%5?.00055:0;
   double best=0;
   for(int i=max(1,h-n);i<=h;i++)for(int j=h;j<=min(N-1,h+n);j++){
    if((i==h&&j==h)||(mode==2&&(i==h||j==h))||(mode==3&&i<h&&j>h))continue;
    for(int a=i==h?h:max(0,i-limit);a<=(i==h?h:i-1);a++)
    for(int b=j==h?h:j+1;b<=(j==h?h:min(N,j+limit));b++){
     ++all;
     auto p=s.p;
     if(i<h)rotate(p.begin()+a,p.begin()+i,p.begin()+h);
     if(j>h)rotate(p.begin()+h,p.begin()+j,p.begin()+b);
     assert(p[h-1]==s.p[i-1]&&p[h]==s.p[j]);
     if(!precedence(p))continue;
     int e=checkPenalty(p,w);
     ll c=fullCost(p);
     if(c>B||e==w.forbidden)continue;
     ++legal;
     ll g,z;fullGEi(p,g,z);
     double d=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*(c-s.cost)*INV_B-(z-s.Ei)*.000002-pressure*(e-w.total);
     if(d+coin<=0)continue;
     double opt=d+coin+Pivot::jitter(amp,seed,p[h-1],p[h]);
     best=max(best,opt);
    }
   }
   Pivot::Pick answer;
   bool found=test.choose(s,w,h,price,pressure,coin,amp,seed,answer);
   if(found!=(best>0)||abs(best-answer.key)>1.e-10){
    fprintf(stderr,"Disagree at rep=%d N=%d r=%d h=%d n=%d limit=%d mode=%d best=%.12g obtained=%.12g\n",rep,N,r,h,n,limit,mode,best,answer.key);
    return 1;
   }
   if(!found)continue;
   ++won;
   State z=s;WindowPenalty v=w;
   Pivot::apply(z,v,answer);assertState(z,v);
   int d=checkPenalty(z.p,w)-w.total;
   ll g,e;fullGEi(z.p,g,e);ll c=fullCost(z.p);
   assert(c<=B&&precedence(z.p)&&d==answer.diff);
   double value=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*(c-s.cost)*INV_B-(e-s.Ei)*.000002-pressure*d;
   assert(abs(value-answer.value)<1.e-10&&value+coin>0);
   bool both=answer.m.b<h&&answer.m.j>h;
   pairs+=both;bwins+=both&&mode==1;unpaid+=d<0;relaxed+=v.total!=0;
  }
 }
 printf("Compared %lld decisions, %lld permutations, %lld legal, %lld chosen, %lld both sides, %lld beat single, %lld lower penalties, %lld soft outcomes. Evaluated %lld exact pairs.\n",cases,all,legal,won,pairs,bwins,unpaid,relaxed,test.combos);
 assert(pairs>100&&bwins>20&&unpaid>30&&relaxed>250);
}
