// Explore odd numbers of simultaneous cuts in a single current order.
// Price a partial pattern by splitting the old reward between its ends.
// At a closed pattern, all split prices cancel. Rebuild the four or more
// resulting intervals only if they make one complete directed path.
struct Cascade{
 struct Row{int step,n,at[12];double score[12];} row[505];
 int stamp=0;
 bool probe(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  ++stamp;
  int h=1+r.range(N-1);
  if(BADN&&r.range(16)<BIAS)h=s.pos[BADA[r.range(BADN)]]+1;
  if(h>=N)return false;
  int lo0=max(h-SPAN,1),hi0=min(h+SPAN,N-1);
  double alpha=s.invQG*.001;
  auto val=[&](int i,int j){
   auto e=junction[s.p[i-1]][s.p[j]];
   return ((e&524287)*alpha-(e>>19)*.000002)/scal;
  };
  auto head=[&](int i){return .5*(val(i,i)+(bid[s.p[i]]-res[s.p[i-1]])/scal);};
  auto addrow=[&](int x)->Row&{
   Row&q=row[x];
   if(q.step==stamp)return q;
   q.step=stamp;q.n=0;
   int u=s.p[x-1];double orig=val(x,x)-head(x);
   int n=min(PREFN[u],LOOK);
   for(int i=-SIDE;i<n;i++){
    int y=i<0?x+(i&1?(-i+1)/2:i/2):s.pos[PREF[u*24+i]&65535];
    if(x==y||y<lo0||y>hi0)continue;
    int v=s.p[y];if(i<0&&weight[u][v]<-1.e6)continue;
    double z=val(x,y)-orig-head(y);
    int t=q.n;
    if((t>=DEG&&z<=q.score[t-1])||z<-CUTOFF)continue;
    if(i>=0&&SIDE&&y>=x-SIDE/2&&y<=x+(SIDE+1)/2)continue;
    if(t>=DEG)--t;else ++q.n;
    for(;t&&q.score[t-1]<z;t--){q.score[t]=q.score[t-1];q.at[t]=q.at[t-1];}
    q.score[t]=z;q.at[t]=y;
   }
   return q;
  };
  int p[14]={h},order[14]={0},budget=LIMIT;
  int bestlen=0,bk[505],pos[505],diff=0;
  double coin=coins[r.range(4096)]/invT,best=-1e9;
  Move take;
  auto check=[&](int n,int g,int e){
   int a=order[0],b=order[n-1];
   int next[14],ix[14],d[14];
   for(int i=0;i+1<n;i++)next[order[i]]=order[i+1];
   Move m;m.a=p[a];m.c=p[b]-1;
   m.dGi=g;m.dEi=e;
   ll o=s.PO[m.a],cost=0;
   for(int j=0;j<n-1;j++){
    int z=a+1==n?0:a+1;
    if(z==b)return;
    a=next[z];
    int x=ix[j]=p[z],y=d[j]=p[a];
    cost+=(o-s.PO[x])*(s.PP[y]-s.PP[x]);
    o+=s.PO[y]-s.PO[x];
   }
   m.dC=cost;
   int pay=-w.before(m);
   double merit=coin+g*alpha-e*.000002-cost*(price*INV_B);
   if(merit<=pay*pressure)return;
   int at=m.a;
   auto no=[](int){return false;};
   if(!w.freeAll)for(int i=0;i<n-1;i++){
    if(!w.run(ix[i],d[i]-1,at-ix[i],pay,no)||merit<=pressure*pay)return;
    at+=d[i]-ix[i];
   }
   double f=deltaF(s,m,1,price)-pay*pressure+coin;
   if(f<=0)return;
   f+=NOISE*shock[r.next()&65535]/invT;
   if(f<=best)return;
   at=m.a;
   for(int i=0;i<n-1;i++)for(int k=ix[i];k<d[i];k++)pos[s.p[k]]=at++;
   for(int k=m.a;k<=m.c;k++){
    int u=s.p[k];
    for(int v:pred[u])if(s.pos[v]>=m.a&&pos[v]>pos[u])return;
   }
   for(int k=m.a;k<=m.c;k++)bk[pos[s.p[k]]]=s.p[k];
   best=f;take=m;diff=pay;bestlen=n;
  };
  auto search=[&](auto&&self,int n,double credit,int g,int e)->void{
   if(--budget<=0)return;
   int x=p[n-1],u=s.p[x-1];
   auto first=junction[u][s.p[x]];
   g-=int(first&524287);e-=int(first>>19);
   if((n&1)&&n>=LOW){
    auto a=junction[u][s.p[h]];
    int dg=g+int(a&524287),dr=e+int(a>>19);
    if(dg*alpha-dr*.000002>-TOLL*scal)check(n,dg,dr);
   }
   if(n>=HIGH)return;
   auto&q=addrow(x);
   for(int i=0;i<q.n&&budget>0;i++){
    double score=credit+q.score[i];
    if(score<-CAP)break;
    int y=q.at[i],t=0;while(t<n&&p[order[t]]<y)++t;
    if(t<n&&p[order[t]]==y)continue;
    for(int k=n;k>t;--k)order[k]=order[k-1];
    order[t]=n;p[n]=y;
    auto z=junction[u][s.p[y]];
    self(self,n+1,score,g+int(z&524287),e+int(z>>19));
    for(int k=t;k<n;k++)order[k]=order[k+1];
   }
  };
  search(search,1,0,0,0);
  if(!bestlen)return false;
  copy(bk+take.a,bk+take.c+1,s.p.begin()+take.a);
  s.rebuild(take.a,take.c);s.cost+=take.dC;s.Gi+=take.dGi;s.Ei+=take.dEi;s.syncGE();
  w.update(s,take,diff);
  return true;
 }
};
