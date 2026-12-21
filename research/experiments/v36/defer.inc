// The prefix set is read from history. Its emitted order can lag by a
// job. A label records the one member still on hold and the emitted tail.
static constexpr int Max=64000;
struct Pair{unsigned short last,hold;float rank;double val;};
struct Back{unsigned short prev,job;};
Pair lines[2][Max];
int width=atoi(envs("KW","10")),dir=atoi(envs("DIR","2"));
double bonus=atof(envs("BID",".84")),fatigue=atof(envs("PEN",".075")),bridge=atof(envs("EXT",".2"));
int tag[65536]={},id[65536],serial=0;
int count[2][M+1],prev[M],worst[2][M+1];
void sweep(State&s,bool rev,double stop){
 int r=n+1;
 int W=min(width,Max/r);
 int L=W*r;
 vector<Back> path((size_t)N*L);
 fill_n(bits,r,0);fill_n(prev,r,1);
 Map*x=tables,*y=tables+1;x->init();x->add(0);
 Pair*a=lines[0],*b=lines[1];
 int *cnt=count[0],*number=count[1],*bad=worst[0],*low=worst[1];
 cnt[1]=1;a[0]={uint16_t(N),uint16_t(N),0.,0.};
 int lo0[505],hi0[505],at[505];
 ll O0[505],P0[505];
 double in[505],out[505];in[N]=out[N]=0;
 for(int j=0;j<N;j++){
  lo0[j]=rev?N-1-hi[j]:lo[j];
  hi0[j]=rev?N-1-lo[j]:hi[j];
  O0[j]=rev?PIN[j]:O[j];
  P0[j]=rev?O[j]:PIN[j];
  in[j]=(rev?res[j]:bid[j])*bonus;
  out[j]=(rev?bid[j]:res[j])*bonus;
  at[j]=rev?N-1-s.pos[j]:s.pos[j];
 }
 double unit=.001+38*min(.01,s.invQG),slope=.001*s.invQG;
 auto link=[&](int x,int y){
  uint32_t a=rev?junction[y][x]:junction[x][y];
  return (a&524287)*slope-(a>>19)*2e-6;
 };
 for(int k=0;k<N;k++){
  if(!(k&3)&&elapsed()>stop)return;
  y->init();++serial;fill_n(number+1,r,0);
  int j=rev?N-1-k:k;
  for(int l=n;l>=0;l--){
   int z=l<n?p[l][j]:s.p[j],h=prev[l];
   bits[l]^=key[z];
   int t=prev[l]=y->add(bits[l]);
   if(!cnt[h])continue;
   unsigned key=(h<<10)+z;
   int slot=(key*2654435769u)>>16;
   if(tag[slot]==serial&&id[slot]==int(key))continue;
   tag[slot]=serial;id[slot]=key;
   ll tokens=x->cells[h].tokens;
   y->cells[t].tokens=tokens+O0[z];
   int base=(t-1)*W,off=(h-1)*W;
   int&sz=number[t],&tail=low[t];
   double cost=double(tokens*P0[z])*INV_B;
   auto offer=[&](int u,int v,double value,int src){
    links++;
    double f=value+in[v]+out[u]+out[v];
    if(u<N&&bridge)f+=bridge*(link(u,v)-in[v]-out[u]);
    f-=fatigue*unit*min(6.,max(0.,double(k-at[v])/8.));
    Pair*line=b+base;
    if(sz==W&&f<=line[tail].rank)return;
    int m=0;
    for(;m<sz;++m)if(line[m].hold==v&&line[m].last==u)break;
    if(m<sz&&line[m].val>=value)return;
    if(m==sz){
     if(sz<W)sz++;else m=tail,miss++;
    }
    line[m]={uint16_t(u),uint16_t(v),float(f),value};
    path[k*L+base+m]={uint16_t(src),uint16_t(u)};
    if(sz==1)tail=0;
    else if(m==tail){
     tail=0;for(int i=1;i<sz;i++)if(line[i].rank<line[tail].rank)tail=i;
    }else if(line[m].rank<line[tail].rank)tail=m;
   };
   cells++;
   if(!k){offer(N,z,0,0);continue;}
   for(int f=off;f<off+cnt[h];f++){
    int hold=a[f].hold,last=a[f].last;
    double val=a[f].val-cost;
    ++steps;
    if(hi0[z]>=k&&lo0[hold]<k)offer(hold,z,val+link(last,hold),f);
    if(hi0[hold]<k||lo0[z]>=k||hi0[z]<k-1||(rev?isAnc(hold,z):isAnc(z,hold)))continue;
    double C=double(O0[z]*P0[hold]-O0[hold]*P0[z])*INV_B;
    offer(z,hold,val+link(last,z)-C,f);
   }
  }
  swap(x,y);swap(a,b);swap(cnt,number);swap(bad,low);
 }
 int end=-1;double largest=-1e60;
 for(int j=0;j<cnt[1];j++){
  Pair&p=a[j];
  if(hi0[p.hold]<N-1)continue;
  double f=p.val+link(p.last,p.hold);
  if(f>largest)largest=f,end=j;
 }
 if(end<0)return;
 vector<int>q(N);q[N-1]=a[end].hold;
 for(int k=N-1;k>0;k--){
  auto c=path[k*L+end];end=c.prev;q[k-1]=c.job;
 }
 if(rev)reverse(q.begin(),q.end());
 if(!validOrder(q))abort();
 if(fullCost(q)<=B&&scoreF(q)>s.F()+1e-12)s.init(q),offerBest(s);
}
void solve(State&s,double stop){
 if(dir!=1)sweep(s,false,stop);
 if(dir&&elapsed()<stop)sweep(s,true,stop);
}
