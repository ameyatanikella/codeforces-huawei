// A trellis of order ideals seen at different times along one trajectory.
// Store only candidate prefix membership at each cardinality. A new arc
// is admitted if it grows one such ideal into another by exactly one job.
struct Trellis{
 using U64=uint64_t;
 static constexpr int M=2048,H=8192,K=6400;
 struct Arc{short v,prev;};
 struct Front{int tail,next;double score;};
 struct Set{U64 key;int head;ll tokens;};
 struct Map{
  Set cells[M+1];int count=0;
  int row[H]={};
  void init(){count=0;memset(row,0,sizeof(row));}
  int slot(U64 x){
   unsigned g=(x*0x9e3779b97f4a7c15ull)>>(64-13);
   while(row[g]&&cells[row[g]].key!=x)g=(g+1)&(H-1);
   return g;
  }
  int add(U64 x){
   int&i=row[slot(x)];
   if(!i){i=++count;cells[i]={x,-1,0};}
   return i;
  }
 } tables[2];
 Front line[2][K];
 Arc choice[505][K];
 int16_t p[M][505];
 U64 key[505],bits[M];
 int a[505],b[505],n=0,miss=0;
 int size=atoi(envs("ROWS","880")),follow=atoi(envs("REACH","0"));
 double start=atof(envs("BEG",".46")),next=start;
 ll cells=0,links=0,steps=0;
 Trellis(){RNG r(93979);for(U64&x:key)x=r.next();}
 void save(const State&s,double frac){
  if(frac<next||n>=size||n>=M-1)return;
  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;
 }
 void solve(State&s,double stop){
  copy_n(s.p.data(),N,p[n]);int r=n+1;
  fill_n(a,N,N);fill_n(b,N,0);fill_n(bits,r,0);
  for(int j=0;j<r;j++)for(int k=0;k<N;k++){
   int v=p[j][k];a[v]=min(a[v],k);b[v]=max(b[v],k);
  }
  Map*x=tables,*y=tables+1;
  Front*u=line[0],*v=line[1];x->init();
  x->cells[x->add(0)].head=0;u[0]={N,-1,0};
  double slope=s.invQG*.001;
  double best=1e-12;int end=-1,idx=-1;
  double carry=0;
  auto w=[&](int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*.000002;};
  int eligible[505];int by[M];
  for(int k=0;k<N;k++){
   if(!(k&3)&&elapsed()>stop)break;
   y->init();
   int m=0;
   for(int j=0;j<r;j++){
    int v=p[j][k];bits[j]^=key[v];
    by[j]=y->add(bits[j]);
   }
   for(int j=0;j<N;j++)if(lo[j]<=k&&k<=hi[j]&&a[j]<=k&&k<=b[j])eligible[m++]=j;
   int q=0;
   int ref=s.p[k],prior=k?s.p[k-1]:N;
   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;
   for(int h=1;h<=x->count;h++){
    Set&from=x->cells[h];if(from.head<0)continue;
    cells++;
    for(int j=0;j<m;j++){
     ++steps;
     int z=eligible[j];
     U64 tag=from.key^key[z];
     int t=y->row[y->slot(tag)];
     if(!t)continue;
     // XOR can remove z. The other set is a layer larger, so this
     // cannot be a removal if its membership signature is unambiguous.
     double val=-1e30;int arg=0;
     for(int i=from.head;i>=0;i=u[i].next){
      double f=u[i].score+w(u[i].tail,z);
      if(f>val)val=f,arg=i;
     }
     val-=from.tokens*PIN[z]*INV_B;
     Set&to=y->cells[t];to.tokens=from.tokens+O[z];
     if(q>=K){++miss;continue;}
     choice[k][q]={(short)z,(short)arg};v[q]={z,to.head,val};to.head=q;
     if(t==by[n]){
      int last=k+1<N?s.p[k+1]:N;
      double f=val-carry+w(z,last)-w(ref,last);
      if(f>best)best=f,end=k,idx=q;
     }
     ++q;links++;
    }
   }
   if(!q)break;
   swap(u,v);swap(x,y);
  }
  if(end<0)return;
  auto ans=s.p;
  for(int k=end;k>=0;k--){auto a=choice[k][idx];idx=a.prev;ans[k]=a.v;}
  if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);
 }
};
