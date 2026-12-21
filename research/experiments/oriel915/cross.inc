// A positional corridor between two orders. Only intervals that cover
// the current row consume bits. A bit is recycled after its deadline.
struct CrossDP {
 using M=uint64_t;
 static constexpr int W=512,H=65536;
 struct Node{M rem;double val;ll o,p;int last,gaps;};
 struct Child{double score,val;M rem;int job,src,gaps;};
 struct Prev{short from,v;};
 Prev back[505][W+1];
 Child list[64*(W+1)];
 Node X[W+1],Y[W+1];
 int epoch=0,tags[H]={},offset[H];
 int left[505],right[505],pos[505],slot[505],job[64];
 M bits[505],open[505],due[505],pre[64],adj[64];
 int fixed[64];
 double out[505],in[505],c[64],price=1.;
 int width=64,rad=1,mode=0;
 double fee=.11,lean=.35,edge=.3;
 int runs=0,wins=0;long long count=0;
 template<class T> bool run(State&s,const T*alt,double stop,int l,int r,bool rev=false){
  if(l>=r||r-l<3)return false;
  ++runs;
  int cap=r-l;
  for(int k=0;k<N;k++)pos[alt[k]]=k;
  M used=0;
  for(;;){
   for(int k=l;k<r;k++){
    int v=s.p[k],q=pos[v];open[k]=due[k]=0;
    left[v]=max({l,lo[v],k-cap,min(k,q)-rad});
    right[v]=min({r-1,hi[v],k+cap,max(k,q)+rad});
   }
   // Propagate the new, tighter deadlines. The reference remains legal.
   for(int v:topo)if(s.pos[v]>=l&&s.pos[v]<r){
    for(int u:pred[v])if(s.pos[u]>=l)left[v]=max(left[v],left[u]+1);
   }
   for(int i=N-1;i>=0;i--){int v=topo[i];if(s.pos[v]>=l&&s.pos[v]<r)
    for(int u:succ[v])if(s.pos[u]<r)right[v]=min(right[v],right[u]-1);
   }
   int first[505],next[505];fill(first+l,first+r,-1);
   for(int i=l;i<r;i++){int v=s.p[i];next[v]=first[left[v]];first[left[v]]=v;}
   used=0;bool ok=true;
   for(int k=l;k<r;k++){
    for(int u=first[k];u>=0;u=next[u]){
     if(used==~M(0)){ok=false;break;}
     int j=slot[u]=__builtin_ctzll(~used);
     M b=bits[u]=M(1)<<j;
     used|=b;open[k]|=b;due[right[u]]|=b;
    }
    if(!ok)break;
    used&=~due[k];
   }
   if(ok)break;
   cap=min(30,cap/2);
  }
  double slope=s.invQG*.001,unit=.001+38*min(.01,s.invQG);
  double inv=price*INV_B*.5;
  auto value=[&](int a,int b){unsigned e=junction[a][b];return (e&524287)*slope-(e>>19)*2e-6;};
  double ex=fee*unit;int enter=l?s.p[l-1]:N,leave=r<N?s.p[r]:N;
  for(int i=l;i<=r;i++){
   int a=i==l?enter:s.p[i-1],b=i==r?leave:s.p[i];
   double w=value(a,b),q=a==N||b==N?0.:res[a]-bid[b];
   out[a]=a==N?0.:b==N?0.:.5*(w+edge*q);
   in[b]=w-out[a];
  }
  int n=1,best=-1;double high=1.e-12;Prev last{};
  Node *cur=X,*nxt=Y;
  cur[0]={0,0,0,0,enter,1};
  M ref=0,alive=0;
  double floor=-1.e5;
  for(int k=l;k<r;k++){
   if(!(k&15)&&elapsed()>stop)break;
   int u=s.p[k],z=k+1<r?s.p[k+1]:leave;
   alive|=open[k];ref=(ref|open[k])^bits[u];
   int src=0;
   for(int i=l;i<r;i++){int v=s.p[i];if(left[v]==k)job[slot[v]]=v;}
   // c is the linear placement charge relative to a job's original slot.
   // The two residual prefix sums on each state give the exact bilinear
   // correction. The total equals the change in the full triangular bill.
   for(M a=alive;a;a&=a-1){
    int j=__builtin_ctzll(a),v=job[j],p=s.pos[v];
    M h=0;for(int t:pred[v])if(s.pos[t]>=l&&right[t]>=k)h|=bits[t];
    pre[j]=h;
    c[j]=( (2*(s.PO[k]-s.PO[p])+O[u])*PIN[v]-(2*(s.PP[k]-s.PP[p])+PIN[u])*O[v])*inv;
    M ne=0;int f=-1;
    auto other=[&](int q){int x=s.p[q];if(left[x]>k)f++;else if(right[x]>=k)ne|=bits[x];};
    if(p>l)other(p-1);
    if(p+1<r)other(p+1);
    adj[j]=ne;fixed[j]=f;
   }
   nxt[0]={ref,cur[0].val,0,0,u,int(k+1<r)};
   back[k][0]={0,(short)u};
   alive&=~due[k];
   int num=0;epoch++;
   double bar=floor;
   for(int a=0;a<n;a++){
    auto &t=cur[a];M state=t.rem|open[k],force=state&due[k];
    if(force&(force-1))continue;
    M opt=force?force:state;
    double base=t.val-out[t.last];
    while(opt){
     int j=__builtin_ctzll(opt);opt&=opt-1;
     if(state&pre[j])continue;
     int v=job[j];
     double d=base+value(t.last,v)-in[v]-c[j]-inv*(t.o*(PIN[v]-PIN[u])-t.p*(O[v]-O[u]));
     M tail=state^bits[v];
     if(tail==ref){
      double val=d+value(v,z)-out[v]-in[z];
      if(val>high)high=val,best=k,last={(short)a,(short)v};
      if(v==u){
       if(d>nxt[0].val)nxt[0].val=d,back[k][0]={(short)a,(short)v};
       continue;
      }
     }
     int g=t.gaps+fixed[j]+__builtin_popcountll(adj[j]&state);
     double score=d-ex*g;
     if(score<bar)continue;
     unsigned hash=((tail*0x9e3779b97f4a7c15ULL)^(v*0xbb67ae8584caa73bULL))>>48;
     int i=offset[hash];
     if(tags[hash]==epoch&&list[i].rem==tail&&list[i].job==v){
      if(d<=list[i].val)continue;
     }else tags[hash]=epoch,offset[hash]=i=num++;
     list[i]={score,d,tail,v,a,g};
    }
   }
   count+=num;
   if(num>width){
    nth_element(list,list+width,list+num,[](auto&a,auto&b){return a.score>b.score;});
    floor=list[width].score-.16*unit;num=width;
   }else floor=-1.e5;
   for(int i=0;i<num;i++){
    auto &g=list[i];auto &t=cur[g.src];int v=g.job;
    back[k][i+1]={(short)g.src,(short)v};
    nxt[i+1]={g.rem,g.val,t.o+O[v]-O[u],t.p+PIN[v]-PIN[u],v,g.gaps};
   }
   n=num+1;swap(cur,nxt);
  }
  if(best<0)return false;
  auto p=s.p;
  for(int i=best;i>=l;i--){p[i]=last.v;if(i>l)last=back[i-1][last.from];}
  if(!validOrder(p))return false;
  if(fullCost(p)>B){price=min(32.,price*1.3);return false;}
  price=max(1.,price*.94);
  if(scoreF(p)>s.F()+1e-12){s.init(p);offerBest(s);wins++;return true;}
  return false;
 }
} crossDP;
