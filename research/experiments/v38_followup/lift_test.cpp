// Compare the two ways of building the left/right repair with an independent
// stable partition of the required ancestors or descendants.
#define USE_DRIVER
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 long count[2]={},tried=0;
 maxBlock=4;extendC=0;
 for(int n:{6,12,31,80,237,500}){
  for(int family:{4,8,1,2}){
   State origin=generateCase(n,family,false);
   // The generated DAG is ordered by ID. Compute forward reachability
   // directly from its edges, independently of the solver's bitsets.
   vector<vector<char>> reaches(n,vector<char>(n));
   for(int i=n-1;i>=0;--i)for(int v:succ[i]){
    assert(i<v);reaches[i][v]=1;
    for(int k=v+1;k<n;++k)reaches[i][k]|=reaches[v][k];
   }
   for(int test=0;test<1250;++test){
    bool push=test&1;
    int size=3+randomBits.range(n-2);
    int left=randomBits.range(n-size+1),end=left+size;
    int shortLen=1+randomBits.range(min(4,(size-1)/2));
    int mid=push?left+shortLen:end-shortLen;
    State a=origin;WindowPenalty w;
    fill_n(w.multiplier,n,4);w.init(a);
    Move m;m.a=left;m.b=mid;m.c=end-1;
    vector<int> moved,stay,forced;
    for(int i=push?left:mid;i<(push?mid:end);++i)moved.push_back(a.p[i]);
    for(int j=push?mid:left;j<(push?end:mid);++j){
     int u=a.p[j];bool required=false;
     for(int v:moved)required|=push?reaches[v][u]:reaches[u][v];
     (required?forced:stay).push_back(u);
    }
    vector<int> q=a.p;
    int i=left;
    for(int u:push?stay:forced)q[i++]=u;
    for(int u:moved)q[i++]=u;
    for(int u:push?forced:stay)q[i++]=u;
    assert(i==end);
    bool expected=!forced.empty()&&forced.size()<=4&&!stay.empty()
        &&checkPenalty(q,w)!=w.forbidden&&fullCost(q)<=B;
    bool actual=lift(a,m,w,1.e9,1.,0.,randomBits);
    if(expected!=actual){
     fprintf(stderr,"n %d family %d test %d left %d mid %d end %d expected %d got %d stay %zu forced %zu amount %lld budget %lld charge %d maxBlock %d spread %d\n",n,family,test,left,mid,end,expected,actual,stay.size(),forced.size(),fullCost(q),B,checkPenalty(q,w),maxBlock,extendC);
     for(int j=left;j<end;++j)fprintf(stderr,"%d->%d/%d ",origin.p[j],q[j],a.p[j]);
     fprintf(stderr,"\n");return 2;
    }
    assert(a.p==(actual?q:origin.p));
    assertState(a,w);
    ++tried;
    count[push]+=actual;
   }
  }
 }
 assert(count[0]&&count[1]);
 printf("%ld lift checks, %ld left and %ld right moves applied.\n",tried,count[0],count[1]);
}
