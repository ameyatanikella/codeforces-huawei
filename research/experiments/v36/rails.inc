 static constexpr int F=11,A=1<<F;
 int nf=atoi(envs("FREE","7")),how=atoi(envs("PICK","1"));
 double extra=atof(envs("EXTRA",".53")),charge=atof(envs("CHARGE",".29")),jitter=atof(envs("NOISY",".36")),center=atof(envs("CENTER","1.08"));
 double score[A][F+1];unsigned char from[M][A][F+1];
 int dur[A],due[A];ll sum[A];
 int fix[M],idx[M],fo[M],fm[M],cnt[M],cards[M];
 int drop(const State&s,RNG&rng,int m){
  int n=min(nf,m-1),mid=rng.range(m);
  double tau=jitter*(.5+rng.uni()),price=INV_B/unit,z[M];
  for(int i=0;i<m;i++){
   auto&x=job[i];
   int h=i?i-1:m;
   double a=0,b=0;
   if(i+1<m)a=memory0.strength(x.last,job[i+1].from);
   if(i)b=memory0.strength(job[h].last,x.from);
   double d=0;
   if(how&1){
    d=-extra*(a+b)-charge*(x.len-1);
    if(how&2)d+=.42*value[h][i+1];
   }
   if(how&4){
    double best=-100;
    for(int j=0;j<=m;j++)if(j!=i&&j!=i+1){
     int start=pi[j]-(j>i?x.len:0);
     if(start<x.early||start>x.late)continue;
     ll dc=(po[j]-po[i])*x.p-(pp[j]-pp[i])*x.o;
     double e=value[j?j-1:m][i],f=value[i][j];
     best=max(best,e+f+value[h][i+1]-dc*price);
    }
    d+=.73*max(-2.,best);
   }
   z[i]=d-center*abs(i-mid)/(n+0.)+tau*shock[rng.next()&65535];
   cards[i]=i;idx[i]=-1;
  }
  nth_element(cards,cards+n,cards+m,[&](int a,int b){return z[a]>z[b];});
  for(int k=1;k<=n;k++)fo[k]=cards[k-1],idx[fo[k]]=k;
  int g=0;
  for(int i=0;i<m;i++)if(idx[i]<0)fix[g++]=i,idx[i]=-g;
  fix[g]=m;
  for(int i=0;i<m;i++){
   auto a=job[i].pred;cnt[i]=fm[i]=0;
   while(a){int h=idx[a.pop()];if(h>0)fm[i]|=1<<(h-1);else cnt[i]=max(cnt[i],-h);}
  }
  return n;
 }
 void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){
  prepare(s,rng,l,r,rev);int m=units;
  if(m<2)return;
  int f=drop(s,rng,m),all=(1<<f)-1,b=m-f;
  calls++;
  for(int a=0;a<=all;a++){
   if(a){
    int e=a&(a-1);auto&z=job[fo[__builtin_ctz(a)+1]];
    sum[a]=sum[e]+z.o;dur[a]=dur[e]+z.len;
   }
   fill_n(score[a],f+1,-1.e18);
  }
  due[all]=N+1;
  for(int a=all-1;a>=0;a--){
   int t=__builtin_ctz(all^a);due[a]=min(due[a|(1<<t)],job[fo[t+1]].late);
  }
  int dd[M];dd[b]=N+1;for(int i=b-1;i>=0;i--)dd[i]=min(dd[i+1],job[fix[i]].late);
  int ta=0;ll op=0;
  double price=INV_B/unit,old=0;
  for(int i=0;i<m;i++)old+=po[i]*job[i].p*price;
  score[0][0]=0;double best=1.e-9;int arg=-1;
  for(int i=0;i<=b;i++){
   if((i&3)==3&&elapsed()>=stop)return;
   fo[0]=i?fix[i-1]:m;
   for(int a=0;a<=all;a++){
    double *w=score[a];
    int start=ta+dur[a],options=all^a;
    int possible=(a<<1)+1;
    int head[F+1],z=0;
    if(start<=dd[i]&&start<=due[a]){
     for(int mask=possible;mask;mask&=mask-1){
      int j=__builtin_ctz(mask);
      if(w[j]>-1.e15)head[z++]=j;
     }
    }
    double fixed=-1.e18;
    if(z){
     visits++;
     if(a==all&&i==b){
      for(int c=0;c<z;c++){
       int j=head[c];double q=old+w[j]+value[fo[j]][m];
       if(q>best)best=q,arg=j;
      }
     }
     int move=(options<<1)+(i<b);
     while(move){
      int h=__builtin_ctz(move);move&=move-1;
      int k=h?fo[h]:fix[i];auto&x=job[k];
      if(x.early>start||cnt[k]>i||(fm[k]&options))continue;
      int next=h?a|(1<<(h-1)):a,j=i+!h;
      if(start+x.len>min(dd[j],due[next]))continue;
      checked++;double high=-1.e20;int q=-1;
      for(int c=0;c<z;c++){
       int p=head[c];double cost=w[p]+value[fo[p]][k];
       if(cost>high)high=cost,q=p;
      }
      high-=(op+sum[a])*x.p*price;
      from[j][next][h]=q;
      if(h)score[next][h]=high;
      else fixed=high;
     }
    }
    w[0]=fixed;
    for(int mask=a;mask;mask&=mask-1)w[__builtin_ctz(mask)+1]=-1.e18;
   }
   if(i!=b)ta+=job[fix[i]].len,op+=job[fix[i]].o;
  }
  if(arg<0)return;
  joined++;
  auto p=s.p;int npos=rev?l:r;
  int a=all;
  for(int left=m;left;left--){
   int q=from[b][a][arg];
   int h=arg?fo[arg]:fix[--b];
   if(arg)a^=1<<(arg-1);
   arg=q;
   auto&z=job[h];
   if(rev)for(int i=z.at;i<z.to;i++)p[npos++]=s.p[i];
   else for(int i=z.to-1;i>=z.at;i--)p[--npos]=s.p[i];
  }
  if(a||b||arg||!validOrder(p))abort();
  State tmp;tmp.init(p);
  double expected=((tmp.Gi-s.Gi)*.001*s.invQG-(tmp.Ei-s.Ei)*.000002-(tmp.cost-s.cost)*INV_B)/unit;
  if(abs(expected-best)>1.e-7)abort();
  if(tmp.cost<=B&&tmp.F()>s.F()+1e-12)s=tmp,offerBest(s),won++;
 }
 void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   auto [l,r]=select(s,rng);scan(s,rng,l,r,rng.range(2),stop);
  }
 }
