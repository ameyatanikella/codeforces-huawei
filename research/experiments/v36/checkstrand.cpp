#define USE_DRIVER
#include "audit36.cpp"
static Strands part;
int main(){
 T_START=chrono::steady_clock::now();
 ll count=0,feasible=0,legal=0,win=0,substr=0;
 for(int t=0;t<195;t++){
  int n=2+randomBits.range(7);
  State base=generateCase(n,t,t%4==1);
  net.n=1+randomBits.range(24);
  for(int h=0;h<net.n;h++){
   vector<int>r=base.p;
   for(int k=0;k<70;k++){
    int j=randomBits.range(n-1);swap(r[j],r[j+1]);
    if(!precedence(r))swap(r[j],r[j+1]);
   }
   copy_n(r.data(),n,net.p[h]);
  }
  for(int u=0;u<4;u++){
   State s=base;auto&b=part;b.lanes=1+randomBits.range(6);
   b.mode=randomBits.range(5);b.maxLen=1+randomBits.range(4);b.d=1+randomBits.range(7);
   b.tickets=1+randomBits.range(40);b.start=.6*randomBits.uni();
   b.sol.clear();b.scan(s,randomBits,1.e4);assert(!b.sol.empty());count++;
   // Enumerate ordinary schedules. Each ordinary step must be represented
   // in the table after forgetting the marked runs, including source jobs.
   bool seen[1<<8][8]={};
   for(int k=0;k<b.rows;k++){
    int mask=0;
    for(int j=0;j<b.m;j++){
     int v=b.regular[k][j];
     seen[mask][v]=true;mask|=1<<v;
    }
   }
   auto p=base.p;
   double best=-1.e40;
   do{
    if(!validOrder(p))continue;
    feasible++;bool ok=true;int mask=0,pos=0;
    for(int i=0;i<n;){
     int x=p[i],u=b.owners[x];
     if(u>=0){
      auto&a=b.z[u];int c=0;
      if(i+a.len>n||a.a>pos||a.b<pos){ok=false;break;}
      for(int j=a.left;j<a.right;j++)c+=p[i++]!=base.p[j];
      if(c){ok=false;break;}
     }else{
      if(!seen[mask][x]){ok=false;break;}
      mask|=1<<x;pos++;i++;
     }
    }
    if(ok){legal++;best=max(best,tangent(base,p));}
   }while(next_permutation(p.begin(),p.end()));
   double found=tangent(base,b.sol);
   if(abs(best-found)>1.e-10){cerr<<t<<" "<<u<<" "<<n<<" "<<best<<" "<<found<<endl;return 3;}
   win+=best>1.e-9;
   for(int j=0;j<b.npart;j++)substr+=b.z[j].len>1;
  }
 }
 cout<<"Strands "<<count<<" exact neighborhoods, "<<feasible<<" valid permutations, "<<legal<<" represented, "<<substr<<" multi-job runs, "<<win<<" with improving tangent."<<endl;
}
