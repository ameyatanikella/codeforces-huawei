int main(){
 T_START=chrono::steady_clock::now();
 long long calls=0,cases=0,allowed=0,wins=0,wide=0,walls=0,one=0,adv=0,large=0;
 auto &op=crossFour;
 for(double &p:shock)p=(randomBits.uni()-.25)*3;
 for(int t=0;t<680;t++){
  int n=5+randomBits.range(19);
  State s=generateCase(n,t,false);
  WindowPenalty w;w.freeAll=false;
  if(t%3==0)for(int i=0;i+1<n;i+=2)swap(s.p[i],s.p[i+1]);
  s.init(s.p);
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);
  for(int i=0;i<n;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[n];
  for(int h=0;h<10;h++){
   int b=1+randomBits.range(n-3),d=b+2+randomBits.range(n-b-2);
   op.outer=1+randomBits.range(16);
   unsigned seed=randomBits.next();
   double price=.68+randomBits.uni()*1.92,fee=h%2?.000002:.0001;
   double coin=h%3?.019:.0,temp=h%4?.0:.003;
   B=s.cost+(h%2?randomBits.range(100000000):0);INV_B=1./B;
   double best=0,basic=0;
   auto order=[&](int a,int c,int e){
    vector<int> q;
    for(auto [i,j]:vector<pair<int,int>>{{0,a},{c,d},{a,b},{d,e},{b,c},{e,n}})for(int k=i;k<j;k++)q.push_back(s.p[k]);
    return q;
   };
   for(int a=max(0,b-op.outer);a<b;a++)for(int c=b+1;c<d;c++)for(int e=d+1;e<=min(n,d+op.outer);e++){
    ++cases;
    vector<int> p=order(a,c,e);
    if(!precedence(p))continue;
    auto z=checkPenalty(p,w);
    if(z==w.forbidden){++walls;continue;}
    if(fullCost(p)>B)continue;
    allowed++;ll g,y;fullGEi(p,g,y);
    double gain=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-(y-s.Ei)*.000002-price*INV_B*(fullCost(p)-s.cost)-fee*(z-w.total)+coin;
    if(gain<=0)continue;
    double val=gain+Pivot::jitter(temp,seed,s.p[c-1],s.p[c]);
    best=max(best,val);
    if(a+1==b&&e==d+1)basic=max(basic,val);
   }
   Pivot::Pick v;
   ++calls;bool ok=op.solve(s,w,b,d,price,fee,coin,temp,seed,v);
   if(abs(v.key-best)>1.e-10)fprintf(stderr,"mismatch t=%d n=%d b=%d d=%d got %.13g expected %.13g\n",t,n,b,d,v.key,best);
   assert(abs(v.key-best)<1.e-10&&ok==(best>0));
   if(ok){
    wins++;one+=basic>0;adv+=best>basic+1.e-10;
    wide+=v.m.b-v.m.a>1||v.m.c>v.m.j;
    State q=s;WindowPenalty z=w;op.apply(q,z,v);
    assert(q.p==order(v.m.a,v.mid,v.m.c+1));assert(q.cost<=B);assertState(q,z);
   }
  }
 }
 for(int h=0;h<30;h++){
  int n=h%2?500:50+randomBits.range(250);State s=generateCase(n,h,false);
  WindowPenalty w;w.freeAll=false;
  for(int i=0;i<n;i++)w.multiplier[i]=4;
  w.init(s);B=s.cost+1000000000;INV_B=1./B;
  for(int i=0;i<160;i++){
   op.span=i%3==0?70:28;op.outer=i%2?16:7;op.style=i%3;
   op.drive(s,w,randomBits,1.,.00001,.002);
   assertState(s,w);assert(s.cost<=B);large++;
  }
 }
 printf("Verified %lld four-run searches over %lld possible orders, %lld feasible, %lld window rejections, %lld chosen, %lld with longer outer blocks, %lld single-agent options, %lld improved over singles and %lld large checks.\n",calls,cases,allowed,walls,wins,wide,one,adv,large);
}
