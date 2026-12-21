// Store sparse observed ideal extensions rather than entire route copies.
// Upper bits are the subset fingerprint, low nine bits the next job + 1.
struct Book{
 using U64=uint64_t;
 static constexpr int M=4096,H=M*2,K=M+2;
 static constexpr U64 mask=~U64(511);
 struct Back{unsigned short prev,item;};
 struct Table{
  int ref[H];
  U64 code[K];
  int head[K],count;
  ll out[K];
  void clear(){memset(ref,0,sizeof(ref));count=0;}
  int get(U64 key,bool insert=false){
   unsigned b=(key*0x9e3779b97f4a7c15ULL)>>(64-13);
   while(ref[b]&&code[ref[b]]!=key)b=(b+1)&(H-1);
   if(insert&&!ref[b]){
    ref[b]=++count;code[count]=key;head[count]=-1;
   }
   return ref[b];
  }
 } tables[2];
 struct Label{double value;int tail,next;};
 Label lanes[2][K];Back choices[505][K];
 U64 previous[505],seen[505][M+4],key[505];
 int hits[505],additions[505];
 int n=0,miss=0;ll cells=0,links=0,steps=0;
 double start=atof(envs("BEG",".28")),next=start;
 int size=atoi(envs("ROWS","10600")),adaptive=atoi(envs("ENTROPY","0"));
 Book(){
  RNG r(82919357);for(auto&v:key)v=r.next()&mask;
 }
 void save(const State&s,double frac){
  if(frac<next||n>=size)return;
  n++;next+=(.986-start)/size;
  U64 code=0;
  for(int i=0;i<N;i++){
   int v=s.p[i];
   U64 tag=code|(v+1);code^=key[v];
   if(previous[i]==tag)continue;
   previous[i]=tag;hits[i]++;
   U64 h=tag*0x9e3779b97f4a7c15ULL;
   int b=h>>(64-10);
   U64*q=seen[i]+4*b;
   int k=0;
   for(;k<4&&q[k]&&q[k]!=tag;k++);
   if(k<4&&q[k]==tag)continue;
   additions[i]++;
   if(k==4)k=(n^(h>>27))&3,miss++;
   q[k]=tag;
  }
 }
 void steer(const State&s,RNG&r){
  if(!adaptive||!n)return;
  na=0;
  int top=0;
  for(int i=0;i<N;i++)top=max(top,additions[i]);
  for(int i=0;i<N;i++){
   int h=hits[i],d=additions[i];
   double q=adaptive==1?double(d+.5)/(top+1.):
    adaptive==2?double(d+1)/(h+4.):adaptive==3?1.-double(d+.5)/(top+1.):1./(1.+.06*h);
   if(r.uni()<q)active[na++]=s.p[i];
   hits[i]/=2;additions[i]/=2;
  }
 }
 void solve(State&s,double stop){
  Table*x=tables,*y=tables+1;
  Label*a=lanes[0],*b=lanes[1];
  x->clear();int init=x->get(0,true);x->head[init]=0;x->out[init]=0;
  a[0]={0,N,-1};
  U64 key0=0;int end=-1,best=0;
  double slope=.001*s.invQG,record=1.e-12,carry=0.;
  auto w=[&](int u,int v){auto g=junction[u][v];return (g&524287)*slope-(g>>19)*2.e-6;};
  for(int k=0;k<N;k++){
   if(!(k&7)&&elapsed()>=stop)break;
   int m=0;y->clear();int ref=s.p[k],prior=k?s.p[k-1]:N;
   U64 anchor=key0|(ref+1);key0^=key[ref];
   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;
   auto expand=[&](U64 tag){
    int v=int(tag&511)-1;
    if(lo[v]>k||hi[v]<k)return;
    int f=x->get(tag&mask);if(!f)return;
    U64 dest=(tag&mask)^key[v];int g=y->get(dest,true);
    double value=-1e30;int t=-1;
    for(int i=x->head[f];i>=0;i=a[i].next){
     double d=a[i].value+w(a[i].tail,v);
     if(d>value)t=i,value=d;
    }
    value-=x->out[f]*PIN[v]*INV_B;
    b[m]={value,v,y->head[g]};y->head[g]=m;y->out[g]=x->out[f]+O[v];
    choices[k][m]={(unsigned short)t,(unsigned short)v};
    if(dest==key0){
     int after=k+1<N?s.p[k+1]:N;
     double z=value-carry+w(v,after)-w(ref,after);
     if(z>record)record=z,end=k,best=m;
    }
    ++m;
   };
   expand(anchor);
   for(int q=0;q<M;q+=4)for(int j=q;j<q+4;j++){
    U64 tag=seen[k][j];if(!tag)break;
    steps++;
    if(tag!=anchor)expand(tag);
   }
   cells+=y->count;links+=m;
   swap(x,y);swap(a,b);
  }
  if(end<0)return;
  auto answer=s.p;
  for(int k=end;k>=0;k--){auto p=choices[k][best];best=p.prev;answer[k]=p.item;}
  if(validOrder(answer)&&fullCost(answer)<=B&&scoreF(answer)>s.F()+1.e-12)s.init(answer),offerBest(s);
 }
} net;
