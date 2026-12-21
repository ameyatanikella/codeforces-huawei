int main(){
 T_START=chrono::steady_clock::now();
 long long perm=0,hit=0,trials=0,accepted=0,large=0,guarded=0,longchain=0,blocked=0,both=0;
 auto &e=shuttle;
 for(int h=0;h<65536;h++)shock[h]=randomBits.range(10000)*.0005-2.;
 for(int r=0;r<520;r++){
  int n=4+randomBits.range(9);
  State s=generateCase(n,r,false);
  WindowPenalty w;w.freeAll=false;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);
  for(int k=0;k<6;k++){
   trials++;
   int l=k<2?0:randomBits.range(n-2);
   int b=k<2?n:l+3+randomBits.range(n-l-2);
   int m=b-l,p=k==5?0:1+randomBits.range(min(4,m-1)),z=m-p;
   int x=k&1,dir=x?-1:1;
   auto at=[&](int t){return (x?b-1:l)+dir*t;};
   e.bar=k==4?0:1+randomBits.range(5);e.reach=1+randomBits.range(11);
   double price=.64+.01*randomBits.range(161),pressure=.000014*(1+k),noise=(k>=2?.003:0.);
   unsigned seed=randomBits.next();
   B=s.cost+(k%3?randomBits.range(90000000):0);INV_B=1./B;
   vector<int> q=s.p;
   auto full=[&](){
    ++perm;if(!precedence(q))return -1.e100;
    int pen=checkPenalty(q,w);if(pen==WindowPenalty::forbidden)return -1.e100;
    ++hit;
    ll g,risk;fullGEi(q,g,risk);
    double v=(g-s.Gi)*.001*s.invQG-(risk-s.Ei)*.000002-price*(fullCost(q)-s.cost)*INV_B-pressure*(pen-w.total);
    for(int t=l;t<=b;t++){
     int u=t?q[t-1]:N,y=t<n?q[t]:N;
     int prev=y==N?s.p.back():!s.pos[y]?N:s.p[s.pos[y]-1];
     if(u!=prev)v+=Pivot::jitter(noise,seed,x?y:u,x?u:y);
    }
    return v;
   };
   double best=-1.e100;
   auto rec=[&](auto&&self,int i)->void{
    if(i==z){best=max(best,full());return;}
    q[at(p+i)]=s.p[at(i)];self(self,i+1);
    for(int a=1;a<=e.bar&&i+a<z;a++)for(int j=i+a+1;j<=min(z,i+a+e.reach);j++){
     int t=p+i;
     for(int f=i+a;f<j;f++)q[at(t++)]=s.p[at(f)];
     for(int f=i;f<i+a;f++)q[at(t++)]=s.p[at(f)];
     self(self,j);
    }
   };
   for(int i=0;i<z;i++){
    q=s.p;
    for(int a=0;a<p;a++)q[at(i+a)]=s.p[at(z+a)];
    rec(rec,i);
   }
   double got=e.solve(s,w,l,b,x,p,price,pressure,noise,seed);
   if(best<-1.e39){assert(got<-1.e39);blocked++;continue;}
   if(abs(got-best)>1.e-9)fprintf(stderr,"mismatch r=%d n=%d k=%d p=%d z=%d bar=%d reach=%d got=%.12g best=%.12g\n",r,n,k,p,z,e.bar,e.reach,got,best);
   assert(abs(got-best)<1.e-9);
   q=s.p;
   for(int i=e.index;i<m;i++)q[at(i)]=e.answer[i];
   assert(abs(full()-best)<1.e-9);
   if(q==s.p)continue;
   both+=p&&e.parts>0;longchain+=p&&e.parts>=2;
   double coin=k%2?.02:0.;
   ll g,risk;fullGEi(q,g,risk);
   double test=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*(fullCost(q)-s.cost)*INV_B-(risk-s.Ei)*.000002-pressure*(checkPenalty(q,w)-w.total)+coin;
   State t=s;WindowPenalty d=w;
   bool ok=e.apply(t,d,price,pressure,coin);
   guarded+=fullCost(q)>B;
   assert(ok==(fullCost(q)<=B&&test>0));
   assertState(t,d);
   if(ok){assert(q==t.p);assert(t.cost<=B);accepted++;}else assert(t.p==s.p);
  }
 }
 for(int r=0;r<42;r++){
  int n=r%2?500:50+randomBits.range(91);
  State s=generateCase(n,r,false);
  WindowPenalty w;w.freeAll=false;
  for(int i=0;i<n;i++)w.multiplier[i]=4;
  w.init(s);B=s.cost+1800000000LL;INV_B=1./B;
  for(int j=0;j<48;j++){
   e.orient=j%3;e.block=j%7;e.width=64;e.reach=j%2?42:12;e.bar=6;
   e.drive(s,w,randomBits,1.,.000005,.0015);
   assertState(s,w);assert(s.cost<=B);large++;
  }
 }
 printf("Verified %lld corridor searches, %lld outcomes (%lld feasible), %lld without legal candidates, %lld with rotations, %lld with multiple rotations, %lld blocked by budget, %lld accepted, %lld larger state checks.\n",trials,perm,hit,blocked,both,longchain,guarded,accepted,large);
}
