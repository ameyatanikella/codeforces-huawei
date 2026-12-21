// Fix a backward request, choose the number of jobs that will precede v,
// then read the old interval exactly once. Each layer assigns one job to
// the left or the right list, retaining its order relative to that list.
// A predecessor previously assigned right blocks a new left assignment.
#ifndef SPLIT_CAP
#define SPLIT_CAP 8
#endif
struct SplitBeam{
 using U64=uint64_t;
 int width=atoi(envs("PER","2")),stride=atoi(envs("EVERY","2048")),mode=atoi(envs("ASSIGN","1"));
 int span=atoi(envs("SPAN","55")),tries=atoi(envs("TRIES","5"));
 double guide=atof(envs("GUIDE",".5")),begin=atof(envs("BEGIN",".21")),heat=atof(envs("HEAT",".55"));
 long long calls=0,opened=0,trials=0,completed=0,won=0,simple=0,quartet=0,multiple=0,feasible=0,charge=0;
 struct Node{
  U64 right;
  ll cost;
  int l,r,o,p,g,z,pen;
  double score;
 };
 struct Cell{
  Node q[SPLIT_CAP];
  int n;
 };
 Cell table[2][65];
 struct Choice{U64 mask=0;double gain=0,key=0;Move m;int diff=0;};
 bool solve(const State&s,const WindowPenalty&w,int a,int e,int H,double coin,double price,
     double pressure,double scatter,unsigned mark,Choice&ans){
  int m=e-a,R=m-H;if(m<3||m>64||R<1||H<1)return false;
  int u=s.p[e-1],v=s.p[a];
  if(WindowPenalty::distance(u,a+H-1)>8||WindowPenalty::distance(v,a+H)>8)return false;
  ++opened;
  int l=a?s.p[a-1]:N,r=e<N?s.p[e]:N;
  Cell*cur=table[0],*to=table[1];
  cur[0].n=1;
  cur[0].q[0]={0,0,l,u,0,0,0,0,0,0};
  int oldG=0,oldE=0,prev=l;
  auto original=[&](int x){unsigned b=junction[prev][x];oldG+=b&524287;oldE+=b>>19;prev=x;};
  for(int k=0;k<m;k++){
   int x=s.p[a+k];original(x);
   U64 must=0;
   for(int j:pred[x]){
    int f=s.pos[j]-a;if(f>=0)must|=U64(1)<<f;
   }
   bool left=k==m-1||isAnc(u,x),right=k==0||isAnc(x,v);
   if(left&&right)return false;
   int top=min(H-1,k),low=max(0,k-R);
   for(int h=max(0,k+1-R);h<=min(H,k+1);h++)to[h].n=0;
   int any=0;
   for(int h=low;h<=top;++h)if(cur[h].n){
    // h jobs to the left, k-h jobs to the right so far.
    for(int side=0;side<2;side++){
     if(side?(left||k-h>=R):(right||h>=H-(k!=m-1)))continue;
     int place=a+(side?H+k-h:h);
     int gap=WindowPenalty::distance(x,place);if(gap>8)continue;
     int penalty=gap*w.multiplier[x];
     Cell&out=to[h+1-side];
     for(int b=0;b<cur[h].n;b++){
      Node t=cur[h].q[b];
      if(!side&&(must&t.right))continue;
      ++trials;
      unsigned arc=junction[side?t.r:t.l][x];
      t.g+=arc&524287;t.z+=arc>>19;t.pen+=penalty;
      if(side){
       t.right|=U64(1)<<k;t.r=x;t.o+=O[x];t.p+=PIN[x];
      }else{
       t.cost+=O[x]*t.p-PIN[x]*t.o;t.l=x;
      }
      double future=guide*((t.r==u?0.:res[t.r])+(t.l==N?0.:res[t.l]));
      t.score=t.g*(.001*s.invQG)-t.z*.000002-t.pen*pressure-t.cost*price*INV_B+future;
      int p=out.n;
      while(p&&out.q[p-1].score<t.score){
       if(p<width)out.q[p]=out.q[p-1];
       --p;
      }
      if(p<width){out.q[p]=t;out.n+=out.n<width;}
      any=1;
     }
    }
   }
   if(!any)return false;
   swap(cur,to);
  }
  original(r);
  Move b;b.a=a;b.c=e-1;
  int start=w.before(b);
  for(int j=0;j<cur[H].n;++j){
   ++completed;
   auto&t=cur[H].q[j];
   unsigned end=junction[t.r][r];
   b.dGi=t.g+int(end&524287)-oldG;b.dEi=t.z+int(end>>19)-oldE;b.dC=t.cost;
   int diff=t.pen-start;
   double value=deltaF(s,b,1,price)-pressure*diff;
   if(value+coin<=0)continue;
   double z=value+coin+scatter*shock[(mark+(t.right*11995408973635179863ULL>>48))&65535];
   if(z>ans.key)ans={t.right,value,z,b,diff};
  }
  return ans.mask!=0;
 }
 static void apply(State&s,WindowPenalty&w,const Choice&p){
  int a=p.m.a,b=p.m.c+1,z[64],l=0,h=b-a-__builtin_popcountll(p.mask);
  for(int k=0;k<b-a;k++)z[(p.mask>>k&1)?h++:l++]=s.p[a+k];
  copy_n(z,b-a,s.p.data()+a);
  s.rebuild(a,b-1);s.cost+=p.m.dC;s.Gi+=p.m.dGi;s.Ei+=p.m.dEi;s.syncGE();
  w.update(s,p.m,p.diff);
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  ++calls;
  for(int j=0;j<tries;++j){
   int u=(BADN&&r.range(4)==0)?BADA[r.range(BADN)]:r.range(N);
   if(!recent.count)return false;
   int slot=r.range(recent.count);
   int v=mode==4?(tableQ[u][r.range(32)]&65535):recent.next[u][slot];
   if(v<0)continue;
   int a=s.pos[v],e=s.pos[u]+1,m=e-a;
   if(m<4||m>span||!canBeAdj(u,v))continue;
   int h=0,z=recent.rank[u][slot];
   for(int k=a;k<e;++k)h+=recent.rank[s.p[k]][slot]<=z;
   if(mode==2)h=z+1-a;
   if(mode==3)h=1+r.range(m-1);
   if(mode==5)h+=r.range(5)-2;
   if(mode==6)h=clamp(h,2,m-2);
   Choice best;
   unsigned seed=r.next();
   bool ok=solve(s,w,a,e,clamp(h,1,m-1),coins[seed&4095]/invT,price,pressure,heat/invT,seed>>14,best);
   if(!ok)return false;
   int blocks=__builtin_popcountll(best.mask&~(best.mask>>1));
   ++won;simple+=blocks==1;quartet+=blocks==2;multiple+=blocks>=3;
   charge+=best.diff<0;
   apply(s,w,best);if(!w.total)++feasible,offerBest(s);
   return true;
  }
  return false;
 }
};
