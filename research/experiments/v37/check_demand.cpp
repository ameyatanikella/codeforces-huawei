#define main archiveMain
#include "dforce37.cpp"
#undef main
#include <cassert>
static Band b;
int main(){
 RNG r(1722521);long long count=0,cases=0,killed=0,states=0,single=0,correct=0;
 for(int t=0;t<580;t++){
  int n=b.units=3+r.range(6);int slot=0;
  vector<int>p;
  for(int i=0;i<n;i++){
   b.dueOrder[i]=i;auto&u=b.job[i];u.len=1+r.range(6);u.pred={};
   u.early=max(0,slot-r.range(21));u.late=slot+r.range(16);
   for(int j=0;j<i;j++)if(!r.range(6))u.pred.mark(j);
   slot+=u.len;p.push_back(i);
  }
  auto original=[&](const vector<int>&z){
   auto m=b.prefix(n);int at=0;
   for(int i:z){
    auto&u=b.job[i];
    if((u.pred&m)||at>u.late||at<u.early)return false;
    m.del(i);at+=u.len;
   }
   return true;
  };
  vector<vector<int>> valid;
  do{if(original(p))valid.push_back(p);count++;}while(next_permutation(p.begin(),p.end()));
  b.tighten=t%2;
  for(int width:{1,3,8,128}){
   b.look=width;b.orderDeadlines();
   for(auto&z:valid){
    cases++;assert(original(z));auto due=b.prefix(n);int at=0;
    for(int i:z){
     Band::Mask special{};int slack=b.demand(due,at,special);
     assert(slack>=0&&(special.has(i)||b.job[i].len<=slack));
     due.del(b.job[i].deadline);at+=b.job[i].len;
    }
   }
  }
  // When all deadlines are used, sorting the rest by due time
  // after the forced first job must give exactly the same answer.
  for(int j=0;j<140;j++){
   auto m=b.prefix(n);int at=slot;
   for(int i=0;i<n;i++)if(r.range(2))m.del(b.job[i].deadline);else at-=b.job[i].len;
   if(!m)continue;
   Band::Mask special{};int slack=b.demand(m,at,special);
   int d=b.dueOrder[m.first()];states++;
   for(int i=0;i<n;i++)if(m.has(b.job[i].deadline)){
    auto&z=b.job[i];
    bool take=slack>=0&&(special.has(i)||z.len<=slack);
    int a=at;
    bool check=a<=z.late;a+=z.len;
    for(int k=0;k<n;k++)if(m.has(k)&&b.dueOrder[k]!=i){
     auto&x=b.job[b.dueOrder[k]];
     check&=a<=x.late;a+=x.len;
    }
    assert(check==take);correct++;
    if(!check){killed++;single+=at<=z.late&&at+z.len<=b.job[d].late;}
   }
  }
 }
 printf("Verified %lld permutations, %lld valid order settings, %lld states, %lld forced jobs, %lld impossible including %lld missed by first deadline alone.\n",count,cases,states,correct,killed,single);
}
