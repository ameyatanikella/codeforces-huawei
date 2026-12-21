// Common precedence search. At a decision state, the already scheduled set
// is downward closed under the comparisons shared by the two rankings.
// Reconsider every available block, including a block at neither head.
using Bits=uint64_t;
struct Set8{
 Bits m[8]={};
 void add(int i){m[i/64]|=1ULL<<(i%64);}
 void del(int i){m[i/64]&=~(1ULL<<(i%64));}
 bool has(int i)const{return (m[i/64]>>(i%64))&1;}
 bool contains(const Set8&x,int k)const{
  for(int i=0;i<k;++i)if(x.m[i]&~m[i])return false;
  return true;
 }
};
struct Cell{
 Set8 done,ready;
 ll out;
 unsigned hash;
 int at,head;
 double rank;
};
struct End{
 double f;
 int last,prev,next;
};
static long long visits,labels;static int widest,compressed,pruned;
static bool reconcile(State&s,const State&other,int width,double stop,int grouping=1){
 double slope=s.invQG;
 auto edge=[&](int x,int y){return slope*sv(x,y)-.002*rv(x,y);};
 static double links[506][505];
 int a[506],rank[505],len[505],beg[505],end[505],m=0;
 ll o[505],p[505];unsigned rnd[505];RNG h(335801);
 for(int i=0;i<N;i++)if(!i||!grouping||other.pos[s.p[i-1]]+1!=other.pos[s.p[i]])a[m++]=i;
 a[m]=N;compressed=m;
 if(m<=1)return false;
 Set8 need[505];
 static int reach[505][505],degree[505];int words=(m+63)/64;
 Cell seed{};seed.head=0;
 for(int i=0;i<m;i++){
  rank[i]=other.pos[s.p[a[i]]];len[i]=a[i+1]-a[i];
  o[i]=s.PO[a[i+1]]-s.PO[a[i]];p[i]=s.PP[a[i+1]]-s.PP[a[i]];
  beg[i]=0;end[i]=N-len[i];
  for(int k=a[i];k<a[i+1];k++){
   int u=s.p[k];beg[i]=max(beg[i],lo[u]-k+a[i]);end[i]=min(end[i],hi[u]-k+a[i]);
  }
  rnd[i]=h.next();degree[i]=0;
  int best=-1;
  for(int j=i-1;j>=0;--j)if(rank[j]<rank[i]&&rank[j]>best){
   need[i].add(j);reach[j][degree[j]++]=i;best=rank[j];
  }
  if(best<0)seed.ready.add(i);
  for(int j=0;j<m;j++)links[j][i]=edge(s.p[a[j+1]-1],s.p[a[i]])-edge(s.at(a[i]-1),s.p[a[i]]);
  links[m][i]=-edge(s.at(a[i]-1),s.p[a[i]]);
 }
 static vector<End>lab;
 static vector<Cell>pool,next;
 static int tab[262144],tag[262144],epoch;
 if(lab.capacity()<65536)lab.reserve(65536);
 lab.clear();lab.push_back({0.,m,-1,-1});
 pool.clear();pool.push_back(seed);
 int maxL=0;
 for(int d=0;d<m;d++){
  if(elapsed()>=stop)return false;
  next.clear();++epoch;
  for(const Cell&v:pool){
   ++visits;
   for(int w=0;w<words;w++)for(Bits x=v.ready.m[w];x;x&=x-1){
    int i=w*64+__builtin_ctzll(x);
    if(v.at<beg[i]||v.at>end[i])continue;
    if(next.size()>=100000||lab.size()>=3000000)return false;
    // Charge just the inversions determined by appending i. All members
    // before i in the reference order that are absent must now follow i.
    ll prevO=s.PO[a[i]],prevP=s.PP[a[i]];
    for(int k=0;k<=w;k++){
     Bits r=v.done.m[k];if(w==k)r&=(1ULL<<(i%64))-1;
     for(;r;r&=r-1){int j=k*64+__builtin_ctzll(r);prevO-=o[j];prevP-=p[j];}
    }
    double f=-1e50;int parent=-1;
    for(int t=v.head;t>=0;t=lab[t].next){
     double z=lab[t].f+links[lab[t].last][i];
     if(z>f){f=z;parent=t;}
    }
    f-=(o[i]*prevP-p[i]*prevO)*INV_B;
    unsigned key=v.hash^rnd[i],slot=key>>14;
    Set8 mask=v.done;mask.add(i);
    while(tag[slot]==epoch&&memcmp(&next[tab[slot]].done,&mask,words*8))slot=(slot+1)&262143;
    if(tag[slot]!=epoch){
     int index=tab[slot]=next.size();tag[slot]=epoch;
     next.push_back(v);Cell&u=next[index];
     u.done=mask;u.hash=key;u.ready.del(i);u.at+=len[i];u.out+=o[i];u.head=-1;u.rank=f;
     for(int k=0;k<degree[i];k++){
      int j=reach[i][k];if(mask.contains(need[j],words))u.ready.add(j);
     }
    }
    Cell&u=next[tab[slot]];
    lab.push_back({f,i,parent,u.head});u.head=int(lab.size())-1;
    u.rank=max(u.rank,f);
   }
  }
  if(next.empty())return false;
  maxL=max(maxL,int(next.size()));
  if(int(next.size())>width){
   pruned++;
   nth_element(next.begin(),next.begin()+width,next.end(),[](auto&x,auto&y){return x.rank>y.rank;});
   next.resize(width);
  }
  next.swap(pool);
 }
 labels+=lab.size();widest=max(widest,maxL);
 int id=pool[0].head;
 for(int t=id;t>=0;t=lab[t].next)if(lab[t].f>lab[id].f)id=t;
 if(lab[id].f<=1e-12)return false;
 auto q=s.p;int k=N;
 for(int t=id;t>0;t=lab[t].prev){
  int i=lab[t].last;k-=len[i];copy_n(s.p.begin()+a[i],len[i],q.begin()+k);
 }
 double old=s.F();considerRoute(s,q);
 return s.F()>old;
}
