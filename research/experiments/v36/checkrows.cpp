#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 ll count=0,valid=0,inside=0,better=0,newOnes=0,imp=0,bad=0;
 for(int t=0;t<560;t++){
  int n=2+randomBits.range(7);auto s=generateCase(n,t,t%5==3);
  for(int k=0;k<4;k++){
   int l=t%4?0:randomBits.range(n-1),r=t%4?n:l+2+randomBits.range(n-1-l);
   int m=r-l;
   int z=k==0?1:2+randomBits.range(18);
   bool rev=k&1;
   auto gen=[&](bool mix,int*a){
    auto p=s.p;
    if(mix)for(int h=0;h<15*n;h++){
     int j=l+randomBits.range(m-1);
     swap(p[j],p[j+1]);if(!precedence(p))swap(p[j],p[j+1]);
    }
    for(int i=0;i<m;i++)a[i]=p[rev?r-1-i:l+i];
   };
   gen(k>=2,meet.ref);
   for(int h=0;h<z;h++)gen(true,meet.x[h]);
   int seen[256][8]={};
   for(int j=0;j<z;j++){
    for(int a=0;a<(1<<n);a++){
     if(a&~(((1<<m)-1)<<l))continue;
     int i=0,q=0,M=0;
     while(i<m&&(a>>meet.ref[i]&1))M|=1<<meet.ref[i++];
     while(q<m&&(a>>meet.x[j][q]&1))M|=1<<meet.x[j][q++];
     if(M!=a||i==m)continue;
     seen[a][meet.ref[i]]|=1<<j;seen[a][meet.x[j][q]]|=1<<j;
    }
   }
   ++count;meet.solve(s,l,r,z,rev,1.e6);
   auto p=s.p;
   double best=-1e50,single=-1e50;bool match=false;
   do{
    if(!validOrder(p))continue;
    valid++;int M=0,S=-1;bool ok=true;
    for(int i=0;i<m&&ok;i++){
     int v=p[rev?r-1-i:l+i];
     if(!seen[M][v])ok=false;
     S&=seen[M][v];M|=1<<v;
    }
    if(!ok)continue;
    inside++;match|=meet.solution==p;newOnes+=!S;
    double gain=tangent(s,p);best=max(best,gain);if(S)single=max(single,gain);
   }while(next_permutation(p.begin()+l,p.begin()+r));
   if(best<-1.e20){bad++;assert(meet.solution.empty());}
   else{
    assert(match&&abs(tangent(s,meet.solution)-best)<1.e-10);
    better+=best>1.e-10;imp+=best>single+1.e-10;
   }
  }
 }
 cout<<count<<" schedules, "<<valid<<" legal, "<<inside<<" in domain, "<<newOnes<<" require a transfer, "<<better<<" improving, "<<imp<<" better than any pair, "<<bad<<" infeasible\n";
 for(int h=0;h<3;h++){
  auto s=generateCase(500,0,false);
  iota(meet.ref,meet.ref+500,0);
  for(int q=0;q<64;q++){
   iota(meet.x[q],meet.x[q]+500,0);
   if(!h)reverse(meet.x[q],meet.x[q]+500);
   if(h==1)shuffle(meet.x[q],meet.x[q]+500,shuffler);
  }
  meet.solve(s,0,N,64,false,1.e5);
  assert(meet.ct<meet.Z&&validOrder(meet.solution));
  cout<<"500 agents, "<<meet.ct<<" records\n";
 }
}
