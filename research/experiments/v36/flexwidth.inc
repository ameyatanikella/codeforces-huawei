 static constexpr int Q=4096,A=30000;
 struct Option{int v,z;double value;};
 struct Rem{Mask rem;int code,tm,head;ll sum;};
 struct Tail{double score;int prev,who;};
 struct Take{short who,parent;};
 Rem set0[Q],set1[Q];Tail prev0[A],prev1[A];Take back[M][A];
 unsigned L[M],R[M],live[M],add[M],mark[M];int idx[Q];
 Mask released[M],expires[M];
 int w0=atoi(envs("BAND","9")),fixed=atoi(envs("SLIDE","1")),focus=atoi(envs("FOCUS","0"));
 double dev=atof(envs("FUZZY",".26")),far=atof(envs("FAR",".034")),bill=atof(envs("BILL",".72"));
 Option candidates[2*M*K];
 void drift(RNG&rng,int m){
  int c[M]={};
  for(int i=0;i<m;i++){
   L[i]=max(0,i-fixed);R[i]=min(m-1,i+fixed);
   for(unsigned x=L[i];x<R[i];x++)c[x]++;
  }
  double eta=dev*(.2+1.6*rng.uni());
  double scale=bill*INV_B/unit;
  int n=0;
  for(int i=0;i<m;i++){
   Mask a=job[i].pref;
   while(a){
    int j=a.pop();
    for(int side=0;side<2;side++){
     int v=side?i:j,t=side?j-int(i<j):i+int(i<j);
     if(t>=int(L[v])&&t<=int(R[v]))continue;
     auto&z=job[v];int p=t<v?t:t+1;
     int tm=pi[p]-(t>v?z.len:0);
     int d=max({0,z.early-tm,tm-z.late});
     ll dc=(po[p]-po[v])*z.p-(pp[p]-pp[v])*z.o;
     double q=value[i][j]-scale*dc-far*abs(v-t)-.24*min(12,d);
     if(focus==1)q=0;
     if(focus==2)q=-far*abs(v-t);
     if(focus==3)q=value[i][j]-.21*min(12,d);
     candidates[n++]={v,t,q+eta*shock[rng.next()&65535]};
    }
   }
  }
  if(focus==4){
   n=0;for(int i=0;i<m;i++)candidates[n++]={i,rng.range(2)?0:m-1,shock[rng.next()&65535]};
  }
  sort(candidates,candidates+n,[](auto&x,auto&y){return x.value>y.value;});
  for(int i=0;i<n;i++){
   int j=candidates[i].v;unsigned x=candidates[i].z;
   while(L[j]>x&&c[L[j]-1]<w0)++c[--L[j]];
   while(R[j]<x&&c[R[j]]<w0)++c[R[j]++];
  }
  unsigned seen=0;
  for(unsigned k=0;k<(unsigned)m;k++){
   expires[k]={};if(k)released[k]=released[k-1];else released[k]={};
   for(int i=0;i<m;i++)if(R[i]==k){
    expires[k].mark(i);
    if(L[i]<k)seen&=~mark[i];
   }
   live[k]=seen;add[k]=0;
   for(int i=0;i<m;i++)if(L[i]==k){
    released[k].mark(i);mark[i]=0;
    if(k<R[i]){
     mark[i]=1u<<__builtin_ctz(~seen);seen|=mark[i];add[k]|=mark[i];
     if(seen>=Q)abort();
    }
   }
  }
 }
 void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){
  prepare(s,rng,l,r,rev);
  int m=units;drift(rng,m);calls++;
  auto*x=set0,*y=set1;auto*u=prev0,*v=prev1;
  x[0]={prefix(m),0,0,0,0};u[0]={0,-1,m};int n=1;
  double rate=INV_B/unit,old=0;
  for(int k=0;k<m;k++){
   old+=po[k]*job[k].p*rate;
   if(!(k&3)&&elapsed()>stop)return;
   int count=0,next=0;visits+=n;fill_n(idx,1<<w0,-1);
   for(int j=0;j<n;j++){
    auto&t=x[j];Mask due=t.rem&expires[k];
    if(due.count()>1)continue;
    Mask a=due?due:t.rem&released[k];
    unsigned bits=(t.code&live[k])|add[k];
    while(a){
     int i=a.pop();auto&z=job[i];
     if(z.early>t.tm||z.late<t.tm||(t.rem&z.pred))continue;
     checked++;double high=-1e22;int id=-1;
     for(int p=t.head;p>=0;p=u[p].prev){
      auto&h=u[p];double q=h.score+value[h.who][i];if(q>high)high=q,id=p;
     }
     int code=R[i]>unsigned(k)?bits&~mark[i]:bits;
     int &h=idx[code];Mask rem=t.rem;rem.del(i);
     if(h<0){
      h=next++;y[h]={rem,code,t.tm+z.len,-1,t.sum+z.o};
     }else if(y[h].rem.a!=rem.a||y[h].rem.b!=rem.b||y[h].tm!=t.tm+z.len||y[h].sum!=t.sum+z.o)abort();
     if(count>=A||id<0)abort();
     v[count]={high-t.sum*z.p*rate,y[h].head,i};y[h].head=count;
     back[k][count]={(short)i,(short)id};count++;
    }
   }
   if(!next)abort();
   swap(x,y);swap(u,v);n=next;
  }
  if(n!=1||x[0].rem)abort();
  int idx0=-1;double high=1.e-10;
  for(int p=x[0].head;p>=0;p=u[p].prev){
   double q=old+u[p].score+value[u[p].who][m];if(q>high)high=q,idx0=p;
  }
  if(idx0<0)return;
  joined++;
  auto p=s.p;int npos=rev?l:r;
  for(int k=m-1;k>=0;k--){
   auto c=back[k][idx0];idx0=c.parent;
   auto&z=job[c.who];
   if(rev)for(int i=z.at;i<z.to;i++)p[npos++]=s.p[i];
   else for(int i=z.to-1;i>=z.at;i--)p[--npos]=s.p[i];
  }
  if(!validOrder(p))abort();
  State tmp;tmp.init(p);
  double expected=((tmp.Gi-s.Gi)*.001*s.invQG-(tmp.Ei-s.Ei)*.000002-(tmp.cost-s.cost)*INV_B)/unit;
  if(abs(expected-high)>1.e-7)abort();
  if(tmp.cost<=B&&tmp.F()>s.F()+1e-12)s=tmp,offerBest(s),won++;
 }
 void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   auto [l,r]=select(s,rng);scan(s,rng,l,r,rng.range(2),stop);
  }
 }
