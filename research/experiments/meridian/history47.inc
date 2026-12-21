// Keep a history for each endpoint. A record is the duration of an
// observed adjacency, with the lengths of agreeing runs at both ends.
// Unlike archived routes these records have no common sampling time.
struct Lineage{
 int mode=0,now=0,round=0;
 struct Choice {short v,back,fore;int weight,time;};
 struct Pool {
  int n=0;
  Choice old[5]{};
  void remember(int v,int time,int back,int fore,int mode){
   if(n&&old[0].v==v){
    auto&r=old[0];r.weight=min(255,r.weight+1);r.time=time;
    if(back+fore>=r.back+r.fore)r.back=back,r.fore=fore;
    return;
   }
   int id=n;
   for(int i=0;i<n;i++)if(old[i].v==v){id=i;break;}
   int wt=1;
   if(id<n)wt+=(old[id].weight*(mode&1?1:3))/4;
   else if(n==5){
    id=4;
    if(!(mode&2)){
     int penalty=-999999;
     for(int i=1;i<5;i++){
      int a=time-old[i].time-6*min(24,old[i].weight);
      if(a>penalty)id=i,penalty=a;
     }
    }
   }else ++n;
   for(int j=id;j>0;--j)old[j]=old[j-1];
   old[0]={short(v),short(back),short(fore),wt,time};
  }
  const Choice* pick(int v,unsigned x,int mode)const{
   if(!n)return nullptr;
   int id=x%n;
   if(old[id].v==v||old[id].v<0){
    if(n<=1)return nullptr;
    id=(id+1+(x>>7)%(n-1))%n;
   }
   if(mode&4){
    int k=(x>>13)%n;
    if(old[k].v>=0&&old[k].v!=v&&old[k].weight>old[id].weight)id=k;
   }
   return old[id].v<0||old[id].v==v?nullptr:&old[id];
  }
 } links[2][505];
 void note(const State&s){
  ++now;
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];
   int a=coalBwd[u],b=coalFwd[v];
   links[mirrored][u].remember(v,now,a,b,mode);
   links[!mirrored][v].remember(u,now,b,a,mode);
  }
 }
 int jump(const State&s,int u,unsigned x,int e){
  if(now<4||(mode&8)||int(x&15)>=(mode&16?9:4))return e;
  auto q=links[mirrored][u].pick(s.at(s.pos[u]+1),x>>4,mode);
  return q?q->v:e;
 }
} lineage;
