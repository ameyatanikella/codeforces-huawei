struct LinkGraph{
 struct E{int u,v;double val,left,right,la,ra;};
 vector<E>edges;
 vector<int>in[506],out[506];
 int ix[505][505];
 vector<float>loss[506];
 float prior[505][505];
 double scale,gamma;
 void add(int a,int b){
  if(ix[a][b])return;
  int e=edges.size();ix[a][b]=e;
  edges.push_back({a,b,(weight[a][b]-res[a]-bid[b])/scale,0,0,0,0});
  in[b].push_back(e);out[a].push_back(e);
 }
 double penalty(int a,int b,int c){
  if(a==c||isAnc(a,c))return -6;
  for(int j=0;j<ANC_W;j++){
   uint64_t mask=DESC_BS[a*ANC_W+j]&ANC_BS[c*ANC_W+j];
   if(j==(b>>6))mask&=~(1ull<<(b&63));
   if(mask)return -6;
  }
  int l=max({lowP[a]+1,lowP[b],lowP[c]-1}),h=min({highP[a]+1,highP[b],highP[c]-1});
  if(l>h)return -6;
  auto f=[&](int k){return prof[a][k-1]+prof[b][k]+prof[c][k+1];};
  int len=h-l+1;
  while(l<h){int m=(l+h)/2;if(f(m+1)<f(m))l=m+1;else h=m;}
  double debt=max(0.,(f(l)*INV_B-.5*(tax[a][b]+tax[b][c]))/scale);
  return -min(2.,gamma*debt+.25/(len+1));
 }
 void build(){
  if(N<50)return;
  scale=.001+38./QG_EST;
  gamma=atof(envs("TAX",".18"));
  int width=clamp(atoi(envs("WIDTH","12")),4,24);
  edges.push_back({});
  for(int a=0;a<N;a++){
   int b[505],k=0;
   for(int j:preferred[a])if(weight[a][j]>-100&&k++<width)add(a,j);
   k=0;
   for(int i=0;i<N;i++)if(weight[i][a]>-100)b[k++]=i;
   int z=min(width,k);
   partial_sort(b,b+z,b+k,[&](int u,int v){return weight[u][a]-res[u]>weight[v][a]-res[v];});
   for(int j=0;j<z;j++)add(b[j],a);
  }
  for(int a=0;a<N;a++){
   auto&r=loss[a];r.reserve(in[a].size()*out[a].size());
   for(int i:in[a])for(int j:out[a])r.push_back(penalty(edges[i].u,a,edges[j].v));
  }
  for(int turn=0;turn<14;turn++){
   for(int a=0;a<N;a++){
    auto&from=in[a];auto&to=out[a];auto&g=loss[a];
    double inc[506],go[506],r[506],c[506];
    int ni=from.size(),no=to.size();
    if(!ni||!no)continue;
    for(int i=0;i<ni;i++){auto&e=edges[from[i]];inc[i]=e.val+e.left;r[i]=-100;}
    for(int j=0;j<no;j++){auto&e=edges[to[j]];go[j]=e.val+e.right;c[j]=-100;}
    for(int i=0;i<ni;i++)for(int j=0;j<no;j++){
     double val=inc[i]+go[j]+g[i*no+j];
     r[i]=max(r[i],val);c[j]=max(c[j],val);
    }
    auto send=[&](const vector<int>&idx,double*m,double*side,bool incoming){
     double first=-100,second=-100;int h=0;
     for(int i=0;i<(int)idx.size();i++){
      if(m[i]>first)second=first,first=m[i],h=i;else second=max(second,m[i]);
     }
     for(int i=0;i<(int)idx.size();i++){
      auto&e=edges[idx[i]];
      double v=clamp(m[i]-side[i]-(h==i?second:first),-1.4,1.4);
      if(incoming)e.ra=v;else e.la=v;
     }
    };
    send(from,r,inc,true);send(to,c,go,false);
   }
   for(auto&e:edges){e.left+=(e.la-e.left)*.44;e.right+=(e.ra-e.right)*.44;}
  }
  double factor=atof(envs("FACTOR","1"));
  double attenuation=atof(envs("REST",".65"));
  for(int i=1;i<(int)edges.size();i++){
   auto&e=edges[i];prior[e.u][e.v]=factor*clamp(e.left+e.right+attenuation*e.val,-1.,1.);
  }
 }
};
static LinkGraph market;
