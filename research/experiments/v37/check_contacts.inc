// Compare every place, prefix length and suffix length using a full score.
static Pivot trial;
int main(){
 T_START=chrono::steady_clock::now();
 long long calls=0,options=0,legal=0,moved=0,both=0,longer=0,bestNew=0,lists=0,skips=0;
 for(int r=0;r<245;r++){
  int n=r<200?4+randomBits.range(35):50+randomBits.range(60);
  for(int i=0;i<n;i++)fill_n(contacts.extra[i],n,0.);
  State s=generateCase(n,r,false);
  for(int j=0;j<80;j++){
   int i=randomBits.range(n-1);
   swap(s.p[i],s.p[i+1]);
   if(!precedence(s.p)||WindowPenalty::distance(s.p[i],i)>8||WindowPenalty::distance(s.p[i+1],i+1)>8)
    swap(s.p[i],s.p[i+1]);
  }
  s.init(vector<int>(s.p));
  // A more demanding budget gives nontrivial tie and cutoff comparisons.
  B=s.cost+randomBits.range(10000);INV_B=1./B;
  toll=.15;slotPrices();edgePrices(s.invQG);combineFee.init();
  for(int i=0;i<n;i++)fill_n(contacts.extra[i],n,0.);
  for(int a=0;a<n;a++)for(bool reverse:{false,true}){
   vector<pair<double,int>> all;
   double price=(r%6==0)?0.:(r%6==1?.2:.4);
   for(int b=0;b<n;b++){
    int u=reverse?b:a,v=reverse?a:b;
    if(weight[u][v]<-1.e6)continue;
    double base=weight[u][v]-alpha*(reverse?res[b]:bid[b]);
    double excess=1.e-18+max(0.,combineFee.taxAt(u,v)-tax[u][v]);
    all.emplace_back(price*excess-base,b);
   }
   sort(all.begin(),all.end());
   int k=reverse?12:24;
   auto v=contacts.best(a,reverse,k,price);
   ++lists;
   assert(v.size()==min(all.size(),size_t(k)));
   for(int j=0;j<int(v.size());j++)assert(v[j]==all[j].second);
  }
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)skips+=weight[a][b]>-1.e6&&!contacts.extra[a][b]&&r%6!=0;
  for(double&d:shock)d=(randomBits.range(64000)-32000)/35000.;
  WindowPenalty w;w.freeAll=r%12==0;
  for(int u=0;u<n;u++)w.multiplier[u]=4+randomBits.range(17);
  w.init(s);for(int k=0;k<n;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];w.total=w.prefix[n];
  assertState(s,w);
  for(int query=0;query<24;query++){
   ++calls;
   int x=randomBits.range(n-2),y=x+2+randomBits.range(n-2-x);
   if(query==0)x=0,y=n-1;
   int u=s.p[x],v=s.p[y];
   B=s.cost+(query%4==0?randomBits.range(90000):1000000000000LL);INV_B=1./B;
   double price=.65+randomBits.range(195)*.01,pressure=query%3==0?0:.00012;
   double coin=query%3==0?.17:(query%2?.022:.0014),jitter=query%5?.00035:0.;
   unsigned seed=randomBits.next();
   trial.mode=1;int limit=trial.outer=query==0?5:1+randomBits.range(5);
   double best=0,shortBest=0;
   for(int h=x+1;h<=y;h++){
    for(int i=h==x+1?h:max(0,x+1-limit);i<=(h==x+1?h:x);i++)
    for(int j=h==y?h:y+1;j<=(h==y?h:min(n,y+limit));j++){
     ++options;
     auto p=s.p;
     if(x+1<h)rotate(p.begin()+i,p.begin()+x+1,p.begin()+h);
     if(h<y)rotate(p.begin()+h,p.begin()+y,p.begin()+j);
     assert(p[h-1]==u&&p[h]==v);
     if(!precedence(p))continue;
     int e=checkPenalty(p,w);
     ll c=fullCost(p);
     if(c>B||e==w.forbidden)continue;
     ++legal;ll g,z;
     fullGEi(p,g,z);
     double d=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-price*(c-s.cost)*INV_B-(z-s.Ei)*.000002-pressure*(e-w.total);
     if(d+coin<=0)continue;
     double merit=d+coin+Pivot::jitter(jitter,seed,u,v);
     best=max(best,merit);
     if(max(y-h,h-1-x)<=12)shortBest=max(shortBest,merit);
    }
   }
   Pivot::Pick ans;
   bool ok=trial.meet(s,w,u,v,price,pressure,coin,jitter,seed,ans);
   if(ok!=(best>0)||abs(ans.key-best)>1.e-10){
    fprintf(stderr,"Mismatch N=%d r=%d case=%d x=%d y=%d found=%g expected=%g\n",n,r,query,x,y,ans.key,best);return 1;
   }
   if(!ok)continue;
   ++moved;both+=ans.mid>x+1&&ans.mid<y;
   longer+=max(y-ans.mid,ans.mid-1-x)>12;bestNew+=best>shortBest+1.e-11;
   auto t=s;auto b=w;Pivot::apply(t,b,ans);
   assertState(t,b);
   assert(t.cost<=B&&precedence(t.p)&&t.p[ans.mid-1]==u&&t.p[ans.mid]==v);
   assert(checkPenalty(t.p,w)==w.total+ans.diff);
   double d=dlogqFast(s.G,s.invQG,(t.Gi-s.Gi)*.001)-price*(t.cost-s.cost)*INV_B-.000002*(t.Ei-s.Ei)-pressure*ans.diff;
   assert(d+coin>0&&fabs(d-ans.value)<1.e-10);
  }
 }
 assert(bestNew>10&&both>50&&moved>500&&skips>100);
 printf("Validated %lld meetings, %lld full permutations, %lld legal, %lld accepted, %lld shifted both, %lld long, %lld strictly better than radius 12. %lld exact top lists and %lld skipped bills.\n",calls,options,legal,moved,both,longer,bestNew,lists,skips);
}
