// Each accepted join contracts two paths after choosing their best joint
// position. Every job stays scheduled, including those not yet contracted.
struct Zipper{
 struct Pair{int u,v;double value;};
 vector<Pair>pairs;
 bool bound[506];
 double score[506][506],vote[506][506];
 int passes=0,joins=0;
 double scale;
 void setup(){
  scale=.001+38./QG_EST;
  for(int a=0;a<N;a++){
   int taken=0;
   for(int b:preferred[a]){
    if(taken++>=12)break;
    double s=(weight[a][b]-res[a]-bid[b])/scale;
    pairs.push_back({a,b,s});
   }
  }
 }
 // A=[l,i), B=[j,r). Put the joint chain at any cut k between
 // the two groups. Intervening jobs left of k move left by the
 // size of A. Jobs right of k move right by the size of B.
 bool join(State&s,int u,int v,int limit,double margin,double costWeight){
  auto&ord=s.p;
  int a=s.pos[u],b=s.pos[v];
  if(bound[v]||(a+1<N&&bound[ord[a+1]]))return false;
  int al=a,br=b+1;
  while(al&&bound[ord[al]])--al;
  while(br<N&&bound[ord[br]])++br;
  bool rev=a>b;
  int l=rev?b:al,i=rev?br:a+1,j=rev?al:b,r=rev?a+1:br;
  int m=i-l,n=r-j;
  if(i>j||m+n>limit)return false;
  if(a+1==b){bound[v]=true;return true;}
  int x=rev?ord[j]:ord[l],y=rev?ord[i-1]:ord[r-1];
  int low=i,high=j;
  for(int h=l;h<i;h++){
   int d=ord[h],off=h-i+(rev?n:0);
   low=max(low,lo[d]-off);high=min(high,hi[d]-off);
   for(int w:succ[d]){
    int pos=s.pos[w];
    if(rev&&pos>=j&&pos<r)return false;
    if(pos>=i&&pos<j)high=min(high,pos);
   }
  }
  for(int h=j;h<r;h++){
   int d=ord[h],off=h-j-(rev?m:0);
   low=max(low,lo[d]-off);high=min(high,hi[d]-off);
   for(int w:pred[d]){
    int pos=s.pos[w];if(pos>=i&&pos<j)low=max(low,pos+1);
   }
  }
  if(low>high)return false;
  for(int k=i;k<high;k++)if(lo[ord[k]]>k-m){high=k;break;}
  for(int k=j-1;k>=low;k--)if(hi[ord[k]]<k+n){low=k+1;break;}
  if(low>high)return false;
  int back=l?ord[l-1]:N,front=r==N?N:ord[r];
  double base=score[u][v]-score[back][ord[l]]-score[ord[r-1]][front];
  if(i<j)base-=score[ord[i-1]][ord[i]]+score[ord[j-1]][ord[j]];
  else base-=score[ord[i-1]][ord[j]];
  ll ao=s.PO[i]-s.PO[l],ap=s.PP[i]-s.PP[l],bo=s.PO[r]-s.PO[j],bp=s.PP[r]-s.PP[j];
  ll common=(rev?bo*ap-ao*bp:0)-s.PO[i]*ap+s.PP[i]*ao+s.PP[j]*bo-s.PO[j]*bp;
  double best=margin;int at=-1;
  for(int k=low;k<=high;k++){
   if(k<j&&bound[ord[k]])continue;
   double val=base;
   if(k>i)val+=score[back][ord[i]]+score[ord[k-1]][x];else val+=score[back][x];
   if(k<j)val+=score[y][ord[k]]+score[ord[j-1]][front];else val+=score[y][front];
   if(i<k&&k<j)val-=score[ord[k-1]][ord[k]];
   ll dc=common+s.PO[k]*(ap+bp)-s.PP[k]*(ao+bo);
   if(s.cost<=B&&s.cost+dc>B)continue;
   val-=costWeight*dc*INV_B;
   if(val>best)best=val,at=k;
  }
  if(at<0)return false;
  int tmp[505],h=0;
  auto take=[&](int a,int b){copy(ord.data()+a,ord.data()+b,tmp+h);h+=b-a;};
  take(i,at);take(al,a+1);take(b,br);take(at,j);
  if(h!=r-l)abort();
  if(getenv("VERIFY")){
   auto q=ord;copy_n(tmp,h,q.data()+l);
   double old=0,now=0;
   for(int w=1;w<N;w++){old+=score[ord[w-1]][ord[w]];now+=score[q[w-1]][q[w]];}
   if(!validOrder(q)||fabs(now-old-costWeight*(fullCost(q)-s.cost)*INV_B-best)>1e-9)abort();
  }
  copy_n(tmp,h,ord.data()+l);
  s.cost+=common+s.PO[at]*(ap+bp)-s.PP[at]*(ao+bo);
  s.rebuild(l,r-1);bound[v]=true;
  return true;
 }
 void round(State&s,RNG&rng,int limit,double margin,double costWeight,double jitter){
  fill_n(bound,N,false);
  for(auto &p:pairs)p.value=(weight[p.u][p.v]-res[p.u]-bid[p.v])/scale+jitter*(rng.uni()-.5);
  sort(pairs.begin(),pairs.end(),[](auto&a,auto&b){return a.value>b.value;});
  for(auto &q:pairs)if(join(s,q.u,q.v,limit,margin*scale,costWeight))joins++;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
  if(getenv("VERIFY")&&(!validOrder(s.p)||fullCost(s.p)!=s.cost))abort();
  passes++;
 }
 void build(State&s,RNG&rng,double stop){
  if(N<35||elapsed()>=stop)return;
  setup();
  double beta=1./max(1.,Qsum+N*77.);
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)score[u][v]=sv(u,v)*beta-.002*rv(u,v);
  int tries=integer0("PASSES",12);
  double noise=atof(envs("NOISE",".22"));
  State ref=s,t=s;
  for(int i=0;i<tries&&elapsed()<stop;i++){
   if(i&&i%6==0)t=ref;
   bool push=i%6==0||i%6==3;
   if(i%6==3)t=s;
   double price=t.cost>B?5.:(push?1.25:1.);
   round(t,rng,3+rng.range(12),push?-.18:.0000001,price,i?noise:0.);
   if(t.cost<=B&&(s.cost>B||t.F()>s.F()+1.e-12)){s=t;offerBest(s);}
   if(t.cost<=B)for(int j=1;j<N;j++)vote[t.p[j-1]][t.p[j]]++;
  }
 }
 static int integer0(const char*e,int value){auto v=getenv(e);return v?atoi(v):value;}
} zipper;
