// Erase a different subset of runs from all historical rows together. Keep
// prefix membership of the projection. Reinsert whole runs at arbitrary
// positions in a rank range. At most W ranges intersect any single rank.
struct Strands{
 static constexpr int W=6,H=289,M=1<<W,CAP=5300000;
 struct Part{
  int left,right,fst,last,lane,a,b,len,ready,due,limit;
  ll o,p; double intrinsic;
 } z[505];
 int owners[505],core[505],npart,width,rows,m;
 short regular[H][505],dep[H][505],place[505][W];
 uint8_t require[1010][505];
 int earliest[1010],live[505],expire[505],p0[505]; ll o0[505];
 uint64_t key[H];int to[H],bucket[H],list[H],next[H],table[1024],stamp[505];
 struct Ptr{int from,id;};
 struct Mark{double val;int tail,idx,next;};
 struct Row{int head[M];ll out;};
 static constexpr int L=H*M*(W+1);
 Mark data[2][L];Row pool[2][H];Ptr path[CAP];int ptr;
 ll calls=0,wins=0,generated=0,runs=0,different=0;
 int tickets=atoi(envs("TICKETS","78")),lanes=atoi(envs("LANES","3")),d=atoi(envs("CARRY","24")),maxLen=atoi(envs("RUNS","3"));
 int mode=atoi(envs("STYLE","1"));
 double start=atof(envs("FLOOR0",".28")),pick=atof(envs("PICK",".78")),slope;
 double link(int a,int b){uint32_t h=junction[a][b];return (h&524287)*slope-(h>>19)*2e-6;}
 void prepare(const State&s,RNG&rng){
  slope=s.invQG*.001;
  int l[505],r[505],size=0;
  pair<double,int>rank[505];bool lock[505]={},busy[W][505]={};
  double base=.001+38*min(.01,s.invQG);
  auto miss=[&](int i){if(!i||i==N)return 0.;
   int a=s.p[i-1],b=s.p[i];
   return (res[a]+bid[b]-link(a,b))/base;
  };
  for(int i=0;i<N;i++){
   int v=s.p[i],k=min(N,i+1+rng.range(maxLen));
   if(mode==2){
    k=i+1;while(k<min(N,i+maxLen)&&miss(k)<.08&&rng.range(5))k++;
   }
   if(mode==3){
    k=i+1;
    while(k<min(N,i+maxLen)&&net.rate[s.p[k-1]][s.p[k]]>4.75)k++;
   }
   double val=miss(i)+miss(k);
   if(mode==3)val-=.17*((i?net.rate[s.p[i-1]][v]:0)+(k==N?0:net.rate[s.p[k-1]][s.p[k]]));
   double shock=-log(-log((rng.range(65536)+.5)/65536.));
   int len=d;
   if(mode==4)len=1+rng.range(d);
   l[i]=max(0,i-len);r[i]=min(N,i+len);
   z[i].len=k-i;
   rank[size++]={-pick*val-shock,i};
  }
  sort(rank,rank+size);width=min(W,max(1,lanes));npart=0;
  int slot[505];fill_n(slot,N,-1);
  for(int t=0;t<size;t++){
   int i=rank[t].second,k=i+z[i].len;
   int no=0;for(int a=i;a<k;a++)no+=lock[a];
   if(no)continue;
   int j=0;
   for(;j<width;j++){
    int a=l[i];while(a<=r[i]&&!busy[j][a])a++;
    if(a>r[i])break;
   }
   if(j==width)continue;
   slot[i]=j;
   fill(busy[j]+l[i],busy[j]+r[i]+1,true);
   fill(lock+max(0,i-1),lock+min(N,k+1),true);
  }
  m=0;fill_n(owners,N,-1);
  for(int i=0;i<N;){
   if(slot[i]<0)core[m++]=s.p[i++];
   else{
    int k=i+z[i].len;
    Part&t=z[npart];t.lane=slot[i];t.fst=s.p[i];t.last=s.p[k-1];
    t.left=i;t.right=k;t.len=k-i;t.ready=0;t.due=N;t.intrinsic=0.;t.p=t.o=0;
    for(int b=i;b<k;b++){
     int u=s.p[b];owners[u]=npart;
     t.ready=max(t.ready,lo[u]-(b-i));t.due=min(t.due,hi[u]-(b-i));
     if(b!=i)t.intrinsic+=link(s.p[b-1],u);
     t.intrinsic-=t.o*PIN[u]*INV_B;t.o+=O[u];t.p+=PIN[u];
    }
    t.a=max(0,m-(i-l[i]));t.b=m+r[i]-i;
    t.limit=m;++npart;i=k;
   }
  }
  runs+=npart;
  int prev[W];fill_n(prev,width,-1);
  for(int i=0;i<npart;i++){
   Part&t=z[i];t.b=min(m,t.b);int&j=prev[t.lane];
   if(j>=0&&t.a<=z[j].b){
    z[j].b=min(z[j].b,(z[j].limit+t.limit-1)/2);t.a=max(t.a,z[j].b+1);
   }
   j=i;assert(t.a<=t.limit&&t.limit<=t.b);
  }
  fill_n(live,m+1,0);fill_n(expire,m+1,0);fill_n(p0,m+2,0);fill_n(o0,m+2,0);
  for(int i=0;i<npart;i++){
   Part&t=z[i];
   for(int u=t.a;u<=t.b;u++){place[u][t.lane]=i;live[u]|=1<<t.lane;}
   expire[t.b]|=1<<t.lane;p0[t.b+1]+=t.len;o0[t.b+1]+=t.o;
  }
  for(int i=1;i<=m;i++){p0[i]+=p0[i-1];o0[i]+=o0[i-1];}
  fill_n(earliest,N+npart,0);
  for(int f=0;f<N+npart;f++)fill_n(require[f],m+1,0);
  for(int v=0;v<N;v++)for(int u:pred[v])if(owners[u]>=0&&owners[u]!=owners[v]){
   Part&t=z[owners[u]];int f=owners[v]>=0?N+owners[v]:v;
   earliest[f]=max(earliest[f],t.a);
   for(int k=t.a;k<=t.b;k++)require[f][k]|=1<<t.lane;
  }
  rows=min({H,net.n+1,max(1,tickets)});
  for(int h=0;h<rows;h++){
   int use=h?min(net.n-1,int(net.n*(start+(1.-start)*(h-1+rng.uni())/max(1,rows-1)))):0;
   int count=0,pos[505];
   for(int i=0;i<N;i++){
    int v=h?net.p[use][i]:s.p[i];
    if(owners[v]<0)pos[v]=count,regular[h][count++]=v;
   }
   for(int i=0;i<npart;i++){
    int last=0;
    for(int j=z[i].left;j<z[i].right;j++)for(int u:pred[s.p[j]])if(owners[u]<0)last=max(last,pos[u]+1);
    dep[h][i]=last;
   }
   assert(count==m);
  }
 }
 void scan(State&s,RNG&rng,double stop){
  ++calls;prepare(s,rng);
  Row*a=pool[0],*b=pool[1];Mark*p=data[0],*q=data[1];
  int states=1,K=1<<width;
  fill_n(bucket,rows,0);fill_n(key,rows,0);fill_n(stamp,N,-1);
  int cnt=1;ptr=0;a[0].out=0;
  fill_n(a[0].head,K,-1);a[0].head[0]=0;p[0]={0,N,-1,-1};
  int chosen=-1;double best=-1e30;
  for(int k=0;k<=m;k++){
   if(k%8==0&&elapsed()>stop)return;
   fill_n(table,1024,-1);fill_n(list,states,-1);
   int avail=live[k],due=expire[k],count=0,nn=0;
   for(int h=0;h<rows;h++){
    int g=bucket[h];next[h]=list[g];list[g]=h;
    if(k==m)continue;
    int x=regular[h][k];uint64_t sig=key[h]^=net.key[x];
    int i=(sig*0xbf58476d1ce4e5b9ULL)>>54;
    while(table[i]>=0&&key[table[i]]!=sig)i=(i+1)&1023;
    if(table[i]<0){
     table[i]=h;to[h]=count;
     b[count].out=a[g].out+O[x];fill_n(b[count].head,K,-1);++count;
    }else to[h]=to[table[i]];
   }
   int masks[M],nmask=0,shift[M];ll charge[M];
   shift[0]=k+p0[k];charge[0]=o0[k];
   for(int left=0;;left=(left-avail)&avail){
    masks[nmask++]=left;
    if(left){
     int j=__builtin_ctz((unsigned)left),rest=left&(left-1);Part&t=z[place[k][j]];
     shift[left]=shift[rest]+t.len;charge[left]=charge[rest]+t.o;
    }
    if(left==avail)break;
   }
   for(int g=0;g<states;g++){
    int items[H],nj=0;
    if(k<m)for(int h=list[g];h>=0;h=next[h]){
     int x=regular[h][k];if(stamp[x]==g+k*H)continue;
     stamp[x]=g+k*H;items[nj++]=h;
    }
    for(int w=0;w<nmask;w++){
     int mask=masks[w],at=shift[mask],head=a[g].head[mask];if(head<0)continue;
     ll out=a[g].out+charge[mask];
     for(int bits=avail^mask;bits;bits&=bits-1){
      int j=__builtin_ctz((unsigned)bits),id=place[k][j],x=id+N;
      Part&t=z[id];
      if(t.ready>at||t.due<at||earliest[x]>k||(require[x][k]&~mask)||dep[list[g]][id]>k)continue;
      double val=-1e30;int arg=-1;
      for(int h=head;h>=0;h=p[h].next){
       double f=p[h].val+link(p[h].tail,t.fst);if(f>val)val=f,arg=p[h].idx;
      }
      if(ptr==CAP||cnt>=L)return;
      int&dest=a[g].head[mask|(1<<j)];path[ptr]={arg,x};
      p[cnt]={val+t.intrinsic-out*t.p*INV_B,t.last,ptr++,dest};dest=cnt++;
     }
     if(due&~mask)continue;
     if(k==m){
      for(int h=head;h>=0;h=p[h].next)if(p[h].val>best)chosen=p[h].idx,best=p[h].val;
      continue;
     }
     for(int i=0;i<nj;i++){
      int h=items[i],x=regular[h][k];
      if(lo[x]>at||hi[x]<at||earliest[x]>k||(require[x][k]&~mask))continue;
      int arg=-1;double val=-1e30;
      for(int e=head;e>=0;e=p[e].next){
       double f=p[e].val+link(p[e].tail,x);
       if(f>val)val=f,arg=p[e].idx;
      }
      if(ptr==CAP||nn>=L)return;
      int&dest=b[to[h]].head[mask^due];path[ptr]={arg,x};
      q[nn]={val-out*PIN[x]*INV_B,x,ptr++,dest};dest=nn++;
     }
    }
   }
   swap(a,b);swap(p,q);states=count;cnt=nn;
   copy_n(to,rows,bucket);
  }
  generated+=ptr;
  vector<int>ans(N);int position=N;
  assert(chosen>=0);
  for(int h=chosen;h>=0;h=path[h].from){
   int x=path[h].id;
   if(x<N)ans[--position]=x;
   else for(int i=z[x-N].right;i>z[x-N].left;i--)ans[--position]=s.p[i-1];
  }
  assert(!position&&validOrder(ans));
  double verify=0.;ll out=0;
  for(int k=0;k<N;k++){int x=ans[k];if(k)verify+=link(ans[k-1],x);
   verify-=out*PIN[x]*INV_B;out+=O[x];}
  assert(abs(best-verify)<1e-8);
  if(ans!=s.p)different++;
  if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s),wins++;
 }
 void apply(State&s,RNG&rng,double stop){while(elapsed()<stop)scan(s,rng,stop);}
};
