// Four runs A B C D become C A D B. For fixed inner cuts b,c,d,
// the outer cuts are independent for every term except the logarithm
// and the hard budget. Keep both lists until the nonlinear comparison.
struct CrossFour{
 int outer=atoi(envs("OUTER4","7")),span=atoi(envs("SPAN4","30"));
 int period=atoi(envs("STEP4","4096")),style=atoi(envs("RULE4","1"));
 double start=atof(envs("FROM4",".24")),stop=atof(envs("TO4",".975")),scale=atof(envs("TEMP4",".36"));
 bool solve(const State&s,const WindowPenalty&w,int b,int d,double price,double pressure,double coin,double temp,unsigned seed,Pivot::Pick&answer){
  auto arc=[&](int i,int j){return junction[i?s.p[i-1]:N][j==N?N:s.p[j]];};
  auto delta=[&](int i,int shift){
   int t=s.p[i],v=w.distance(t,i+shift);
   return v>8?w.forbidden:w.multiplier[t]*v-w.D[i];
  };
  auto cross=[&](int i,int j,int k,int l){
   return (s.PO[l]-s.PO[k])*(s.PP[j]-s.PP[i])-(s.PP[l]-s.PP[k])*(s.PO[j]-s.PO[i]);
  };
  const double slope=.001*s.invQG,rate=price*INV_B;
  for(int c=b+1;c<d;c++){
   int lo=max(0,b-outer),hi=min(N,d+outer);
   // No member of C can pass a predecessor from A or B.
   for(int j=c;j<d&&lo<b;j++)for(int u:pred[s.p[j]])if(s.pos[u]<c)lo=max(lo,s.pos[u]+1);
   if(lo>=b)continue;
   // No member of B can pass a successor in D.
   for(int j=b;j<c&&hi>d;j++)for(int u:succ[s.p[j]])if(s.pos[u]>=d)hi=min(hi,s.pos[u]);
   if(hi<=d)continue;
   Pivot::List left{},right{};
   auto record=[&](Pivot::List &list,int cut,unsigned added,unsigned removed,ll cost,int diff){
    int g=int(added&524287)-int(removed&524287),h=int(added>>19)-int(removed>>19);
    list.put({cost,g*slope-h*.000002-cost*rate-diff*pressure,cut,g,h,diff});
   };
   int bill=0;
   for(int a=b-1;a>=lo;a--){
    bill+=delta(a,d-c);
    int diff=bill;
    for(int j=c;j<d&&diff<w.forbidden/2;j++)diff+=delta(j,a-c);
    if(diff>=w.forbidden/2)break;
    record(left,a,arc(a,c)+arc(d,a),arc(a,a)+arc(d,d),cross(a,c,c,d),diff);
   }
   if(!left.n)continue;
   bill=0;
   for(int e=d+1;e<=hi;e++){
    bill+=delta(e-1,b-c);
    int diff=bill;
    for(int j=b;j<c&&diff<w.forbidden/2;j++)diff+=delta(j,e-c);
    if(diff>=w.forbidden/2)break;
    record(right,e,arc(e,b)+arc(c,e),arc(b,b)+arc(e,e),cross(b,c,d,e),diff);
   }
   if(!right.n)continue;
   unsigned o=arc(c,c),p=arc(b,d);
   int g=int(p&524287)-int(o&524287),h=int(p>>19)-int(o>>19);
   double noise=Pivot::jitter(temp,seed,s.p[c-1],s.p[c]);
   double mid=g*slope-h*.000002+coin;
   for(int i=0;i<left.n;i++){
    auto &x=left.a[i];
    for(int j=0;j<right.n;j++){
     auto &y=right.a[j];
     if(Qsum+s.G>=1&&x.key+y.key+mid<max(0.,answer.key-noise)-1.e-11)break;
     Move m;m.a=x.cut;m.b=b;m.j=d;m.c=y.cut-1;
     m.dGi=x.gain+y.gain+g;m.dEi=x.risk+y.risk+h;m.dC=x.cost+y.cost;
     int diff=x.diff+y.diff;
     double val=deltaF(s,m,1,price)-pressure*diff;
     if(val+coin>0&&val+coin+noise>answer.key)answer={m,c,diff,val,val+coin+noise};
    }
   }
  }
  return answer.mid!=0;
 }
 static void apply(State&s,WindowPenalty&w,const Pivot::Pick&q){
  auto &m=q.m;auto a=s.p.begin();
  rotate(a+m.a,a+q.mid,a+m.j);
  rotate(a+(m.b+m.j-q.mid),a+m.j,a+m.c+1);
  s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,q.diff);
  if(!w.total)offerBest(s);
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double temp){
  int b=0,d=0;
  for(int t=0;t<6;t++){
   int u=BADN&&t<2?BADA[r.range(BADN)]:r.range(N);
   b=s.pos[u]+1;if(b+2>=N)continue;
   int k=min(PREFN[u],12);
   d=style==2&&recent.count&&r.range(2)?recent.next[u][r.range(recent.count)]:k?PREF[u*24+r.range(k)]&65535:-1;
   d=d<0?-1:s.pos[d];
   if(!style||t==5)d=b+2+r.range(min(span-1,N-b-2));
   if(d>=b+2&&d-b<=span)break;
  }
  if(b+2>=N||d<b+2||d>=N||d-b>span)return false;
  Pivot::Pick q;unsigned z=r.next();
  if(!solve(s,w,b,d,price,pressure,temp*coins[z&4095],scale*temp,z,q))return false;
  apply(s,w,q);return true;
 }
} crossFour;
