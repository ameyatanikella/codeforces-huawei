#define main readEpochs
#include "epochread.cpp"
#undef main
int main(int argc,char**argv){
 filesystem::path dir(argv[1]);
 cout<<"file,seed,n,b,den,temp,current,lag,active,new,reverse,motion,jump,fixed,survive,toOther,close\n";
 vector<string> cases;
 for(auto&p:filesystem::directory_iterator(dir)){
  string name=p.path().filename();
  if(name.ends_with("_thermalpath.out"))cases.push_back(name.substr(0,name.find("_thermalpath")));
 }
 sort(cases.begin(),cases.end());
 for(auto k:cases){
  int n=stoi(k.substr(k.find("_N")+2));if(n<180)continue;
  string a=(dir/(k+"_thermalpath")).string(),b=a+":ROUTE_RNG=93871";
  auto R=readOutput(a,n),Q=readOutput(b,n);
  int same=0;for(int i=0;i<n;i++)same+=R.next[i]==Q.next[i];
  if(same>.985*n)continue;
  for(int seed=0;seed<2;seed++){
   auto t=get(seed?b:a,n);
   if(t.size()<60)continue;
   long long counts[10][12]={};
   double temps[10]={};
   auto&target=seed?Q:R;auto&other=seed?R:Q;
   for(int i=8;i+8<int(t.size());i++){
    auto&r=t[i];auto&p=t[i-1];int dec=min(9,int(r.fraction*10));
    auto&o=counts[dec];o[0]+=n;temps[dec]+=n*r.temp;
    for(int u=0;u<n;u++){
     bool diff=r.next[u]!=p.next[u],fresh=diff,active=false;
     int d=abs(r.pos[u]-p.pos[u]);bool stay=true;
     for(int z=1;z<=8;z++){
      if(r.next[u]==t[i-z].next[u])fresh=false;else active=true;
      if(r.next[u]!=t[i+z].next[u])stay=false;
     }
     o[1]+=diff;o[2]+=t[i-8].next[u]!=r.next[u];o[3]+=active;o[4]+=fresh;
     o[5]+=diff&&r.next[u]==t[i-2].next[u];
     o[6]+=min(12,d);o[7]+=d>max(3,n/30);o[8]+=diff&&stay;
     o[9]+=diff&&r.next[u]==target.next[u];o[10]+=diff&&r.next[u]==other.next[u];
     o[11]+=fresh&&r.next[u]==other.next[u];
    }
   }
   for(int h=0;h<10;h++){
    auto&o=counts[h];if(!o[0])continue;
    cout<<k<<','<<seed<<','<<n<<','<<h<<','<<o[0]<<','<<temps[h]/o[0];
    for(int z=1;z<12;z++)cout<<','<<double(o[z])/o[0];
    cout<<'\n';
   }
  }
 }
}
