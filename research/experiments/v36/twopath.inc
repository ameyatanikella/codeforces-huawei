// All joint placements of two runs around an unchanged subsequence.
struct TwoPath{
 struct Run{int a,b,l,h,u,v;ll o,p;};
 Run x,y;
 int ids[505],m;
 double high;
 int k0=-1,k1=-1;bool flip=false,ab;
 int period=atoi(envs("EACH","4096")),near=atoi(envs("NEAR","1")),maxlen=atoi(envs("LEN","5")),old=atoi(envs("OLD","256"));
 double temp=atof(envs("TWO","1.17")),take=atof(envs("PULL","1.2")),begin=atof(envs("START",".18")),finish=atof(envs("END",".968"));
 ll scans=0,distinct=0,double0=0,accept=0,far=0,better=0,records=0;
 void init(const State&s,int a,int b,int c,int d){
  m=0;for(int i=0;i<N;i++)if(i<a||(i>=b&&i<c)||i>=d)ids[m++]=s.p[i];
  ab=false;
  auto make=[&](int L,int R){
   Run z={L,R,0,m,s.p[L],s.p[R-1],s.PO[R]-s.PO[L],s.PP[R]-s.PP[L]};
   auto gap=[&](int p){
    if(p<a)return p;
    if(p<b){if(L==c)ab=true;return -1;}
    if(p<c)return p-b+a;
    if(p<d){if(L==a)ab=true;return -1;}
    return p-b+a-d+c;
   };
   for(int k=L;k<R;k++){
    int v=s.p[k];
    for(int u:pred[v])z.l=max(z.l,gap(s.pos[u])+1);
    for(int u:succ[v]){int i=gap(s.pos[u]);if(i>=0)z.h=min(z.h,i);}
   }
   return z;
  };
  x=make(a,b);y=make(c,d);
 }
 void search(const State&s,WindowPenalty&w,double rate,double pressure,double noise,RNG&r){
  auto value=[&](int u,int v){
   uint32_t j=junction[u][v];
   return (j&524287)*.001*s.invQG-(j>>19)*.000002;
  };
  int last=-1;
  for(int i=m-1;i>=0;i--)if(WindowPenalty::distance(ids[i],i+N-m)>8){last=i;break;}
  high=-1.e30;k0=-1;
  for(int rot=0;rot<1+!ab;rot++){
   auto&A=rot?y:x;auto&B=rot?x:y;
   int off=A.b-A.a;
   ll o=0,p=0;
   bool usable=true;
   int tx=0,ty=0,pos=-1;
   double max0=-1.e30;
   double both=value(A.v,B.u);
   double tax=rate*(A.o*B.p);
   for(int j=0;j<=m;j++){
    bool ax=usable&&j>=A.l&&j<=A.h;
    bool by=j>last&&j>=B.l&&j<=B.h;
    int u=j?ids[j-1]:N,v=j<m?ids[j]:N;
    if(ax||by){
     auto calc=[&](Run&r,int i,int sh,double&z){
      int a=sh;
      for(int t=r.a;t<r.b;t++){
       int v=s.p[t],q=w.distance(v,i+t-r.a);
       if(q>8)return false;
       a+=w.multiplier[v]*q;
      }
      z=-pressure*a-rate*(o*r.p-p*r.o);
      return true;
     };
     double e=0,g=0;
     ax=ax&&calc(A,j,tx,e);
     by=by&&calc(B,j+off,ty,g);
     double h=value(u,v);
     if(ax)e+=value(u,A.u)-h+noise*shock[r.next()&65535];
     if(by){
      g+=value(B.v,v)-tax+noise*shock[r.next()&65535];
      auto test=[&](double z,int i){if(z>high)high=z,flip=rot,k0=i,k1=j;};
      if(pos>=0)test(max0+g+value(u,B.u)-h,pos);
      if(ax)test(e+g+both,j);
     }
     if(ax&&e+value(A.v,v)>max0)max0=e+value(A.v,v),pos=j;
    }
    if(j<m){
     int a=ids[j];o+=O[a];p+=PIN[a];
     int d0=WindowPenalty::distance(a,j),dx=WindowPenalty::distance(a,j+off),dy=WindowPenalty::distance(a,j+N-m);
     if(d0>8)usable=false;
     if(dx>8)pos=-1,max0=-1.e30;
     tx+=w.multiplier[a]*(d0-dx);ty+=w.multiplier[a]*(dx-dy);
     if(!usable&&pos<0)break;
    }
   }
  }
 }
 vector<int> restore(const State&s,int i,int j,bool rev)const{
  vector<int>v;v.reserve(N);
  auto add=[&](Run z){for(int k=z.a;k<z.b;k++)v.push_back(s.p[k]);};
  for(int t=0;t<=m;t++){
   if(i==t)add(rev?y:x);
   if(j==t)add(rev?x:y);
   if(t<m)v.push_back(ids[t]);
  }
  return v;
 }
 bool run(State&s,RNG&r,WindowPenalty&w,double price,double pressure,double inv){
  int i=BADN&&r.range(2)?(s.pos[BADA[r.range(BADN)]]+1)%N:r.range(N);
  int j=r.range(N);
  auto len=[&](int a){
   return min(N-a,r.range(3)==0?min(maxlen,coalFwd[s.p[a]]):1+r.range(1+r.range(maxlen)));
  };
  int a=i,b=a+len(i);
  if(near==1||near==3){
   int u=s.p[b-1];
   int n=min(9,PREFN[u]);
   if(n){int k=s.pos[PREF[u*24+r.range(n)]&65535];j=near==1?k:max(0,k-1-r.range(maxlen));}
  }else if(near==2)j=clamp(i-39+r.range(80),0,N-1);
  else if(near==4&&recent.count){
   int z=recent.next[s.p[b-1]][r.range(recent.count)];if(z>=0)j=s.pos[z];
  }
  int c=j,d=j+len(j);if(a>c)swap(a,c),swap(b,d);
  if(b>c)return false;
  scans++;init(s,a,b,c,d);search(s,w,price*INV_B,pressure,temp/inv,r);
  if(k0<0)abort();
  int q=flip?k1+(d-c):k0,t=flip?k0:k1+(b-a);
  if(q==a&&t==c)return false;
  distinct++;
  auto p=restore(s,k0,k1,flip);
  int total=0;
  for(int k=0;k<N;k++){
   int z=p[k],u=w.distance(z,k);
   if(u>8)abort();
   total+=w.multiplier[z]*u;
  }
  State v;v.init(p);
  if(v.cost>B)return false;
  double delta=logq(v.G)-logq(s.G)-(v.cost-s.cost)*price*INV_B-(v.E-s.E)*.002-pressure*(total-w.total);
  if(delta+take*coins[r.next()&4095]/inv<=0)return false;
  for(int k:p)for(int z:pred[k])if(v.pos[z]>v.pos[k])abort();
  s=std::move(v);
  w.total=total;
  w.init(s);
  if(total)for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  accept++;double0+=q!=a&&t!=c;far+=min(abs(q-a),abs(t-c))>7;better+=delta>0;
  return true;
 }
} pair0;
