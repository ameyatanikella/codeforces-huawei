// Build a cyclic transfer of separated, equally long pieces. The
// linear terms in the bill telescope only after the transfer closes.
// At every new slot compensate for the existing replacements on both
// its left and right. All untouched agents keep their original positions.
struct Pinwheel{
 static constexpr int K=9,W=8;
 struct Path{
  int id[K],n=0,dg=0,de=0,pen=0;
  ll cost=0;
  double key=0,rank=0;
 };
 Path now[W],later[W],answer;
 int h=0,mode=0,width=0,depth=0,period=0,branch=0,number=0,seen[505];
 double start=0,stop=0,spent=0,limit=0,unit=0,scale=0,price=0,pressure=0,noise=0;
 ll attempts=0,tried=0,extended=0,closed=0,worth=0,accepted=0,deep=0,paid=0,checked=0;
 double total=0;
 RNG draw{1234455102053ULL};
 void init(double finish){
  mode=atoi(envs("MODE","0"));
  width=mode&1?1:mode&2?7:3;
  depth=mode&4?2:mode&8?3:mode&16?8:5;
  period=mode&32?1024:mode&64?8192:2048;
  branch=mode&128?4:mode&256?12:7;
  limit=finish*(mode&512?.151:mode&1024?.026:.063);
  start=mode&2048?.018:mode&4096?.51:mode&8192?.74:.117;
  stop=mode&16384?.735:.969;
 }
 void show(long it,long ac){
  fprintf(stderr,"wheel %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld %.7f %.7f\n",it,ac,attempts,tried,extended,closed,worth,accepted,deep,paid,checked,total,spent);
 }
 ll o(const State&s,int i)const{return s.PO[i+h]-s.PO[i];}
 ll p(const State&s,int i)const{return s.PP[i+h]-s.PP[i];}
 unsigned e(const State&s,int i,int j)const{
  return junction[j?s.p[j-1]:N][s.p[i]]+junction[s.p[i+h-1]][j+h==N?N:s.p[j+h]];
 }
 double link(unsigned a)const{return (a&524287)*scale-(a>>19)*.000002;}
 bool put(const State&s,const WindowPenalty&w,Path&t,int j,bool finish){
  int i=t.id[t.n-1],diff=0;
  if(!w.freeAll){
   for(int k=0;k<h;k++){
    int u=s.p[i+k],x=w.distance(u,j+k);
    if(x>(mode&32768?0:8))return false;
    diff+=w.multiplier[u]*x-w.D[j+k];
   }
  }
  ll a=o(s,i),b=p(s,i),do0=a-o(s,j),dp=b-p(s,j);
  ll dc=a*(s.PP[i+h]-s.PP[j+h])+b*(s.PO[j]-s.PO[i]);
  for(int q=1;q<t.n;q++){
   int y=t.id[q],x=t.id[q-1];
   dc+=y<j?(o(s,x)-o(s,y))*dp:do0*(p(s,x)-p(s,y));
  }
  unsigned old=e(s,j,j),fresh=e(s,i,j);
  t.dg+=int(fresh&524287)-int(old&524287);t.de+=int(fresh>>19)-int(old>>19);
  t.cost+=dc;t.pen+=diff;
  if(finish)return true;
  double bias=mode&65536?0:mode&131072?1.:.5;
  t.key+=link(fresh)-link(old)+bias*(link(old)-link(e(s,i,i)))-price*dc-pressure*diff;
  t.rank=t.key+noise*shock[draw.next()&65535];
  t.id[t.n++]=j;return true;
 }
 bool valid(const State&s,const Path&t)const{
  auto index=[&](int x){
   int i=s.pos[x];
   for(int r=0;r<t.n;r++)if(unsigned(i-t.id[r])<unsigned(h))return t.id[(r+1)%t.n]+i-t.id[r];
   return i;
  };
  for(int j=0;j<t.n;j++)for(int k=0;k<h;k++){
   int v=s.p[t.id[j]+k],q=t.id[(j+1)%t.n]+k;
   for(int y:pred[v])if(index(y)>=q)return false;
   for(int y:succ[v])if(index(y)<=q)return false;
  }
  return true;
 }
 State materialize(const State&s,const Path&t)const{
  vector<int> v=s.p;
  for(int i=0;i<t.n;i++)copy_n(s.p.data()+t.id[i],h,v.data()+t.id[(i+1)%t.n]);
  State q;q.init(v);return q;
 }
 void audit(const State&s,const WindowPenalty&w,const Path&t,bool flag){
  State q=materialize(s,t);bool legal=true;int d=0;
  for(int i=0;i<N;i++){
   int u=q.p[i];d+=w.multiplier[u]*w.distance(u,i);
   for(int v:succ[u])if(i>=q.pos[v])legal=false;
  }
  if(q.cost-s.cost!=t.cost||q.Gi-s.Gi!=t.dg||q.Ei-s.Ei!=t.de||w.total+t.pen!=d||legal!=flag)abort();
  ++checked;
 }
 bool search(State&s,WindowPenalty&w,double temp){
  ++attempts;
  int pos=draw.range(N);
  if(BADN&&!(mode&262144)&&draw.range(2))pos=(s.pos[BADA[draw.range(BADN)]]+1)%N;
  int len=mode&524288?1:mode&1048576?2:mode&2097152?7:4;
  h=1+draw.range(len);
  if((mode&4194304)||(!(mode&8388608)&&draw.range(3)==0))h=max(1,min(8,coalFwd[s.p[pos]]));
  pos=min(N-h,pos);
  double coin=(mode&16777216?0.:mode&33554432?1.7:.8)*coins[draw.next()&4095]*temp;
  double high=-coin;
  now[0]=Path{};now[0].id[0]=pos;now[0].n=1;answer.n=0;
  int n=1;
  for(int ds=1;ds<depth&&n;ds++){
   int count=0;
   for(int a=0;a<n;a++){
    const Path&before=now[a];
    int i=before.id[ds-1],x=s.p[i],y=s.p[i+h-1];++number;
    auto offer=[&](int j){
     if(j<0||j>N-h||seen[j]==number)return;
     seen[j]=number;
     for(int r=0;r<ds;r++)if(abs(j-before.id[r])<=h)return;
     ++tried;Path t=before;
     if(!put(s,w,t,j,false))return;
     ++extended;
     if(ds+1<depth){
      if(count<width||t.rank>later[width-1].rank){
       int l=min(width-1,count);count=min(count+1,width);
       while(l>0&&later[l-1].rank<t.rank)later[l]=later[l-1],--l;
       later[l]=t;
      }
     }
     if((mode&67108864)&&ds==1)return;
     if(!put(s,w,t,pos,true))return;
     ++closed;
     if((mode&134217728)&&!(closed%13))audit(s,w,t,valid(s,t));
     if(s.cost+t.cost>B) return;
     double bound=t.dg*scale-.000002*t.de-price*t.cost-pressure*t.pen;
     if(bound<=high) return;
     double gain=logq(.001*(s.Gi+t.dg))-logq(s.G)-.000002*t.de-price*t.cost-pressure*t.pen;
     if(gain<=high||!valid(s,t))return;
     ++worth;
     if(tide.at-tide.full[tide.index(s.cost+t.cost,s.Gi+t.dg,s.Ei+t.de)]<=32)return;
     high=gain;answer=t;
    };
    if(mode&268435456){
     for(int j=0;j+h<=N;j++)offer(j);
    }else{
     for(int z=0;z<min(nr[x],branch);z++)offer(s.pos[invQ[x][z]]+1);
     for(int z=0;z<min(PREFN[y],branch);z++)offer(s.pos[PREF[y*24+z]&65535]-h);
     if(chronicle.active&&recent.count){
      int left=draw.range(recent.count);
      for(int z=0;z<min(5,recent.count);z++){
       if(++left>=recent.count)left=0;
       int a0=chronicle.parent[x][left],b0=recent.next[y][left];
       offer(a0<0?0:s.pos[a0]+1);offer((b0<0?N:s.pos[b0])-h);
      }
     }
     for(int z=0;z<4;z++)offer(draw.range(N-h+1));
    }
   }
   n=count;for(int k=0;k<n;k++)now[k]=later[k];
  }
  if(!answer.n)return false;
  if(mode&134217728)audit(s,w,answer,true);
  State v=materialize(s,answer);w.total+=answer.pen;w.init(v);
  if(w.total)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  s=std::move(v);tide.record(s);
  if(!w.total)offerBest(s);
  ++accepted;deep+=answer.n>2;paid+=high>0;total+=high;return true;
 }
 bool go(State&s,WindowPenalty&w,double f,double deadline,double cost,double bias,double temp){
  if(f<start||f>=stop||spent>limit*(.12+f))return false;
  double t=elapsed();if(t+.007>deadline)return false;
  scale=.001*s.invQG;unit=.001+38*min(.01,s.invQG);
  noise=(mode&536870912?0.:.064)*unit;price=cost*INV_B;pressure=bias;
  bool good=search(s,w,temp);spent+=elapsed()-t;
  return good;
 }
} spin0;
