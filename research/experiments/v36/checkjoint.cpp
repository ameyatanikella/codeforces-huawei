#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 ll cases=0,legal=0,reachable=0,wins=0,missing=0,naive=0;
 for(int h=0;h<640;h++){
  int n=2+randomBits.range(7);auto s=generateCase(n,h,h%5==2);
  for(int r=0;r<3;r++){
   int a=h%3==0?randomBits.range(n-1):0,b=h%3==0?a+2+randomBits.range(n-1-a):n,m=b-a;
   auto prior=[&](bool permute){
    auto q=s.p;
    for(int it=0;permute&&it<8*n;it++){
     int i=a+randomBits.range(m-1);
     swap(q[i],q[i+1]);if(!precedence(q))swap(q[i],q[i+1]);
    }
    return vector<int>(q.begin()+a,q.begin()+b);
   };
   auto p=prior(r!=0),q=prior(true);
   int d=0;for(int i=0;i<m;i++)for(int j=0;j<i;j++)d+=find(q.begin(),q.end(),p[i])<find(q.begin(),q.end(),p[j]);
   for(int rev=0;rev<2;rev++){
    ll before=joint.scans;
    joint.solve(s,a,b,p.data(),q.data(),rev);
    assert(joint.scans-before==d+m&&joint.count<=1+m+2*d);
    if(rev)reverse(p.begin(),p.end()),reverse(q.begin(),q.end());
    auto order=s.p;
    double best=-1e50;
    bool has=false;cases++;
    do{
     ++naive;
     if(!validOrder(order))continue;
     legal++;
     int i=0,j=0;bool seen[10]={},ok=true;
     for(int k=0;k<m;k++){
      while(i<m&&seen[p[i]])i++;
      while(j<m&&seen[q[j]])j++;
      int v=order[rev?b-1-k:a+k];
      if(v!=p[i]&&v!=q[j]){ok=false;break;}
      seen[v]=true;
     }
     if(!ok)continue;
     reachable++;has|=order==joint.solution;
     best=max(best,tangent(s,order));
    }while(next_permutation(order.begin()+a,order.begin()+b));
    if(best<-1e30){assert(joint.solution.empty());missing++;}
    else{
     if(!has||abs(best-tangent(s,joint.solution))>1e-10)abort();
     wins+=best>1e-10;
    }
   }
  }
 }
 cout<<cases<<" exact schedules, "<<naive<<" orders, "<<legal<<" legal, "<<reachable<<" in domain, "<<wins<<" positive, "<<missing<<" infeasible\n";
 for(int j=0;j<2;j++){
  auto s=generateCase(500,0,false);auto q=s.p;reverse(q.begin(),q.end());long long ct=joint.scans;
  joint.solve(s,0,N,s.p.data(),q.data(),j);
  assert(joint.scans-ct==125250&&joint.count==250001&&validOrder(joint.solution));
 }
 cout<<"500 jobs, 2 x 250001 records OK\n";
}
