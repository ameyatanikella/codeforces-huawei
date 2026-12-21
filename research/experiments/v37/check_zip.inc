#include <bitset>
#include <set>
using V=std::bitset<505>;
static void witness(){
 auto s=generateCase(4,0,false);
 fill(SR.begin(),SR.end(),0u);
 const vector<int> path={0,3,1,2};
 for(int i=1;i<4;i++)SR[4*(i-1)+i]=60000;
 for(int i=1;i<4;i++)SR[4*path[i-1]+path[i]]=64000;
 fill_n(O.begin(),4,10);fill_n(PIN.begin(),4,2);fill_n(POUT.begin(),4,3);
 Qsum=200;U=500;L0=100;B=100000;INV_B=1./B;
 initQ(12);
 net.n=2;
 int rows[2][4]={{0,2,1,3},{3,1,0,2}};
 for(int i=0;i<2;i++)copy_n(rows[i],4,net.p[i]);
 s.init(s.p);BEST=s;BEST_F=s.F();
 auto u=s;net.take=0;net.solve(u,1e6);
 assert(u.p==s.p);
 net.take=2;net.solve(u,1e6);
 assert(u.p==path);
 printf("Four-job witness recovered %.9f to %.9f\n",100*exp(s.F())/U,100*exp(u.F())/U);
}
int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();
 witness();
 long long reached=0,joined=0,bad=0,steps=0,candidates=0;
 for(int use=0;use<480;use++){
  int n=use<456?4+randomBits.range(11):64+randomBits.range(437);
  auto a=generateCase(n,use,false);
  int rows=2+randomBits.range(13);net.n=rows;
  net.take=1+randomBits.range(rows);net.lim=1+randomBits.range(13);
  net.per=64;net.more=1000;
  net.resetParts();
  vector<V> sets(rows+1);
  for(int i=0;i<=rows;i++){
   vector<int>v=a.p;
   if(i<rows)for(int k=0;k<8*n;k++){
    int j=randomBits.range(n-1),x=v[j],y=v[j+1];
    if(find(pred[y].begin(),pred[y].end(),x)==pred[y].end())swap(v[j],v[j+1]);
   }
   copy_n(v.data(),n,net.p[i]);net.trace[i]=net.bits[i]=0;
  }
  auto &out=net.tables[0];
  for(int k=0;k<n;k++){
   ++steps;out.init();
   set<pair<uint64_t,uint64_t>> legal;
   auto add=[&](V p){
    assert(p.count()==size_t(k+1));
    uint64_t id=0,sig=0;
    for(int i=0;i<n;i++)if(p[i]){
     id^=net.key[i];sig^=net.tag[i];
     for(int u:pred[i])if(!p[u]){bad++;return;}
    }
    legal.insert({id,sig});
   };
   for(int i=0;i<=rows;i++){
    int v=net.p[i][k];sets[i].set(v);
    net.bits[i]^=net.key[v];net.trace[i]^=net.tag[v];
    out.add(net.bits[i],net.trace[i]);add(sets[i]);
   }
   reached+=out.count;
   for(int i=0;i<net.take;i++)for(int j=0;j<net.take;j++){
    V ref=sets[rows],a=sets[rows-1-i*rows/net.take]&ref,b=sets[rows-1-j*rows/net.take]&~ref;
    if(b.count()<=size_t(net.lim)&&(a|b).count()==size_t(k+1)){add(a|b);++candidates;}
   }
   int old=out.count;net.multiply(out,a,k);
   joined+=out.count-old;
   assert(legal.size()==size_t(out.count));
   for(int i=1;i<=out.count;i++)assert(legal.count({out.cells[i].key,out.cells[i].sig}));
  }
  net.solve(a,1e6);assert(validOrder(a.p)&&a.cost<=B);
 }
 assert(bad>0&&joined>0);
 printf("Verified %lld layers, %lld products, %lld original sets, %lld novel sets, %lld precedence rejections.\n",steps,candidates,reached,joined,bad);
}
