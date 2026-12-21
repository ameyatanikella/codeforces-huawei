// A gap is a pair of live endpoints. Fill it with a donor substring or
// move one endpoint away with a substring. Defer one new connection.
struct GapWalk {
 int K=10,D=16,spread=6,scheme;
 double fee,unit,invT,noise,hold,price;
 double reward[505][505],loss[505][505];
 int out[505][32],in[505][32],nout[505],nin[505];
 int tag[505][505],stamp=0,cut[64];
 long long steps=0,tot=0,wins=0;
 void lists(State &s){
  unit=.001+38*min(.01,s.invQG);
  // Price an endpoint move at either end. Cheap intermediate shifts
  // are still allowed, and enough distant arcs survive to escape.
  static double w0[505][505];
  for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
   unsigned x=junction[i][j];
   reward[i][j]=((x&524287)*.001*s.invQG-(x>>19)*2.e-6)/unit;
   loss[i][j]=((i<N?res[i]:0)+(j<N?bid[j]:0))/unit-reward[i][j];
   if(i==N||j==N)continue;
   if(weight[i][j]<-100){w0[i][j]=-1.e6;continue;}
   int a=s.pos[i],b=s.pos[j];
   auto bill=[&](int v,int k,int d){
    double c=((s.PO[k]-s.PO[d])*PIN[v]-(s.PP[k]-s.PP[d])*O[v])*INV_B/unit;
    return .75*clamp(c,-.4,2.)+.15*min(7,WindowPenalty::distance(v,k-(d<k)));
   };
   w0[i][j]=-loss[i][j]-.7*min(bill(i,b,a),bill(j,a+1,b))-.2*abs(a-b)/N;
  }
  for(int u=0;u<N;u++)for(int side=0;side<2;side++){
   int &n=side?nin[u]:nout[u],*dst=side?in[u]:out[u];n=0;
   double a[32];
   for(int v=0;v<N;v++){
    double f=side?w0[v][u]:w0[u][v];
    if(f<-100||(n==K&&a[K-1]>=f))continue;
    int j=min(n,K-1);
    while(j&&a[j-1]<f)a[j]=a[j-1],dst[j]=dst[j-1],--j;
    a[j]=f;dst[j]=v;n=min(n+1,K);
   }
  }
 }
 bool chain(State&s,WindowPenalty&w,RNG&r,int g,int depth,double room){
  steps++;
  int *p=s.p.data(),*pos=s.pos.data();
  int u=g?p[g-1]:N,v=g<N?p[g]:N;
  tag[u][v]=stamp;
  Move take;int moveGap=-1,pen=0;
  double best=-hold,netroom=0;
  auto test=[&](int i,int j,int k){
   int a=min(min(i,j),k),c=max(max(i,j),k),b=i+j+k-a-c;
   if(a==b||b==c||a<0||c>N)return;
   int x=a?p[a-1]:N,y=p[b-1],z=p[c-1],A=p[a],B0=p[b],C=c==N?N:p[c];
   if(tag[x][B0]==stamp||tag[y][C]==stamp||tag[z][A]==stamp)return;
   int dx=c-b,dy=b-a;
   if(w.HIK[a]+dx>5||w.LOK[b]+dy>5||w.HIK[b-1]+dx>5||w.LOK[c-1]+dy>5)return;
   double h=loss[x][B0],j1=loss[y][C],l=loss[z][A];
   double high=max(h,max(l,j1));
   double add=depth?min(.95,high*.96):0;
   ll dc=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
   double delta=room+loss[x][A]+loss[y][B0]+loss[z][C]-h-j1-l-dc*price;
   Move m;m.a=a;m.b=b;m.c=c-1;m.dC=dc;
   int old=w.before(m);
   if(delta+old*fee<=min(0.,best-add)-.12)return;
   int diff=w.delta(s,m,old,[](int){return false;});
   if(diff==w.forbidden)return;
   delta-=diff*fee;
   double choice=delta+add;
   if(choice<best-.12&&delta<0)return;
   if(!precedenceBlock(s,m))return;
   unsigned f=junction[x][B0]+junction[y][C]+junction[z][A],o=junction[x][A]+junction[y][B0]+junction[z][C];
   m.dGi=int(f&524287)-int(o&524287);m.dEi=int(f>>19)-int(o>>19);
   double exact=room+deltaF(s,m,1)/unit-diff*fee;
   int next=h==high?a:j1==high?c:a+dx;
   double score=exact+add+noise*clamp(shock[r.next()&65535],-2.,3.);
   if(exact>1e-10)score=10+exact;
   if(score>best){best=score;moveGap=next;pen=diff;take=m;netroom=exact;}
  };
  // Probe all three placements of the unresolved cut on the cycle.
  int n=u==N?0:nout[u],m=v==N?0:nin[v];
  for(int t=0;t<max(n,m);t++){
   int d=t<2?spread:t<5?(spread+1)/2:2;
   if(t<n){
    int j=pos[out[u][t]];
    if(j!=g&&j+1!=g){
     for(int z=1;z<=d;z++){
      if(j<g&&j+z>=g)break;
      test(g,j,j<g?j+z:j+z);test(g,j,g-z);
     }
     if(scheme&1)for(int q=0;q<min(m,5);q++){
      int k=pos[in[v][q]]+1;
      if((g<j)^(j<k)^(k<g))continue;
      test(g,j,k);
     }
    }
   }
   if(t<m){
    int i=pos[in[v][t]]+1;
    if(i!=g&&i!=g+1)for(int z=1;z<=d;z++){
     if(g<i&&i<=g+z)break;
     test(g,i,i-z);test(g,i,g+z);
    }
   }
  }
  if(moveGap<0)return false;
  turn(s,w,take,pen);
  if(netroom>1e-10|| (depth&&chain(s,w,r,moveGap,depth-1,netroom)))return true;
  take.b=take.a+take.c+1-take.b;take.dGi=-take.dGi;take.dEi=-take.dEi;take.dC=-take.dC;
  turn(s,w,take,-pen);
  return false;
 }
 void run(State&s,RNG&r,double end){
  double start=elapsed();if(start>=end)return;
  scheme=atoi(envs("MODE","1"));
  if(scheme&2)K=5,spread=3;
  if(scheme&4)K=16,spread=9;
  if(scheme&8)D=32;
  WindowPenalty w;fill_n(w.multiplier,N,1);w.init(s);
  lists(s);
  double t=0,restart=.12,adjust=0;
  int count=0,total=0;
  while((t=(elapsed()-start)/(end-start))<1.){
   if(t>=restart){
    s=BEST;w.total=0;w.init(s);restart+=.12;
   }
   double frac=fmod(t,.12)/.12;
   double temp=(scheme&16?0.0:.037)*pow(.16,frac)*exp(adjust);
   hold=.16+temp*3;noise=.054+.02*(1-frac);
   fee=(scheme&32)?2.:.043+frac*frac*.29;price=INV_B/unit;
   for(int z=0;z<32;z++){
    ++stamp;tot++;
    int g=r.range(N+1);
    for(int k=0;k<2;k++){
     int j=1+r.range(N-1);
     if(g&&g<N&&loss[s.p[j-1]][s.p[j]]>loss[s.p[g-1]][s.p[g]])g=j;
    }
    if(chain(s,w,r,g,D,coins[r.next()&4095]*temp)){
     wins++;count++;
     if(!w.total)offerBest(s);
    }
    if(++total>=512){
     adjust=clamp(adjust+clamp(.5-count/52.,-.15,.15),-1.5,.95);count=total=0;
    }
   }
  }
  s=BEST;fprintf(stderr,"rounds %lld steps %lld success %lld\n",tot,steps,wins);
 }
};
