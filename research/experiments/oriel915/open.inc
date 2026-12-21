// One cut remains unpaid while two other joins and the new ordering
// are fixed. Follow the exposed endpoints of the unpaid cut. Close
// only on a complete route and undo the failed suffix in reverse order.
struct PathWalk {
 int depth=10, degree=6, width=3, variants=0;
 int it=100;
 int tabu[65536]={};
 int runs=0,steps=0,closed=0,gainSteps=0,full=0;
 double weight0=1., rnd=.75, minPay=.14;
 inline int id(ll c,ll g,ll e)const{
   return (c*11995408973635179863ULL+g*10150724397891781847ULL+e*9019057013348846167ULL)>>48;
 }
 bool walk(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
   runs++;
   auto gap=[&](int j){return j>0&&j<N?j:1+r.range(N-1);};
   int g=1+r.range(N-1);
   if(BADN&&r.range(4)==0)g=gap(s.pos[BADA[r.range(BADN)]]+1);
   if(na&&r.range(5)<2)g=gap(s.pos[active[r.range(na)]]+1);
   double temp=1./invT,coin=temp*coins[r.next()&4095];
   double bestClosed=-coin;
   int win=0,t=0;
   Move undo[32];int vback[32];
   double accumulated=0;
   int wait=depth;
   tabu[id(s.cost,s.Gi,s.Ei)]=it;
   for(;t<wait;){
    ++steps;++it;
    int u=s.p[g-1],v=s.p[g];
    double slope=s.invQG*.001,cash=price*INV_B;
    int left=g,right=g,selected=0,pay=0;
    Move move;
    double best=-minPay*scal-coin-accumulated,delta=0;
    auto trial=[&](int i,int j,int k){
     if(i==j||i==k||j==k)return;
     int a=min({i,j,k}),d=max({i,j,k}),b=i+j+k-a-d;
     if(!w.freeAll&&(w.HIK[a]+d-b>8||w.LOK[b]+b-a>8))return;
     int x=i?s.p[i-1]:N,y=j?s.p[j-1]:N,z=k?s.p[k-1]:N;
     int A=i<N?s.p[i]:N,H=j<N?s.p[j]:N,C=k<N?s.p[k]:N;
     uint32_t e=junction[x][H],f=junction[y][C],h=junction[z][A];
     uint32_t m=e+f+h,n=junction[x][A]+junction[y][H]+junction[z][C];
     int dg=int(m&524287)-int(n&524287),de=int(m>>19)-int(n>>19);
     ll dc=(s.PO[d]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[b]-s.PO[a]);
     if(s.cost+dc>B)return;
     double raw=dg*slope-de*.000002-dc*cash;
     auto due=[&](int l,int o,uint32_t p){return l==N||o==N?-1.:res[l]+bid[o]-(p&524287)*slope+(p>>19)*.000002;};
     double ea=due(x,H,e),eb=due(y,C,f),ec=due(z,A,h),bad=max({ea,eb,ec});
     double open=min(.98*scal,max(0.,bad)*weight0);
     double noise=temp*rnd*shock[r.next()&65535];
     double merit=raw+open+noise;
     Move q; q.a=a;q.b=b;q.c=d-1;q.dC=dc;q.dGi=dg;q.dEi=de;
     int prev=w.before(q);
     if(merit+prev*pressure<=best&&accumulated+raw+prev*pressure<=bestClosed)return;
     int key=id(s.cost+dc,s.Gi+dg,s.Ei+de);
     if(it-tabu[key]<30)return;
     int diff=w.delta(s,q,prev,[](int){return false;});
     if(diff==w.forbidden)return;
     double exact=deltaF(s,q,1,price)-pressure*diff;
     merit=exact+open+noise;
     if(merit<=best&&accumulated+exact<=bestClosed)return;
     if(!precedenceBlock(s,q))return;
     bool finish=accumulated+exact>bestClosed+1e-14;
     if(finish)merit=max(merit,exact+scal*(variants&1?.16:.76)+noise);
     if(merit<=best)return;
     best=merit;move=q;delta=exact;pay=diff;
     int tail=bad==ea?x:bad==eb?y:z;
     selected=tail==N?-1:tail;
    };
    auto rotate=[&](int i,int j,int len){
     if(i<j){
       if(i>=len)trial(i,j,i-len);
       if(j+len<=N)trial(i,j,j+len);
     }else if(i-j>len){
       trial(i,j,j+len);
       if(i-len!=j+len)trial(i,j,i-len);
     }
    };
    int out=min(PREFN[u],degree),in=min(nr[v],degree);
    if((variants&4)&&recent.count>=2){
      int z=r.range(recent.count);
      int aa=chronicle.parent[v][z],bb=recent.next[u][z];
      if(aa>=0)rotate(s.pos[aa]+1,g,1);
      if(bb>=0)rotate(g,s.pos[bb],1);
    }
    int extra=1+r.range(5);
    for(int j=0;j<out+in;j++){
      if(j<out)left=g,right=s.pos[PREF[u*24+j]&65535];
      else left=s.pos[invQ[v][j-out]]+1,right=g;
      if(left==right||left==right+1)continue;
      for(int l=1;l<=width;l++)rotate(left,right,l);
      if(variants&2){
       int l=width+extra;
       rotate(left,right,l);
      }
    }
    if(variants&8){
     for(int i=0;i<out;++i)for(int j=0;j<in;++j){
      int x=s.pos[PREF[u*24+i]&65535],y=s.pos[invQ[v][j]]+1;
      if((x>g&&y>x)||(x<g&&y>x&&y<g)||(x>g&&y<g))trial(g,x,y);
     }
    }
    if(!move.b)break;
    Move &a=undo[t];a.a=move.a;a.b=move.a+move.c+1-move.b;a.c=move.c;
    a.dGi=-move.dGi;a.dEi=-move.dEi;a.dC=-move.dC;vback[t]=-pay;
    turn(s,w,move,pay);
    accumulated+=delta;
    t++;
    tabu[id(s.cost,s.Gi,s.Ei)]=it;
    if(accumulated>bestClosed+1.e-13){
      bestClosed=accumulated;win=t;
      if(!(variants&16))break;
      wait=min(wait,t+3);
    }
    if(selected<0||s.pos[selected]+1>=N)break;
    g=s.pos[selected]+1;
   }
   while(t>win){
    --t;turn(s,w,undo[t],vback[t]);
   }
   if(win){
    closed++;gainSteps+=win;full+=bestClosed>0;
    if(!w.total)offerBest(s);
    return true;
   }
   return false;
 }
} path0;
