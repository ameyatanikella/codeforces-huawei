#include <cassert>
// Directly join two saved sets whose sizes differ by up to K.
// Unobserved intermediate sets need no beam entries. Each jump emits
// all missing jobs in a permissible order and pays every crossed pair.
struct Bridges {
 using Set=array<uint64_t,8>;
 static constexpr int K=5;
 struct Trace {int link;short job[K];short length;};
 struct Label {int last,prev;double score;};
 struct Vertex {
  Set mask;
  ll tokens;
  vector<Label> options;
 };
 vector<Trace> log;
 vector<Vertex> rows[K+1];
 long long tests=0,visits=0;
 int longSteps=0;
 double run(State&s,int limit,int count){
  assert(count<=net.n+1&&count>=2&&limit>=1&&limit<=K);
  log.clear();longSteps=tests=visits=0;
  for(auto&row:rows)row.clear();
  vector<Set> masks(count);
  vector<ll> tokens(count);
  rows[0].push_back({{},0,{{N,-1,0}}});
  const double rate=s.invQG*.001;
  auto arc=[&](int a,int b){uint32_t m=junction[a][b];return (m&524287)*rate-(m>>19)*.000002;};
  for(int i=1;i<=N;i++){
   auto &dest=rows[i%(K+1)];dest.clear();
   for(int z=0;z<count;z++){
    int u=z?net.p[net.n-1-(z-1)*(net.n-1)/max(1,count-2)][i-1]:s.p[i-1];
    masks[z][u>>6]|=1ULL<<(u&63);tokens[z]+=O[u];
    bool seen=false;
    for(auto &v:dest)if(v.mask==masks[z]){seen=true;break;}
    if(!seen)dest.push_back({masks[z],tokens[z],{}});
   }
   for(auto&v:dest){
    int where[505];fill_n(where,N,-1);
    for(int h=1;h<=min(i,limit);h++){
     for(auto&w:rows[(i-h)%(K+1)]){
      if(w.options.empty())continue;
      int f=0;short add[K];
      bool compatible=true;
      for(int j=0;j<ANC_W;j++)if(w.mask[j]&~v.mask[j]){compatible=false;break;}
      if(!compatible)continue;
      ++tests;
      for(int j=0;j<ANC_W;j++){
       auto bits=v.mask[j]^w.mask[j];
       while(bits){add[f++]=64*j+__builtin_ctzll(bits);bits&=bits-1;}
      }
      assert(f==h);
      int need[K]={};
      for(int j=0;j<h;j++)for(int l=0;l<h;l++)
       if(isAnc(add[j],add[l]))need[j]|=1<<l;
      Trace tmp{};tmp.length=h;
      auto visit=[&](auto&&self,int open,int depth,int last,double value,ll money)->void{
       if(!open){
        ++visits;
        int&slot=where[last];
        if(slot<0){
         slot=v.options.size();
         v.options.push_back({last,int(log.size()),value});log.push_back(tmp);
        }else if(value>v.options[slot].score){
         auto&best=v.options[slot];best.score=value;log[best.prev]=tmp;
        }
        return;
       }
       for(int m=open;m;m&=m-1){
        int j=__builtin_ctz(m),u=add[j],at=i-h+depth;
        if((need[j]&open)||at<lo[u]||at>hi[u])continue;
        double x=-1e100;
        if(!depth){
         for(auto&t:w.options){
          double score=t.score+arc(t.last,u);
          if(score>x)x=score,tmp.link=t.prev;
         }
        }else x=value+arc(last,u);
        tmp.job[depth]=u;
        self(self,open^(1<<j),depth+1,u,x-money*PIN[u]*INV_B,money+O[u]);
       }
      };
      visit(visit,(1<<h)-1,0,N,0,w.tokens);
     }
    }
   }
  }
  auto&tails=rows[N%(K+1)][0].options;assert(!tails.empty());
  auto top=max_element(tails.begin(),tails.end(),[](auto&a,auto&b){return a.score<b.score;});
  vector<int> p(N);int i=N;
  for(int id=top->prev;id>=0;){
   auto&path=log[id];
   i-=path.length;longSteps+=path.length>1;
   copy_n(path.job,path.length,p.begin()+i);id=path.link;
  }
  assert(i==0&&validOrder(p));
  ll g,r;fullGEi(p,g,r);
  double delta=(g-s.Gi)*rate-(r-s.Ei)*.000002-(fullCost(p)-s.cost)*INV_B;
  assert(delta>=-1.e-9);
  if(fullCost(p)<=B&&scoreF(p)>s.F()+1e-12)s.init(p),offerBest(s);
  return delta;
 }
};
