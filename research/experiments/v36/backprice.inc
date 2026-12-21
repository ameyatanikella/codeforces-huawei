 // The relaxed state stores a last piece and a time, but no consumed
 // set. Transitions always advance time. An actual forward state can
 // remove arcs pointing at a consumed piece before taking its estimate.
 struct Advice{
  Mask list;
  int count;
  double price[5];int nxt[5];
  void clear(){count=0;list={};}
  double ask(Mask a,const Job *piece,const Job&z,int mode)const{
   if(!mode)return count?price[0]:-.85;
   for(int j=0;j<count;j++){
    int v=nxt[j];
    if(a.has(v)&&(mode==1||!(piece[v].pred&a)))return price[j];
   }
   return count?max(-1.,min(-.18,price[count-1]-.14)):-1.;
  }
 } advice[M][505];
 double rely=atof(envs("FUTURE",".47")),futureCash=atof(envs("FC",".72")),futureDecay=atof(envs("FD",".55")),futureArc=atof(envs("FA",".6")),futureSlot=atof(envs("FS",".42"));
 int accuracy=atoi(envs("AVAIL","2")),opened=atoi(envs("OPENED","0")),saved=atoi(envs("OPTIONS","4")),limitTime=atoi(envs("BAND","38"));
 void guide(const State&s,int l,int r,bool rev){
  int m=units,L=pi[m];
  ll so[505],sp[505];
  for(int t=0;t<=L;t++){
   so[t]=rev?s.PP[r]-s.PP[r-t]:s.PO[l+t]-s.PO[l];
   sp[t]=rev?s.PO[r]-s.PO[r-t]:s.PP[l+t]-s.PP[l];
  }
  auto pop=[&](int i,int j){
   int a=job[i].last,b=job[j].from;return rev?net.byArc[b][a]:net.byArc[a][b];
  };
  double due[M],inv=INV_B/unit;
  int cur=m-1;
  for(int i=0;i<m;i++){
   auto&d=advice[i][L];d.clear();d.count=1;d.nxt[0]=m;d.price[0]=value[i][m];
  }
  for(int t=L-1;t>=0;t--){
   while(pi[cur]>t)--cur;
   Mask available={};
   for(int i=0;i<m;i++){
    auto&z=job[i];int end=t+z.len;
    if(end>L||t<z.early||t>z.late||abs(t-pi[i])>limitTime)continue;
    available.mark(i);
    int j=t<=pi[i]?t:end;
    ll bill=z.p*(so[j]-so[pi[i]])-z.o*(sp[j]-sp[pi[i]]);
    auto &b=advice[i][end];
    double f=b.count?clamp(b.price[0],-1.25,.97):-.81;
    due[i]=futureDecay*f-futureCash*clamp(bill*inv,-1.15,2.)+futureSlot*net.bySlot[rev?r-1-t:l+t][z.from];
   }
   for(int i=0;i<=m;i++){
    auto&v=job[i];auto&a=advice[i][t];a.clear();
    int begin=t-v.len;
    if(i!=m&&(begin<0||begin<v.early||begin>v.late||abs(begin-pi[i])>limitTime))continue;
    if(i==m&&t!=0)continue;
    auto p=v.pref;
    if(i+1<m)p.mark(i+1);
    p.mark(cur);
    if(i<m)p.del(i);
    p=p&available;
    while(p){
     int j=p.pop();if(i!=m&&v.pred.has(j))continue;
     double x=value[i][j]+due[j]+futureArc*pop(i,j);
     if(a.count==saved&&a.price[saved-1]>=x)continue;
     int k=min(a.count,saved-1);
     while(k&&a.price[k-1]<x){a.price[k]=a.price[k-1];a.nxt[k]=a.nxt[k-1];--k;}
     a.price[k]=x;a.nxt[k]=j;a.count=min(saved,a.count+1);
    }
    for(int j=0;j<a.count;j++)a.list.mark(a.nxt[j]);
   }
  }
 }
