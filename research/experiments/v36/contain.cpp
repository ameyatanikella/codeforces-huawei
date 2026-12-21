#define main epoch_entry
#include "epochread.cpp"
#undef main
// Hitting sets of observed arcs and positions. Separate contacts with
// the other outcome from contacts made with the outcome in this walk.
static int hits[505][505],current[505][505],count0[505][505];
void overlap(const string&name,int seed,int n,const vector<Record>&t,const Record&goal,const Record&ind){
 int m=t.size();if(m<60)return;
 int same=0;
 for(int i=0;i<n;i++)same+=goal.next[i]==ind.next[i];
 if(same>.985*n)return;
 for(auto [a,b]:vector<pair<int,int>>{{0,10},{0,25},{0,50},{0,75},{0,90},{0,100},{25,50},{25,75},{25,100},{50,75},{50,90},{50,100},{75,100},{90,100}}){
  int nrow=0;for(int i=0;i<n;i++){
   fill_n(hits[i],n+1,0);
   fill_n(current[i],n+1,0);fill_n(count0[i],n+1,0);
  }
  int end=0;for(int k=0;k<m;k++)if(t[k].fraction*100>=a&&t[k].fraction*100<b){
   nrow++;end=k;
   auto&x=t[k];
   for(int i=0;i<n;i++){
    hits[i][x.next[i]]++;
    current[i][x.pos[i]]++;
    if(!k||t[k-1].next[i]!=x.next[i])count0[i][x.next[i]]++;
   }
  }
  if(!nrow)continue;
  int unique=0,deg1=0,deg3=0,hit=0,hit2=0,miss=0,error=0,port=0,other=0,slot=0,rare=0,rare2=0,raw=0,modified=0,seen=0,low=0,high=0,firm=0,fail=0,pc=0,locks=0,off=0;
  for(int i=0;i<n;i++){
   int u=goal.next[i],v=ind.next[i],w=t[end].next[i];
   bool new0=u!=w,new1=v!=w;
   hit+=hits[i][u]>0;hit2+=hits[i][v]>0;
   miss+=new0;error+=new1;port+=current[i][goal.pos[i]]>0;other+=current[i][ind.pos[i]]>0;
   int d=0,most=0,q=0,r=0,z=0;
   for(int j=0;j<=n;j++)if(hits[i][j]){
    d++;most=max(most,hits[i][j]);q+=hits[i][j]>hits[i][u]&&j!=w;
    r+=hits[i][j]>hits[i][v]&&j!=w;
    z+=count0[i][j]>count0[i][v]&&j!=w;
   }
   unique+=d;deg1+=d<=1;deg3+=d<=3;
   rare+=new0&&(hits[i][u]>0);rare2+=new1&&(hits[i][v]>0);
   if(new1){
    raw+=hits[i][v]&&r<5;seen+=hits[i][v]&&r<12;
    modified+=hits[i][v]&&z<5;
    pc+=v<n&&current[i][ind.pos[i]];
   }
   if(new0)high+=hits[i][u]&&q<5;
   if(most>=nrow*.975){
    firm++;fail+=hits[i][u]!=most;
    off+=hits[i][v]!=most;
   }
   if(most==nrow){locks++;low+=hits[i][u]!=most;}
  }
  double z=1./n,x=1./max(1,miss),y=1./max(1,error);
  cout<<name<<','<<seed<<','<<a<<','<<b<<','<<n<<','<<nrow<<','<<unique*z<<','<<deg1*z<<','<<deg3*z
      <<','<<hit*z<<','<<hit2*z<<','<<port*z<<','<<other*z<<','<<miss*z<<','<<error*z<<','<<rare*x<<','<<rare2*y<<','<<high*x<<','<<raw*y<<','<<seen*y<<','<<modified*y<<','<<firm*z<<','<<fail*z<<','<<off*z<<','<<locks*z<<','<<low*z<<'\n';
 }
}
int main(int argc,char**argv){
 cout<<"id,seed,a,b,n,rows,degree,one,three,self,other,pos,pos2,miss,miss2,rare,rare2,rank5,r5,r12,c5,stable,error,disagree,lock,lost\n";
 filesystem::path d(argv[1]);vector<string> names;
 for(auto&p:filesystem::directory_iterator(d)){
  string name=p.path().filename();if(!name.ends_with("_thermalpath.out"))continue;
  names.push_back(name.substr(0,name.find("_thermalpath")));
 }
 sort(names.begin(),names.end());
 for(auto&name:names){
  int n=stoi(name.substr(name.find("_N")+2));if(n<180)continue;
  string s=(d/(name+"_thermalpath")).string(),p=s+":ROUTE_RNG=93871";
  auto q=readOutput(s,n),r=readOutput(p,n);
  overlap(name,0,n,get(s,n),q,r);overlap(name,1,n,get(p,n),r,q);
 }
}
