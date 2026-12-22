// Move two disjoint variable-length strings as a single directed exchange.
// Adjacent sources split around the open cut, or distant sources meet at it.
// Neither a single delivery nor a single pickup must be an admissible route.
struct TwoStrings{
 int plan=0;
 double phase=0;
 long long priced[2]={},admissible[2]={},accepted[2]={},checked=0;
 struct Transfer{
  int a,A,b,B0,i,j,na,nb,x,y,pay;
  Move m;
  double score;
  int where(int old)const{
   if(a<=old&&old<A)return x+(old-a);
   if(b<=old&&old<B0)return y+(old-b);
   return old-na*(old>=A)-nb*(old>=B0)+na*(old>=i)+nb*(old>=j);
  }
  bool quote(const State&s,const WindowPenalty&w,double price,double pressure,double room,double best,bool verify){
   na=A-a;nb=B0-b;
   x=i-na*(i>=A)-nb*(i>=B0)+nb*(j<i);
   y=j-na*(j>=A)-nb*(j>=B0)+na*(i<=j);
   auto&O0=s.PO;auto&P=s.PP;
   ll ox=O0[A]-O0[a],oy=O0[B0]-O0[b],px=P[A]-P[a],py=P[B0]-P[b];
   // Transport across the common backbone. Each pair of mobile agents
   // must still be charged exactly once if the two strings cross.
   auto change=[&](int u,int v,ll o,ll p){
    return (O0[v]-O0[u]-ox*((v>=A)-(u>=A))-oy*((v>=B0)-(u>=B0)))*p
          -(P[v]-P[u]-px*((v>=A)-(u>=A))-py*((v>=B0)-(u>=B0)))*o;
   };
   m.dC=change(a,i,ox,px)+change(b,j,oy,py)+((a<b)-(i<=j))*(oy*px-ox*py);
   int dg=0,de=0;
   double credit=0.;
   auto link=[&](int k,int l,int f){
    if(k<0||l>=N)return;
    int u=s.p[k],v=s.p[l];
    unsigned z=junction[u][v];
    dg+=f*int(z&524287);de+=f*int(z>>19);
    if(relief.strength)credit+=f*relief.rebate[u][v];
   };
   auto enter=[&](int a,int b){link(a,b,1);};
   auto leave=[&](int a,int b){link(a,b,-1);};
   if(A==b){
    leave(a-1,a);leave(A-1,b);leave(B0-1,B0);
    enter(a-1,B0);
   }else{
    leave(a-1,a);leave(A-1,A);leave(b-1,b);leave(B0-1,B0);
    enter(a-1,A);enter(b-1,B0);
   }
   leave(i-1,i);enter(i-1,a);enter(B0-1,j);
   if(i==j)enter(A-1,b);
   else leave(j-1,j),enter(j-1,b),enter(A-1,i);
   m.a=min({a,b,i,j});m.c=max({A,B0,i,j})-1;m.b=A;
   m.dGi=dg;m.dEi=de;
   score=room+deltaF(s,m,1,price)+credit;
   int n=-w.before(m);
   if(!verify&&(score<=best+pressure*n||tide.avoid(s,m,score)))return false;
   auto mobile=[&](int l,int r){
    for(int k=l;k<r;k++){
     int u=s.p[k],p=where(k);
     int d=w.distance(u,p);
     if(d>8)return false;
     n+=d*w.multiplier[u];
     for(int v:pred[u])if(where(s.pos[v])>=p)return false;
     for(int v:succ[u])if(where(s.pos[v])<=p)return false;
    }
    return true;
   };
   if(!mobile(a,A)||!mobile(b,B0))return false;
   if(!w.freeAll){
    auto stop=[](int){return false;};
    for(int k=m.a;k<=m.c;){
     if(k==a){k=A;continue;}
     if(k==b){k=B0;continue;}
     int r=m.c+1;
     if(k<a)r=min(r,a);
     if(k<b)r=min(r,b);
     if(k<i)r=min(r,i);
     if(k<j)r=min(r,j);
     if(!w.run(k,r-1,where(k)-k,n,stop))return false;
     k=r;
    }
   }
   pay=n;score-=pressure*n;
   return true;
  }
  void rebuild(const State&s,int*p)const{
   for(int k=m.a;k<=m.c;k++)p[where(k)]=s.p[k];
  }
  void check(const State&s,const WindowPenalty&w,bool ok)const{
   vector<int>z=s.p;
   rebuild(s,z.data());State u;u.init(z);
   bool good=true;int amount=0;
   for(int k=0;k<N;k++){
    int v=z[k];if(u.pos[v]!=k||where(s.pos[v])!=k)abort();
    int d=w.distance(v,k);if(d>8)good=false;
    amount+=d*w.multiplier[v];
    for(int x:pred[v])if(u.pos[x]>=k)good=false;
   }
   if(good!=ok||u.cost!=s.cost+m.dC||u.Gi!=s.Gi+m.dGi||u.Ei!=s.Ei+m.dEi||(ok&&amount!=w.total+pay))abort();
  }
 };
 bool search(State&s,WindowPenalty&w,int g,double room,double price,double pressure,int depth){
  if(!plan||(!(plan&64)&&phase>.71)||((plan&32)&&depth!=prevDepth))return false;
  int u=s.p[g-1],v=s.p[g];
  int span=plan&16?4:plan&512?1:2;
  int width=min(nr[v],span),length=min(PREFN[u],span);
  Transfer chosen{},trial{};
  double top=0;
  bool gather=false;
  for(int turn=0;turn<2;turn++){
   bool join=(plan&4)?turn==0:turn==1;
   if(!join&&!(plan&2))continue;
   if(join&&(plan&1024))continue;
   if(turn&&top>0&&!(plan&2048))break;
   for(int ix=0;ix<width;ix++){
    int I=s.pos[invQ[v][ix]]+1;
    for(int jx=0;jx<length;jx++){
     int J=s.pos[PREF[u*24+jx]&65535];
     if(I==J||I==g||J==g)continue;
     for(int e=0;e<((plan&8||plan&256)?2:1);e++){
      int ka=e?(plan&256?2:min(6,join?coalFwd[s.p[J]]:coalBwd[u])):1;
      int kb=e?(plan&256?2:min(6,join?coalBwd[s.p[I-1]]:coalFwd[v])):1;
      if(e&&ka+kb<=2)continue;
      int a=join?J:g-ka,b=join?I-kb:g,A=a+ka,D=b+kb,i=join?g:J,j=join?g:I;
      if(a<0||b<0||A>N||D>N)continue;
      if(join&&A>=b&&D>=a)continue;
      auto inside=[&](int q){return a<=q&&q<=A||b<=q&&q<=D;};
      if(inside(i)||inside(j))continue;
      trial.a=a;trial.A=A;trial.b=b;trial.B0=D;trial.i=i;trial.j=j;
      ++priced[join];
      bool verify=(plan&65536)&&((priced[join]&31)==0);
      bool ok=trial.quote(s,w,price,pressure,room,top,verify);
      if(verify){++checked;trial.check(s,w,ok);}
      if(!ok||trial.score<=top||tide.avoid(s,trial.m,trial.score))continue;
      ++admissible[join];
      auto&m=trial.m;array<ll,3> key{s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi};
      int h=depth;
      while(h<=prevDepth&&oldKey[h]!=key)++h;
      if(h<=prevDepth)continue;
      top=trial.score;chosen=trial;gather=join;
     }
    }
   }
  }
  if(top<=0)return false;
  auto&m=chosen.m;int path[505];chosen.rebuild(s,path);
  copy(path+m.a,path+m.c+1,s.p.begin()+m.a);s.rebuild(m.a,m.c);
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,chosen.pay);++accepted[gather];
  return true;
 }
} two;
