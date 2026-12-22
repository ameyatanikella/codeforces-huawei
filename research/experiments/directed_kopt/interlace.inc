HX
// Each layer is bracketed by the union and the intersection of two elite
// prefix sets. Their common chains are indivisible jobs. State dominance
// uses the exact token count of a given prefix set and the same last job.
struct Interlace {
 using U64=uint64_t;
 static constexpr int M=505,W=3072,H=1<<19;
 struct Map{
  U64 d[8]={};
  void mark(int u){d[u>>6]|=1ULL<<(u&63);}
  bool at(int u)const{return d[u>>6]>>(u&63)&1ULL;}
 };
 struct Block{int first,last,lo,hi,len,idx;ll o,p;
  Map required;
  double baseO,baseP,in,out;
 } job[M];
 struct Line{Map done;ll o,p;int last,tm;U64 key;double value;};
 struct To{double value,rank;int father,item,other;U64 key;};
 struct Back{short who,prev;} parent[M][W];
 int hash[H],marked[H]={},serial=0;
 int owner[M],a[M],b[M],words,n,plan=0,width=256;
 U64 salts[M];
 double inv;
 vector<To> cand;
 Line line[2][W];
 long long generated=0,kept=0,full=0,conflicts=0;
 int delta=0,improved=0,total=0;
 double edge(int x,int y)const{return sv(x,y)*inv-.002*rv(x,y);}
 bool agrees(const Map&x,const Map&y)const{
  for(int i=0;i<words;i++)if(x.d[i]!=y.d[i])return false;
  return true;
 }
 bool ready(const Map&x,const Map&z)const{
  for(int i=0;i<words;i++)if(z.d[i]&~x.d[i])return false;
  return true;
 }
 void arrange(const State&s,const State&v,RNG&r){
  n=0;inv=s.invQG;
  for(int i=0,j;i<N;i=j){
   j=i+1;
   while(j<N&&v.pos[s.p[j]]==v.pos[s.p[j-1]]+1&&(!(plan&4)||r.range(14)))++j;
   int k=n++;a[k]=k;
   auto &x=job[k];x={};x.first=s.p[i];x.last=s.p[j-1];x.len=j-i;x.lo=0;x.hi=N-x.len;x.idx=i;
   x.o=s.PO[j]-s.PO[i];x.p=s.PP[j]-s.PP[i];
   int z=v.pos[x.first];
   x.baseO=.5*(s.PO[i]+v.PO[z]);x.baseP=.5*(s.PP[i]+v.PP[z]);
   x.in=.5*(edge(s.at(i-1),x.first)+edge(v.at(z-1),x.first));
   x.out=.5*(edge(x.last,s.at(j))+edge(x.last,v.at(z+x.len)));
   for(int h=i;h<j;h++){
    int u=s.p[h];owner[u]=k;
    x.lo=max(x.lo,lo[u]+i-h);x.hi=min(x.hi,hi[u]+i-h);
   }
   salts[k]=r.next();
  }
  words=(n+63)/64;
  for(int i=0,t=0;i<n;i++){b[i]=owner[v.p[t]];t+=job[b[i]].len;}
  for(int u=0;u<N;u++)for(int v:succ[u])if(owner[u]!=owner[v])job[owner[v]].required.mark(owner[u]);
  job[n]={};job[n].last=-1;
 }
 bool combine(const State&s,const State&v,RNG&r,State&best,double stop){
  arrange(s,v,r);++total;
  Line*now=line[0],*then=line[1];now[0]={};now[0].last=n;
  int size=1;
  Map first{},second{},allowed{},forced{};
  double ss=.001+38*min(.01,inv);
  for(int t=0;t<n;t++){
   if(!(t&7)&&elapsed()>stop)return false;
   first.mark(a[t]);second.mark(b[t]);
   int loose=min(n,t+1+(plan&1?1:plan&2?3:0));
   for(int i=t;i<loose;i++)allowed.mark(a[i]),allowed.mark(b[i]);
   for(int w=0;w<words;w++)forced.d[w]=first.d[w]&second.d[w];
   if(plan&8){forced={};int lim=t-(plan&2?3:1);for(int i=0;i<=lim;i++)if(second.at(a[i]))forced.mark(a[i]);}
   ++serial;cand.clear();
   for(int h=0;h<size;h++){
    auto &path=now[h];
    int must=-1;
    for(int w=0;w<words;w++){
     U64 m=forced.d[w]&~path.done.d[w];
     if(m){if(must!=-1||(m&(m-1))){must=-2;break;}must=(w<<6)+__builtin_ctzll(m);}
    }
    if(must==-2)continue;
    for(int w=0;w<words;w++){
     U64 m=allowed.d[w]&~path.done.d[w];
     if(must>=0)m=w==(must>>6)?1ULL<<(must&63):0;
     while(m){
      int j=64*w+__builtin_ctzll(m);m&=m-1;
      auto &x=job[j];
      if(path.tm<x.lo||path.tm>x.hi||!ready(path.done,x.required))continue;
      auto &p=job[path.last];
      double e=edge(p.last,x.first);
      double diff=.5*((path.o-x.baseO)*x.p-(path.p-x.baseP)*x.o)*INV_B;
      double raw=path.value+e-diff-.5*(p.out+x.in);
      if(t==n-1)raw-=.5*x.out;
      U64 id=path.key^(salts[j]*0x9e3779b9ULL);
      int slot=int(id>>(64-19)),idx=-1;
      if(marked[slot]!=serial)marked[slot]=serial,hash[slot]=-1;
      for(int z=hash[slot];z>=0;z=cand[z].other)if(cand[z].key==id&&cand[z].item==j&&agrees(now[cand[z].father].done,path.done)){idx=z;break;}
      ++generated;
      if(idx>=0&&cand[idx].value>=raw)continue;
      if(idx<0){
       idx=cand.size();cand.push_back({0,0,0,j,hash[slot],id});hash[slot]=idx;
      }
      auto &q=cand[idx];q.value=raw;q.father=h;
      double boost=(plan&16)&&t+1<n?(j==a[t]||j==b[t]?.055*ss:0.):0.;
      q.rank=raw+boost+((plan&32)&&t+1<n?.025*ss*r.uni():0.);
     }
    }
   }
   if(cand.empty())return false;
   auto cmp=[](const To&x,const To&y){return x.rank>y.rank;};
   int len=min(int(cand.size()),width);
   if(len<int(cand.size()))nth_element(cand.begin(),cand.begin()+len,cand.end(),cmp);
   if(t+1==n){sort(cand.begin(),cand.begin()+len,cmp);len=min(len,24);}
   for(int h=0;h<len;h++){
    auto &q=cand[h];int j=q.item;auto &x=job[j];auto &p=then[h];p=now[q.father];
    p.done.mark(j);p.key^=salts[j];p.last=j;p.tm+=x.len;p.o+=x.o;p.p+=x.p;p.value=q.value;
    parent[t][h]={(short)j,(short)q.father};
   }
   kept+=len;swap(then,now);size=len;
  }
  ++full;bool changed=false;
  for(int h=0;h<size;h++){
   vector<int>tmp(N);
   int j=h,k=N;
   for(int t=n-1;t>=0;t--){
    auto q=parent[t][j];auto &x=job[q.who];k-=x.len;copy_n(s.p.begin()+x.idx,x.len,tmp.begin()+k);j=q.prev;
   }
   if(k||!validOrder(tmp))abort();
   State state;state.init(tmp);
   double exact=(state.G-(s.G+v.G)*.5)*inv-.002*(state.E-(s.E+v.E)*.5)-
    (state.cost-(s.cost+v.cost)*.5)*INV_B;
   if(abs(now[h].value-exact)>1.e-8)abort();
   if(state.cost<=B&&state.F()>best.F()+1.e-12){
    changed=true;
    for(int i=1;i<N;i++)delta+=(best.at(best.pos[tmp[i-1]]+1)!=tmp[i]);
    best=state;
   }
  }
  improved+=changed;return changed;
 }
} interlace;
