// A probability distribution over competing incoming/outgoing edges.
// The soft assignment estimates opportunity costs, without requiring that
// any edge be present. An optional nonlinear term changes annealing only.
struct Eddy{
 int mode=0,cycles=0;
 double strength=0,step=.153,spent=0;
 float rebate[505][505],likelihood[505][505];
 double mat[505][505],alpha0[505],beta0[505],rise[505],fall[505];
 void init(){
  mode=atoi(envs("MODE","0"));strength=0;
  step=mode&1?.077:mode&2?.345:.153;
 }
 void update(const State&s,double frac){
  ++cycles;double start=elapsed();
  double r=.001*s.invQG,unit=.001+38*min(.01,s.invQG);
  double heat=mode&4?.040:mode&8?.149:.074;
  if(mode&16)heat*=1.4-frac;
  heat*=unit;
  double fee=mode&32?.07:mode&64?.41:.195;
  double move=mode&128?.0:mode&256?.62:.235;
  double mix=mode&512?.44:.78;
  int count=mode&1024?16:8;
  int left[505],right[505];
  for(int u=0;u<N;u++){
   left[u]=lo[u];right[u]=hi[u];
   for(int v:pred[u])left[u]=max(left[u],s.pos[v]+1);
   for(int v:succ[u])right[u]=min(right[u],s.pos[v]-1);
  }
  auto charge=[&](int u,int t){
   int h=s.pos[u],m=t-(h<t);
   double c=((s.PO[t]-s.PO[h])*PIN[u]-(s.PP[t]-s.PP[h])*O[u])*INV_B;
   int d=max(0,max(left[u]-m,m-right[u]));
   return clamp(c,-unit*.5,unit*1.6)+.078*min(8,d)*unit;
  };
  auto reward=[&](int u,int v){
   unsigned z=junction[u][v];
   return (z&524287)*r-(z>>19)*.000002;
  };
  for(int u=0;u<N;u++){
   beta0[u]=1;
   for(int v=0;v<N;v++){
    if(weight[u][v]<-100){mat[u][v]=0;continue;}
    int i=s.pos[u]+1,j=s.pos[v];
    double cost=fee*min(tax[u][v],3*unit);
    if(move){
     double val=min(charge(u,j),charge(v,i));
     if(mode&2048){
      int k=(i+j)/2;
      val=min(val,charge(u,k)+charge(v,k));
     }
     cost+=move*(val+unit*.46*abs(i-j)/N);
    }
    if(mode&4096)cost-=.09*unit*isAnc(v,u);
    double x=(reward(u,v)-res[u]-bid[v]-cost)/heat;
    mat[u][v]=exp(clamp(x,-45.,15.));
   }
  }
  double sum[505];
  for(int iter=0;iter<count;iter++){
   fill_n(sum,N,0.);
   for(int u=0;u<N;u++){
    double z=0;for(int v=0;v<N;v++)z+=mat[u][v]*beta0[v];
    alpha0[u]=1./max(1.e-13,z);
    for(int v=0;v<N;v++)sum[v]+=alpha0[u]*mat[u][v];
   }
   for(int v=0;v<N;v++)beta0[v]=1./max(1.e-13,sum[v]);
  }
  for(int u=0;u<N;u++){
   rise[u]=clamp(-heat*log(alpha0[u]),-unit,unit);
   fall[u]=clamp(-heat*log(beta0[u]),-unit,unit);
  }
  double shift=0;
  for(int u=0;u<N;u++)shift+=rise[u]-fall[u];
  shift/=(2*N);
  for(int u=0;u<N;u++)rise[u]-=shift,fall[u]+=shift;
  double lambda=mode&8192?.24:mode&16384?-.14:.094;
  double fade=clamp(((mode&32768)?.75:.966)-frac,0.,.19)/.19;
  strength=fade*lambda*unit;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   double prob=likelihood[u][v]=clamp(mat[u][v]*alpha0[u]*beta0[v],0.,1.);
   double residual=(res[u]+bid[v]+mix*(rise[u]+fall[v])-reward(u,v))/unit;
   double y=mode&65536?prob:mode&131072?min(1.,3.*prob):sqrt(prob);
   if(mode&262144)y=min(.0,max(-1.,1.-residual*3.));
   rebate[u][v]=float(strength*((mode&524288)?0.:y));
   if(mode&1048576)rebate[u][v]+=.76*unit*fade*clamp(residual-.41,0.,.71);
  }
  if(mode&2097152){
   for(int u=0;u<N;u++){
    res[u]+=mix*rise[u];bid[u]+=mix*fall[u];
   }
  }
  spent+=elapsed()-start;
 }
 void show(){fprintf(stderr,"eddy %d %.6f\n",cycles,spent);}
 inline double local(int x,int y,int z,int A,int B,int C)const{
  return rebate[x][B]+rebate[y][C]+rebate[z][A]-rebate[x][A]-rebate[y][B]-rebate[z][C];
 }
 inline double add(const State&s,const Move&m)const{
  if(!strength||m.type)return 0.;
  int a=m.a,b=m.b,c=m.c;
  return local(a?s.p[a-1]:N,s.p[b-1],s.p[c],s.p[a],s.p[b],c+1<N?s.p[c+1]:N);
 }
} relief;
