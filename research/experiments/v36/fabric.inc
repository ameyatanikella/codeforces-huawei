// Sequence graph with witnessed transitions and a source-indexed last edge.
struct Trellis{
 using U64=uint64_t;
 static constexpr int M=28800,H=65536,K=M;
 struct Arc{short v,prev;};
 struct Front{int tail,next;double score;};
 struct Set{U64 key;ll tokens;int head,tag,to;};
 struct Map{
  Set cells[M+1];int count=0;
  unsigned row[H]={};
  void init(){count=0;memset(row,0,4*H);}
  int add(U64 x){
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>48;
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   if(!row[g]){row[g]=++count;cells[count]={x,0,-1,-1,0};}
   return row[g];
  }
 } tables[2];
 Front line[2][K];
 Arc choice[505][K];
 int16_t p[M][505],tile[16][M];
 U64 key[505];
 int n=0,miss=0;
 int size=atoi(envs("ROWS","6250"));
 double start=atof(envs("BEG",".236")),next=start;
 ll cells=0,links=0,steps=0;
 Trellis(){RNG r(93979);for(U64&x:key)x=r.next();}
 void save(const State&s,double frac){
  if(frac<next||n>=size||n>=M-1)return;
  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;
 }
 void solve(State&s,double stop){
  copy_n(s.p.data(),N,p[n]);
  Map*x=tables,*y=tables+1;
  Front*u=line[0],*v=line[1];x->init();
  x->cells[x->add(0)].head=0;u[0]={N,-1,0};
  double slope=s.invQG*.001;
  double best=1e-12;int end=-1,idx=-1;
  double carry=0;
  auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002;};
  int id[M];fill_n(id,n+1,1);
  for(int k=0;k<N;k++){
   if(!(k&3)&&elapsed()>stop)break;
   y->init();
   if(!(k&15)){
    int len=min(16,N-k);
    for(int j=0;j<=n;j++)for(int d=0;d<len;d++)tile[d][j]=p[j][k+d];
   }
   int ref=s.p[k],prior=k?s.p[k-1]:N;
   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;
   int q=0;
   for(int j=n;j>=0;j--){
    int z=tile[k&15][j];
    Set&from=x->cells[id[j]];
    if(from.tag==z){id[j]=from.to;continue;}
    from.tag=z;int t=id[j]=from.to=y->add(from.key^key[z]);
    steps++;
    if(from.head<0||lo[z]>k||hi[z]<k)continue;
    Set&to=y->cells[t];
    double val=-1e30;int arg=0;
    for(int i=from.head;i>=0;i=u[i].next){
     double f=u[i].score+w(u[i].tail,z);if(f>val)val=f,arg=i;
    }
    val-=from.tokens*PIN[z]*INV_B;to.tokens=from.tokens+O[z];
    choice[k][q]={(short)z,(short)arg};v[q]={z,to.head,val};to.head=q;
    if(t==1){
     int last=k+1<N?s.p[k+1]:N;
     double f=val-carry+w(z,last)-w(ref,last);
     if(f>best)best=f,end=k,idx=q;
    }
    ++q;
   }
   links+=q;cells+=x->count;
   if(!q)break;
   swap(u,v);swap(x,y);
  }
  if(end<0)return;
  auto ans=s.p;
  for(int k=end;k>=0;k--){auto a=choice[k][idx];idx=a.prev;ans[k]=a.v;}
  if(!validOrder(ans))abort();
  if(fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);
 }
};
