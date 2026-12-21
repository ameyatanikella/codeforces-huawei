// Directed extra-arc chains. The live permutation stays unchanged while
// two defects (a duplicated outgoing and a duplicated incoming endpoint)
// travel independently. Removing the excess and reconnecting can produce
// a complete path. A reference step may also discard a newly installed
// connection. Each trial is expressed in original cut coordinates.
// Reference structure: doubly-rooted ejection chains for the ATSP.
struct Hinge{
 static constexpr int K=17;
 struct Frame{
  int n=0,root=0,extra=0,dup=0,first=-1;
  int cut[K]={},to[K]={},next[K]={};
  bool add(int z){
   int a=-1,b=-1;
   for(int i=0;i<n;i++){
    if(cut[i]==z)return false;
    if(cut[i]<z&&(a<0||cut[i]>cut[a]))a=i;
    if(cut[i]>z&&(b<0||cut[i]<cut[b]))b=i;
   }
   if(a>=0)next[a]=n;else first=n;
   cut[n]=z;next[n]=b;to[n]=n;n++;return true;
  }
  void eject(int edge,bool out){
   int t=n-1;
   if(out){
    int x=extra;
    if(edge>=0){x=to[root];to[root]=extra;}
    extra=x;root=t;
   }else{
    if(edge<0)extra=t;else to[edge]=t;
    dup=t;
   }
  }
  void audit()const{
   int hit[K]={},j=first,k=-1;
   for(int i=0;i<n;i++){
    if(j<0||j>=n||cut[j]<=k||cut[j]>N||to[i]<0||to[i]>=n)abort();
    ++hit[to[i]];k=cut[j];j=next[j];
   }
   if(j!=-1||root<0||root>=n||extra<0||extra>=n||dup<0||dup>=n)abort();
   hit[extra]++;
   for(int i=0;i<n;i++)if(hit[i]!=1+(i==dup))abort();
  }
 };
 RNG rnd{0x841548ea3ce7ULL};
 int mode=0,depth=0,width=0,period=0,bestDepth=0;
 bool audit=false;
 double start=0,stop=0,limit=0,spent=0,credit=0,noise=0,unit=0,T=0,price=0,fee=0,record=0,coin=0;
 ll calls=0,extensions=0,closing=0,connected=0,priced=0,admitted=0,changed=0,deep=0,good=0,checked=0,ori=0;
 int result[505];
 void init(double due){
  mode=atoi(envs("MODE","0"));audit=mode&16777216;
  period=mode&1?1024:mode&2?8192:4096;
  depth=mode&4?3:mode&8?12:7;
  width=mode&16?3:mode&32?10:6;
  start=mode&64?.424:mode&128?.75:.093;
  stop=mode&256?.704:.966;
  limit=due*(mode&512?.158:mode&1024?.026:.068);
  noise=mode&2048?.0:mode&4096?.2:.067;
  credit=mode&8192?0.:mode&16384?.99:.73;
 }
 int a(const State&s,int i)const{return i?s.p[i-1]:N;}
 int b(const State&s,int i)const{return i<N?s.p[i]:N;}
 double link(unsigned v,const State&s)const{
  return (v&524287)*s.invQG*.001-(v>>19)*.000002;
 }
 void complete(const State&s,const WindowPenalty&w,const Frame&r,int*to,int bridge,double&best){
  ++closing;
  int k=r.first,pos=r.cut[k],lab[K],q=0,moved=0,pain=0,block=0,first=pos;
  ll out=s.PO[pos],bill=0;
  // Scan from the first cut. A premature arrival at the last cut
  // certifies a detached directed cycle.
  for(int i=1;i<r.n;i++){
   int z=to[k],h=r.next[z];
   if(h<0)return;
   int lo0=r.cut[z],hi0=r.cut[h],len=hi0-lo0;
   if(lo0!=pos){
    moved+=len;
    pain+=WindowPenalty::distance(s.p[lo0],pos);
    if(len>1)pain+=WindowPenalty::distance(s.p[hi0-1],pos+len-1);
   }
   bill+=(out-s.PO[lo0])*(s.PP[hi0]-s.PP[lo0]);
   out+=s.PO[hi0]-s.PO[lo0];pos+=len;
   lab[q++]=z;k=h;
  }
  if(r.next[to[k]]>=0||!moved)return;
  ++connected;
  int dg=0,de=0;double subsidy=0,weak=0;
  for(int i=0;i<r.n;i++)if(i!=to[i]){
   int u=a(s,r.cut[i]),x=b(s,r.cut[i]),v=b(s,r.cut[to[i]]);
   unsigned old=junction[u][x],fresh=junction[u][v];
   dg+=int(fresh&524287)-int(old&524287);
   de+=int(fresh>>19)-int(old>>19);
   if(relief.strength)subsidy+=relief.rebate[u][v]-relief.rebate[u][x];
   if(u<N&&v<N){
    block+=int(weight[u][v]<-1.e6);
    if(i==bridge||(mode&32768))weak=max(weak,res[u]+bid[v]-link(fresh,s));
   }
  }
  double merit=dlogqFast(s.G,s.invQG,.001*dg)-.000002*de-price*bill*INV_B;
  if(!(mode&65536))merit+=subsidy;
  double score=merit-min(6.*unit,fee*pain*3.5)-block*1.01*unit;
  if(s.cost+bill>B)score-=unit;
  best=max(best,score+credit*min(1.6*unit,weak));
  if(!audit&&(s.cost+bill>B||merit+w.total*fee+coin<=record||pain>16*r.n))return;
  ++priced;
  int candidate[505];copy_n(s.p.data(),N,candidate);
  int d=first;
  for(int i=0;i<q;i++){
   int h=lab[i],l=r.cut[h],len=r.cut[r.next[h]]-l;
   if(d+len>N)abort();
   copy_n(s.p.data()+l,len,candidate+d);d+=len;
  }
  int where[505],pay=0;bool valid=true;
  for(int i=0;i<N;i++){
   int u=candidate[i];where[u]=i;
   int t=WindowPenalty::distance(u,i);if(t>8)valid=false;
   pay+=w.multiplier[u]*t;
  }
  if(audit){
   vector<int> v(candidate,candidate+N);int seen[505]={};ll g,e;
   for(int u:v)if(u<0||u>=N||seen[u]++)abort();
   fullGEi(v,g,e);
   if(fullCost(v)!=s.cost+bill||g!=s.Gi+dg||e!=s.Ei+de)abort();
   ++checked;
  }
  double total=merit+coin-(pay-w.total)*fee;
  if(!valid||total<=record||s.cost+bill>B)return;
  for(int u=0;u<N;u++)for(int v:succ[u])if(where[u]>=where[v])return;
  if(tide.at-tide.full[tide.index(s.cost+bill,s.Gi+dg,s.Ei+de)]<=32)return;
  ++admitted;record=total;bestDepth=r.n;
  copy_n(candidate,N,result);
 }
 void close(const State&s,const WindowPenalty&w,const Frame&r,double&best){
  int to[K];copy_n(r.to,r.n,to);
  for(int i=0;i<2;i++){
   int drop=i?r.extra:r.to[r.root];
   to[r.root]=i?r.to[r.root]:r.extra;
   if(drop==r.dup)complete(s,w,r,to,-1,best);
   else for(int j=0;j<r.n;j++)if(to[j]==r.dup&&j!=r.root){
    to[j]=drop;complete(s,w,r,to,j,best);to[j]=r.dup;
   }
  }
 }
 void explore(const State&s,const WindowPenalty&w,const Frame&base,Frame&out,double&high,int edge,bool forward){
  int u=edge<0?base.root:edge;
  int v=edge<0?base.extra:base.to[u];
  // Keeping the extra arc itself enforces the first request.
  if(base.n==2&&edge<0)return;
  if((mode&131072)&&u!=v)return;
  int i=base.cut[u],j=base.cut[v];
  int x=a(s,i),y=b(s,j);
  int len=forward?(y==N?0:nr[y]):(x==N?0:PREFN[x]);
  int more=(mode&262144)?0:(mode&524288)?6:2;
  int old=(mode&1048576)||recent.count<4?0:2;
  int q=min(width,len);
  for(int t=-more-old;t<q;t++){
   int z=-1;
   if(t>=0)z=forward?s.pos[invQ[y][t]]+1:s.pos[PREF[x*24+t]&65535];
   else if(t>=-more){
    int offset=(t&1?-1:1)*((-t+1)/2);
    z=(forward?j:i)+offset;
   }else{
    int h=rnd.range(recent.count);
    if(forward&&y<N){int r=chronicle.parent[y][h];z=r<0?0:s.pos[r]+1;}
    if(!forward&&x<N){int r=recent.next[x][h];z=r<0?N:s.pos[r];}
   }
   if(z<0||z>N)continue;
   Frame test=base;if(!test.add(z))continue;
   test.eject(edge,forward);
   ++extensions;
   if(audit)test.audit();
   double best=-1e18;
   close(s,w,test,best);
   if(best<-1e15)continue;
   double value=best+noise*unit*shock[rnd.next()&65535];
   if(value>high)high=value,out=test;
  }
 }
 bool search(State&s,WindowPenalty&w){
  ++calls;
  Frame base;
  for(int tries=0;tries<6;tries++){
   int u=(BADN&&!(mode&2097152)&&rnd.range(3)==0)?BADA[rnd.range(BADN)]:rnd.range(N);
   int v=-1;
   if(recent.count&&!(mode&1048576)&&rnd.range(3)==0)v=recent.next[u][rnd.range(recent.count)];
   if(v<0&&PREFN[u]){
    int j=rnd.range(min(PREFN[u],width+3));
    v=PREF[u*24+j]&65535;
   }
   if(v<0||u==v||s.pos[u]+1==s.pos[v])continue;
   base.add(s.pos[u]+1);base.add(s.pos[v]);
   base.extra=base.dup=1;
   break;
  }
  if(base.n!=2)return false;
  if(audit)base.audit();
  ++ori;
  record=0;bestDepth=0;
  coin=mode&4194304?0.:coins[rnd.next()&4095]*T;
  for(int i=0;i<depth;i++){
   Frame chosen;double high=-1.e25;
   for(int h=0;h<base.n;h++)if(base.to[h]==base.dup)
    explore(s,w,base,chosen,high,h,false);
   if(base.extra==base.dup)explore(s,w,base,chosen,high,-1,false);
   explore(s,w,base,chosen,high,base.root,true);
   explore(s,w,base,chosen,high,-1,true);
   if(high<-1.e10)break;
   base=chosen;
  }
  if(!bestDepth)return false;
  s.init(vector<int>(result,result+N));
  w.init(s);w.prefix[0]=0;
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
  if(!w.total)offerBest(s);
  tide.record(s);
  ++changed;deep+=bestDepth>3;good+=record>coin;
  return true;
 }
 bool go(State&s,WindowPenalty&w,double frac,double due,double cost,double pressure,double temp){
  if(!mode||frac<start||frac>stop||spent>=limit*(.16+frac))return false;
  double t=elapsed();if(t+.008>due)return false;
  unit=.001+38*min(.01,s.invQG);price=cost;fee=pressure;T=temp;
  bool a=search(s,w);spent+=elapsed()-t;return a;
 }
 void show(long it,long ac){
  fprintf(stderr,"hinge %d %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %.6f\n",mode,it,ac,calls,ori,extensions,closing,connected,priced,admitted,changed,deep,good,checked,spent);
 }
} hinge;
