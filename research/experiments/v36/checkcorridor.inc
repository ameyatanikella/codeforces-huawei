static void checkCorridor(){
 long long cases=0,accepted=0,oneSide=0,relieve=0,nonzero=0;
 for(int i=0;i<350;i++){
  State s=generateCase(5+randomBits.range(27),i,false);
  Corridor w0;
  for(int k=0;k<140;k++){
   int a=randomBits.range(N-1);
   swap(s.p[a],s.p[a+1]);
   if(!precedence(s.p)||WindowPenalty::distance(s.p[a],a)>8||WindowPenalty::distance(s.p[a+1],a+1)>8)swap(s.p[a],s.p[a+1]);
  }
  s.init(vector<int>(s.p));
  for(double&z:shock)z=double(randomBits.range(10000)-4000)/9000;
  WindowPenalty w;w.freeAll=false;
  for(int u=0;u<N;u++)w.multiplier[u]=4+randomBits.range(17);
  w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];w.total=w.prefix[N];assertState(s,w);
  B=randomBits.range(2)?s.cost+10000000LL:1000000000000LL;
  INV_B=1./B;
  for(int rep=0;rep<71;rep++){
   int h=randomBits.range(N),shift=randomBits.range(7)-3;
   if(rep%3==0)shift=1-2*int(randomBits.range(2));
   int lag=1+randomBits.range(N-1);
   if(lag<=abs(shift))continue;
   w0.singles=rep%2;
   unsigned seed=randomBits.next();double spice=rep%4?.002:0.;
   double coin=rep%5?.003:.021,price=1.3,pressure=.0004;
   double best=0,ref=-1;long long valid=0;
   for(int a=0;a<N;a++)for(int b=a;b<=h;b++){
    int c=a+lag,d=b+shift+lag;
    if(c<=h||c>d||d>N||(a==b&&c==d)||((a==b||c==d)&&!w0.singles))continue;
    auto q=s.p;
    int j=a;
    for(int k=c;k<d;k++)q[j++]=s.p[k];
    for(int k=b;k<c;k++)q[j++]=s.p[k];
    for(int k=a;k<b;k++)q[j++]=s.p[k];
    assert(j==d&&q[h+shift]==s.p[h]);
    int charge=checkPenalty(q,w);
    if(charge==w.forbidden||!precedence(q)||fullCost(q)>B)continue;
    ll g,e;fullGEi(q,g,e);
    double delta=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*double(fullCost(q)-s.cost)*INV_B-(e-s.Ei)*.000002-pressure*(charge-w.total);
    double fit=delta+coin+spice*shock[(seed+47*a+127*b)&65535];
    valid++;
    if(delta+coin>0&&fit>best)best=fit,ref=delta;
   }
   cases++;nonzero+=valid>0;
   Move m;double value;
   bool ok=w0.scan(s,w,h,shift,lag,coin,price,pressure,spice,seed,m,value);
   assert(ok==(best>0));
   if(!ok)continue;
   assert(abs(value-ref)<1e-10);
   auto no=[](int){return false;};
   int d=w.delta(s,m,w.before(m),no);
   assert(d!=w.forbidden&&abs(deltaF(s,m,1,price)-d*pressure-value)<1e-9);
   State f=s;WindowPenalty z=w;applyMove(f,m);z.update(f,m,d);
   assertState(f,z);assert(f.p[h+shift]==s.p[h]);
   accepted++;oneSide+=m.type==0;relieve+=d<0;
  }
 }
 printf("Matched %lld exact best-move decisions, %lld feasible sets, %lld chosen, %lld one-sided, %lld reduced charges\n",cases,nonzero,accepted,oneSide,relieve);
 assert(accepted>300&&relieve>0&&oneSide>0);
}
int main(){
 T_START=chrono::steady_clock::now();
 checkCorridor();
}
