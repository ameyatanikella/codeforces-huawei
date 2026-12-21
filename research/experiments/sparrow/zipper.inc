// Place each common directed fragment in either of its two slots.
// The last vertex and the identities of the still pending fragments
// give a sufficient state for the linearized objective. Discarding
// states beyond the width is heuristic. Assess full routes exactly.
struct Zipper{
 static constexpr int W=384,H=2048;
 using Mask=uint64_t;
 int mode=0;
 ll calls=0,skips=0,total=0,paths=0,replaced=0,moves=0,verified=0,changed=0;
 double wins=0;
 int maxLive=0;
 struct Node{
  Mask live;
  ll dc;
  int dg,de,last,length;
  double value,rank,bias;
  short source;
 };
 struct Back{short source;};
 Back prev[1005][W];
 struct Block{int h,t,left,right,last,first;ll out,pay;};
 Block f[505];
 int pos[505],part[505],b[505],back[505],tails[505],seq[1005],lst[505];
 Mask bit[505];
 Node line[2][W*2];int bucket[H],mark[H],clockId=0;
 void show(){fprintf(stderr,"zipper %lld %lld %lld %lld %lld %lld %lld %d %.9f %lld\n",calls,skips,total,paths,replaced,moves,verified,maxLive,wins,changed);}
 void init(){mode=atoi(envs("MODE","0"));}
 int width()const{return mode&1?8:mode&2?32:mode&4?96:mode&8?384:18;}
 // Merge the parents around a longest common subsequence of fragments.
 // The unmatched fragments have two events. The first is optional, the
 // second mandatory iff the first was skipped.
 template<class T>int weave(const State&s,const T*q,RNG&r,int &n){
  for(int i=0;i<N;i++)pos[q[i]]=i;
  n=0;
  for(int i=0;i<N;){
   int h=i,x=s.p[i];
   Block &t=f[n];t.h=h;t.first=x;t.left=0;t.right=N;
   int k=mode&16?1:mode&32?5:N;
   do{
    int u=s.p[i];part[u]=n;
    t.left=max(t.left,lo[u]-(i-h));t.right=min(t.right,hi[u]-(i-h));
    ++i;
   }while(i<N&&i-h<k&&pos[s.p[i]]==pos[x]+i-h);
   t.t=i;t.last=s.p[i-1];t.out=s.PO[i]-s.PO[h];t.pay=s.PP[i]-s.PP[h];
   n++;
  }
  int m=0,l=0;
  for(int i=0;i<N;){
   int x=b[m++]=part[q[i]];
   int t=lower_bound(tails,tails+l,x)-tails;
   back[x]=t?tails[t-1]:-1;
   tails[t]=x;if(l==t)l++;
   i+=f[x].t-f[x].h;
  }
  int u=tails[l-1];tails[l]=n;
  for(int t=l-1;t>=0;t--){tails[t]=u;u=back[u];}
  fill_n(lst,n,-1);
  int i=0,j=0,h=0;b[n]=n;
  auto push=[&](int x){seq[h]=x;lst[x]=h++;};
  for(int k=0;k<=l;k++){
   int a=tails[k];
   while(i<a||b[j]!=a){
    bool take=b[j]==a;
    if(i<a&&b[j]!=a){
     if((lst[i]>=0)!=(lst[b[j]]>=0))take=lst[i]>=0;
     else take=mode&64?r.range(2):mode&128?true:mode&256?false:i<j;
    }
    push(take?i++:b[j++]);
   }
   if(k<l){push(a);++i;++j;}
  }
  return h;
 }
 template<class T>bool solve(State&s,const T*q,RNG&r,int cap,double stop,double price=1.){
  ++calls;
  int n,len=weave(s,q,r,n);
  if(len==n){++skips;return false;}
  Mask open=0;
  int job[64],closed[505]={};
  fill_n(bit,n,0);
  int cells=1;
  Node *cur=line[0],*next=line[1];cur[0]={};cur[0].last=-1;
  const double coef=s.invQG*.001;
  for(int t=0;t<len;t++){
   if(!(t&63)&&elapsed()>=stop)return false;
   int x=seq[t];auto &a=f[x];bool first=t<lst[x];
   Mask opt=bit[x],need=0;
   // The bill relative to parent A is exactly the sum of inversions.
   // If x is placed now, every earlier A-fragment still missing must
   // follow x. Precompute the charge for the known missing fragments.
   ll forced=0;Mask smaller=0;
   for(int h=0;h<x;h++)if(!closed[h]){
    if(bit[h])smaller|=bit[h];
    else forced+=a.out*f[h].pay-f[h].out*a.pay;
   }
   for(int i=a.h;i<a.t;i++)for(int j:pred[s.p[i]]){
    int v=part[j];if(v!=x)need|=bit[v];
   }
   if(first){
    if(!~open){++skips;return false;}
    int k=__builtin_ctzll(~open);job[k]=x;
    opt=bit[x]=Mask(1)<<k;open|=opt;
    maxLive=max(maxLive,__builtin_popcountll(open));
   }else{open&=~opt;closed[x]=1;bit[x]=0;}
   int u=a.first;
   int ga=int(sr(s.at(a.h-1),u)&131071),ea=int(sr(s.at(a.h-1),u)>>17);
   double target=0;
   if((mode&512)||(mode&1024)){
    int y=pos[u]?q[pos[u]-1]:-1;
    target=(mode&512?.5:1.)*((sv(y,u)-ga*.001)*s.invQG-(rv(y,u)-ea*.001)*.002);
   }
   int count=0;++clockId;
   auto add=[&](const Node &o){
    int k=unsigned(((o.live+uint64_t(o.last+2)*0x65383cd1ULL)*0x9e3779b97f4a7c15ULL)>>53);
    while(mark[k]==clockId){
     Node &a=next[bucket[k]];
     if(a.live==o.live&&a.last==o.last){
      if(o.value>a.value)a=o;
      return;
     }
     k=(k+1)&(H-1);
    }
    mark[k]=clockId;bucket[k]=count;next[count++]=o;
   };
   for(int j=0;j<cells;j++){
    Node p=cur[j];
    if(first||(p.live&opt)){
     Node h=p;h.live&=~opt;h.source=short(~j);add(h);
     if(!first)continue;
    }
    if((p.live&need)!=need||p.length<a.left||p.length>a.right)continue;
    p.dc+=forced;
    for(Mask g=smaller&~p.live;g;g&=g-1){
     Block &c=f[job[__builtin_ctzll(g)]];
     p.dc+=a.out*c.pay-c.out*a.pay;
    }
    auto ge=sr(p.last,u);
    p.dg+=int(ge&131071)-ga;p.de+=int(ge>>17)-ea;
    p.value=p.dg*coef-.000002*p.de-price*(p.dc*INV_B);
    p.bias+=target;p.rank=p.value-p.bias;
    p.length+=a.t-a.h;p.last=a.last;p.source=j;
    if(first)p.live|=opt;
    add(p);
   }
   if(!count)return false;
   total+=count;
   if(count>cap){
    nth_element(next,next+cap,next+count,[](const Node&a,const Node&b){return a.rank>b.rank;});count=cap;
   }
   for(int j=0;j<count;j++)prev[t][j]={next[j].source};
   cells=count;swap(cur,next);
  }
  paths+=cells;
  int at=-1;double best=1.e-12;
  for(int j=0;j<cells;j++){
   Node &v=cur[j];if(s.cost+v.dc>B)continue;
   double z=logq((s.Gi+v.dg)*.001)-logq(s.G)-v.de*.000002-v.dc*INV_B;
   if(z>best){best=z;at=j;}
  }
  if(at<0&&!(mode&32768))return false;
  auto get=[&](int j){
   vector<int> path(N);
   int k=N;
   for(int t=len-1;t>=0;t--){
    int h=prev[t][j].source;
    if(h>=0){
     auto &a=f[seq[t]];k-=a.t-a.h;
     if(k<0)abort();
     copy_n(s.p.begin()+a.h,a.t-a.h,path.begin()+k);
    }
    j=h<0?~h:h;
   }
   if(k!=0||!validOrder(path))abort();
   return path;
  };
  if(mode&32768){
   for(int j=0;j<cells;j++){
    Node &v=cur[j];State a;a.init(get(j));++verified;
    if(v.length!=N||v.live||s.cost+v.dc!=a.cost||s.Gi+v.dg!=a.Gi||s.Ei+v.de!=a.Ei)abort();
   }
  }
  if(at<0)return false;
  auto p=get(at);State z;z.init(p);
  if(z.cost>B||z.F()<=s.F())return false;
  for(int j=0;j<N;j++)changed+=s.at(j+1)!=z.at(z.pos[s.p[j]]+1);
  moves++;wins+=z.F()-s.F();
  s=std::move(z);offerBest(s);return true;
 }
} zipper;
