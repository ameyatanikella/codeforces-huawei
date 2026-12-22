// The two beams keep exact bills for their own blocks. A cut can lie
// between jobs at different times in the two beams. Once the selected
// sets are disjoint, all remaining work is a small middle permutation.
struct Pairing {
 struct Trace{
  Mask used;
  ll qty,paid;
  int gain,risk,end,time;
  short id,back;
  double rank;
 };
 struct Layer{Trace mark[W];int n;int ord[W];};
 Layer front[2][M];
 int gap=3,step=7,keep=160,mode=1;
 long long valid=0,paired=0,compares=0;
 int wins=0,both=0,runs=0,m=0,lg=0,le=0;
 int left=0,right=0,ids[12];
 ll bill=0;
 Job node[M];
 vector<int> champion;
 double high=0;
 void reset(){
  for(int k=0;k<2;k++)for(int i=0;i<M;i++)front[k][i].n=0;
  champion.clear();high=0;runs++;
 }
 void init(const State&s,int n,int l,int r,Job *jobs,bool rev){
  m=n;
  left=l?s.p[l-1]:N;right=r<N?s.p[r]:N;
  Layer&q=front[rev][0];q.n=1;q.ord[0]=0;
  q.mark[0]={{},0,0,0,0,rev?right:left,0,0,0,0};
  if(rev)return;
  ll qty=0;bill=0;lg=le=0;
  int k=left;
  for(int i=0;i<n;i++){
   auto&z=node[i]=jobs[i];
   bill+=qty*z.p;qty+=z.o;
   uint32_t e=junction[k][z.from];lg+=e&524287;le+=e>>19;k=z.last;
  }
  lg+=junction[k][right]&524287;le+=junction[k][right]>>19;
 }
 void layer(bool rev,int d,int n,const Line *x,const Back*p){
  auto &b=front[rev][d];b.n=n;
  auto &a=front[rev][d-1];
  for(int j=0;j<n;j++){
   int i=rev?m-1-p[j].job:p[j].job;
   auto &z=node[i];auto &p0=a.mark[p[j].father];auto &t=b.mark[j];
   uint32_t e=rev?junction[z.last][p0.end]:junction[p0.end][z.from];
   t.used=p0.used;t.used.mark(i);
   t.gain=p0.gain+(e&524287);t.risk=p0.risk+(e>>19);
   t.qty=p0.qty+(rev?z.p:z.o);t.paid=p0.paid+p0.qty*(rev?z.o:z.p);
   t.end=rev?z.from:z.last;t.time=p0.time+z.len;
   t.id=i;t.back=p[j].father;t.rank=x[j].value;
   b.ord[j]=j;
  }
  if(n>keep)nth_element(b.ord,b.ord+keep,b.ord+n,[&](int l,int r){return b.mark[l].rank>b.mark[r].rank;});
 }
 void save(const State&s,const vector<int>&p){
  if(fullCost(p)>B)return;
  double d=scoreF(p)-s.F();
  if(d>high)high=d,champion=p;
 }
 const Trace *last=nullptr;
 int f,g,ai,bi;
 void close(const State&s,int step0,Mask rem,int ot,int a,ll qty,ll paid,int gain,int risk){
  if(rem){
   Mask x=rem;
   while(x){
    int i=x.pop();auto &z=node[i];
    if(ot<z.early||ot>z.late||(z.pred&rem))continue;
    ids[step0]=i;
    Mask y=rem;y.del(i);
    uint32_t e=junction[a][z.from];
    close(s,step0+1,y,ot+z.len,z.last,qty+z.o,paid+qty*z.p,gain+(e&524287),risk+(e>>19));
   }
   return;
  }
  valid++;
  const Trace&v=*last;
  ll dc=paid+qty*v.qty+v.paid-bill;
  if(s.cost+dc>B)return;
  uint32_t e=junction[a][v.end];
  int dg=gain+v.gain-lg+int(e&524287),de=risk+v.risk-le+int(e>>19);
  double t=dg*.001*s.invQG-.000002*de-dc*INV_B;
  if(t<=high+1.e-13)return;
  double real=logq(s.G+.001*dg)-logq(s.G)-.000002*de-dc*INV_B;
  if(real<=high+1.e-13)return;
  int q[M],k=ai;
  for(int i=f;i;i--){auto &v=front[0][i].mark[k];q[i-1]=v.id;k=v.back;}
  for(int i=0;i<step0;i++)q[f+i]=ids[i];
  k=bi;
  for(int i=g;i;i--){auto &v=front[1][i].mark[k];q[m-i]=v.id;k=v.back;}
  vector<int> p=s.p;
  int at=node[0].at;
  for(int i=0;i<m;i++){
   auto &z=node[q[i]];copy_n(s.p.begin()+z.at,z.len,p.begin()+at);at+=z.len;
  }
  if(!validOrder(p)||s.cost+dc!=fullCost(p)||fabs(scoreF(p)-s.F()-real)>1.e-9)abort();
  high=real;champion=move(p);
 }
 void join(const State&s,RNG&rng,double stop){
  int n=m-gap;
  if(n<2)return;
  Mask all=prefix(m);
  double before=high;
  int use[M],q=0;
  for(int i=1+rng.range(step);i<n;i+=step)use[q++]=i;
  for(int i=q;i>1;i--)swap(use[i-1],use[rng.range(i)]);
  for(int i=0;i<q;i++){
   f=use[i];g=n-f;
   auto &a=front[0][f];auto&b=front[1][g];
   if(!a.n||!b.n)continue;
   int na=min(a.n,keep),nb=min(b.n,keep);compares+=na*nb;
   for(int j=0;j<na;j++){
    if((j&15)==0&&elapsed()>stop)return;
    ai=a.ord[j];auto &u=a.mark[ai];
    for(int h=0;h<nb;h++){
     bi=b.ord[h];auto &v=b.mark[bi];
     if(u.used&v.used)continue;
     ++paired;
     Mask rem={all.a^(u.used.a|v.used.a),all.b^(u.used.b|v.used.b)};
     last=&v;
     close(s,0,rem,u.time,u.end,u.qty,u.paid,u.gain,u.risk);
    }
   }
  }
  both+=high>before+1.e-12;
 }
} meet;
