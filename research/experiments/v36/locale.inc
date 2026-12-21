// Rebuild both directed request lists from a changing bipartite graph of
// opportunities. Interior arcs from the walk can enter the graph even
// if they would never have passed the initial static cutoff.
struct Exchange{
 static constexpr int cap=64;
 struct Edge{int v;double value;};
 int out0[505][24],in0[505][12],nout[505],nin[505];
 double ask[505],pay[505],left[505],right[505],highest[505],backup[505];
 Edge a[505][cap];int n[505];int time[505][505]={},clock0=0;
 double start=atof(envs("START",".073")),finish=atof(envs("STOP",".90")),gap=atof(envs("GAP0",".135"));
 double strength=atof(envs("METRIC",".49")),relax=atof(envs("DUAL",".35")),addition=atof(envs("EXTRA",".53"));
 int flags=atoi(envs("LIST","7")),density=atoi(envs("WIDE","10"));
 ll arcs=0,banned=0,changed=0,total=0,forced=0,cycles=0;
 double next=start;
 void setup(){
  for(int i=0;i<N;i++){
   nout[i]=PREFN[i];nin[i]=nr[i];ask[i]=res[i];pay[i]=bid[i];
   copy_n(preferred[i].data(),nout[i],out0[i]);copy_n(invQ[i],nr[i],in0[i]);
  }
 }
 void update(const State&s,RNG&r,double frac,int limit){
  if(frac<next||frac>finish)return;
  next=frac+gap;if(cycles++==0)setup();
  ++clock0;clearing.prepare(s);
  double unit=.001+38*min(.01,s.invQG),rate=INV_B/unit;
  fill_n(n,N,0);
  auto put=[&](int i,int j){
   if(j<0||time[i][j]==clock0||n[i]==cap||weight[i][j]<-1e7)return;
   time[i][j]=clock0;
   ll q=clearing.price(s,i,j);
   bool nope=q==(ll(1)<<61);banned+=nope;arcs++;
   double z=(q-clearing.regret*(clearing.best[i]+clearing.best[j]))*rate;
   double tax0=nope?clearing.prohibit:clamp(z,-.91,2.);
   clearing.fee[i][j]=tax0;
   double f=sv(i,j)*s.invQG-.002*rv(i,j)-toll*tax[i][j]-strength*unit*tax0;
   a[i][n[i]++]={j,f};
  };
  for(int i=0;i<N;i++){
   for(int j=0;j<nout[i];j++)put(i,out0[i][j]);
   if(flags&4){
    for(int j=0;j<recent.count;j++)put(i,recent.next[i][j]);
    int pos=s.pos[i];
    for(int j=0;j<density;j++)put(i,s.at(pos+r.range(43)-21));
   }
  }
  if(flags&8)for(int i=0;i<N;i++)for(int j=0;j<nin[i];j++)put(in0[i][j],i);
  copy_n(ask,N,left);copy_n(pay,N,right);
  for(int pass=0;pass<4;pass++){
   fill_n(highest,N,-1e8);fill_n(backup,N,-1e8);
   for(int i=0;i<N;i++)for(int k=0;k<n[i];k++){
    const auto&e=a[i][k];int v=pass&1?e.v:i;
    double q=e.value-(pass&1?left[i]:right[e.v]);
    if(q>highest[v])backup[v]=highest[v],highest[v]=q;
    else if(q>backup[v])backup[v]=q;
   }
   for(int i=0;i<N;i++)if(highest[i]>-1){
    auto&d=pass&1?right[i]:left[i];
    d=.4*d+.6*(.48*highest[i]+.52*(backup[i]>-1?backup[i]:highest[i]));
   }
  }
  for(int i=0;i<N;i++){
   bid[i]=(1.-relax)*pay[i]+relax*right[i];
   res[i]=(1.-relax)*ask[i]+relax*left[i];
  }
  double inc[505][12];
  if(flags&2)fill_n(nr,N,0);
  for(int i=0;i<N;i++){
   auto *v=a[i];int size=min(n[i],24);
   if(flags&1){
    partial_sort(v,v+size,v+n[i],[&](const Edge&x,const Edge&y){
     return x.value-alpha*bid[x.v]>y.value-alpha*bid[y.v];
    });
    preferred[i].resize(size);PREFN[i]=size;
    for(int k=0;k<size;k++){
     int u=v[k].v;
     preferred[i][k]=u;PREF[24*i+k]=u;
     changed+=find(out0[i],out0[i]+nout[i],u)==out0[i]+nout[i];total++;
    }
   }
   if(flags&2)for(int u=0;u<n[i];u++){
    int j=v[u].v,p=nr[j];double q=v[u].value-alpha*res[i];
    if(p>=12&&inc[j][11]>=q)continue;
    int b=min(p,11);
    while(b>0&&inc[j][b-1]<q)inc[j][b]=inc[j][b-1],invQ[j][b]=invQ[j][b-1],--b;
    inc[j][b]=q;invQ[j][b]=i;nr[j]=min(12,p+1);
   }
   if(flags&1){rerank(s,i);fillQ(i,limit);}
  }
 }
} exchange0;
