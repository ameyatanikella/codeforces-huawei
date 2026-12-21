// Exhaust every interval and cut combination on small instances and reconstruct
// charges from the full permutation. This oracle never uses the move delta.
static void checkDivide(){
 long long ncase=0,visited=0,usable=0,moved=0,promoted=0,paid=0,constrained=0,reverse=0;
 for(int z=0;z<310;++z){
  State s=generateCase(4+randomBits.range(24),z,false);
  for(int k=0;k<100;k++){
   int p=randomBits.range(N-1);swap(s.p[p],s.p[p+1]);
   if(!precedence(s.p)||WindowPenalty::distance(s.p[p],p)>8||WindowPenalty::distance(s.p[p+1],p+1)>8)
    swap(s.p[p],s.p[p+1]);
  }
  s.init(vector<int>(s.p));
  for(double&a:shock)a=double(randomBits.range(10000)-3400)/7654.;
  WindowPenalty w;
  w.freeAll=z%12==0;
  for(int u=0;u<N;++u)w.multiplier[u]=4+randomBits.range(17);
  w.init(s);
  for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
  w.total=w.prefix[N];assertState(s,w);
  Divide solver;
  for(int test=0;test<95;++test){
   B=test%3==0?s.cost+randomBits.range(200):1000000000000LL;INV_B=1./B;
   int a=randomBits.range(N-3),e=a+4+randomBits.range(N-a-3);
   if(test%7==0)a=0;if(test%11==0)e=N;
   int h=2+randomBits.range(e-a-3);
   if(test%5==1)h=0;
   unsigned mark=randomBits.next();
   double price=1.15,press=.00024,coin=test%3?.006:.042,temp=test%2?.00024:0;
   int A=0,C=0,D=0,accepted=0;
   double best=0,actual=0;
   vector<int>expected;
   for(int b=a+1;b<=e-3;b++)for(int c=b+1;c<=e-2;c++)for(int d=c+1;d<e;d++){
    int H=c-b+e-d;
    if(h&&H!=h)continue;
    ++visited;
    auto p=s.p;
    int t=a;
    for(int j=b;j<c;j++)p[t++]=s.p[j];
    for(int j=d;j<e;j++)p[t++]=s.p[j];
    for(int j=a;j<b;j++)p[t++]=s.p[j];
    for(int j=c;j<d;j++)p[t++]=s.p[j];
    assert(t==e&&p[a+H-1]==s.p[e-1]&&p[a+H]==s.p[a]);
    bool ok=precedence(p);
    assert(ok==Divide::ordered(s,a,b,c,d,e));
    int rc=checkPenalty(p,w);
    if(!ok||rc==w.forbidden||fullCost(p)>B)continue;
    accepted++;
    ll g=0,l=0;fullGEi(p,g,l);
    double val=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*double(fullCost(p)-s.cost)*INV_B-(l-s.Ei)*.000002-press*(rc-w.total);
    double weight=val+coin+temp*shock[(mark+31*b+127*c+317*d)&65535];
    if(val+coin>0&&weight>best)best=weight,actual=val,A=b,C=c,D=d,expected=p;
   }
   ++ncase;usable+=accepted>0;
   Divide::Plan chosen;
   for(int H=2;H<=e-a-2;++H)if(!h||h==H)
    solver.best(s,w,chosen,a,e,H,coin,price,press,temp,mark);
   assert((chosen.b>0)==(best>0));
   if(!chosen.b)continue;
   assert(abs(chosen.weight-best)<1.e-9);
   assert(abs(chosen.actual-actual)<1.e-9);
   if(A!=chosen.b||C!=chosen.c||D!=chosen.d)++reverse;
   State q=s;WindowPenalty v=w;
   Divide::change(q,v,chosen);
   assertState(q,v);
   assert(abs(q.F()-s.F()-(price-1.)*double(q.cost-s.cost)/B-press*(v.total-w.total)-chosen.actual)<1.e-7);
   if(expected!=q.p)assert(fullCost(expected)==q.cost&&scoreF(expected)==scoreF(q.p));
   ++moved;promoted+=q.F()>s.F();paid+=v.total<w.total;constrained+=z%3!=0;
  }
 }
 printf("Exact partition search, %lld cases %lld placements %lld have a legal move %lld selected %lld improved %lld cheaper windows %lld with arcs %lld ties\n",ncase,visited,usable,moved,promoted,paid,constrained,reverse);
 assert(moved>1000&&paid>40&&constrained>50&&promoted>100);
}
int main(){
 T_START=chrono::steady_clock::now();
 checkDivide();
}
