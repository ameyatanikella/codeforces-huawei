#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();int total=0,nfeas=0,elsewhere=0,discount=0;
 for(int t=0;t<180;t++){
  int n=3+randomBits.range(17);
  auto a=generateCase(n,t,false);auto&b=clearing;
  b.mask=1;b.prepare(a);
  for(int u=0;u<n;u++)for(int v=0;v<n;v++)if(canBeAdj(u,v)){
   total++;ll hi=1LL<<61;int idx=-1;
   for(int g=0;g<=n-2;g++){
    if(g<lo[u]||g>::hi[u]||g+1<lo[v]||g+1>::hi[v])continue;
    vector<int>p;
    for(int i:a.p)if(i!=u&&i!=v)p.push_back(i);
    p.insert(p.begin()+g,v);p.insert(p.begin()+g,u);
    if(!precedence(p))continue;
    ll change=fullCost(p)-a.cost;
    if(change<hi)hi=change,idx=g;
   }
   ll q=b.price(a,u,v);
   if(hi!=q){cerr<<t<<' '<<n<<' '<<u<<' '<<v<<' '<<hi<<' '<<q<<endl;return 1;}
   if(idx>=0){
    nfeas++;discount+=q<0;
    elsewhere+=min(abs(idx-a.pos[u]),abs(idx+1-a.pos[v]))>2;
   }
  }
 }
 cout<<total<<" oriented pairs, "<<nfeas<<" permitted, "<<discount<<" cheaper, "<<elsewhere<<" move both further than two slots."<<endl;
}
