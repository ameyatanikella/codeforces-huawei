// Learn separate outgoing and incoming opportunity prices. Keep a
// diagonal estimate of their uncertainties. A lingering arc is a
// correlated observation, whereas a new partner can identify a price.
struct Purse{
 int mode=0;
 double c[505],p[505],bas[505],bb[505],vc[505],vp[505];
 int last[505];
 bool have=false,way=false;
 ll seen=0,uniqueEdges=0,carryCount=0;
 double sum=0,sumNew=0,energy=0;
 void fresh(){
  bool flip=have&&way!=mirrored;
  if(flip&&(mode&64)){
   int x[505];fill_n(x,N,-1);
   for(int a=0;a<N;a++){
    if(last[a]>=0)x[last[a]]=a;
    swap(c[a],p[a]);swap(vc[a],vp[a]);swap(bas[a],bb[a]);
   }
   copy_n(x,N,last);
   ++carryCount;
  }
  if(have&&((mode&64&&flip)||(mode&128&&!flip))){
   for(int i=0;i<N;i++){
    c[i]+=res[i]-bas[i];
    p[i]+=bid[i]-bb[i];
   }
  }else{
   fill_n(last,N,-1);
   fill_n(vc,N,1./38.);fill_n(vp,N,1./38.);
   copy_n(res,N,c);copy_n(bid,N,p);
  }
  copy_n(res,N,bas);copy_n(bid,N,bb);
  have=true;way=mirrored;
 }
 void reset(){copy_n(bas,N,res);copy_n(bb,N,bid);}
 void sample(const State&s){
  double growth=mode&4?.0034:mode&8?.00024:.000915;
  double damp=mode&16?.0012:mode&32?.014:.005;
  double retain=(1.-damp)*(1.-damp);
  for(int i=1;i<N;i++){
   int u=s.p[i-1],v=s.p[i];
   unsigned q=junction[u][v];
   double signal=(q&524287)*.001*s.invQG-(q>>19)*.000002;
   double err=signal-c[u]-p[v];
   bool same=last[u]==v;
   last[u]=v;
   double noise=1.;
   if((mode&1)&&same)noise=mode&256?2.:mode&512?17.:6.;
   if(mode&2)noise+=min(15.,abs(err)*4./scal);
   if((mode&1024)&&!same)noise*=.26;
   double a=vc[u],b=vp[v];
   double den=1./(noise+a+b);
   double kc=a*den,kp=b*den;
   vc[u]=growth+retain*a*(1.-kc);
   vp[v]=growth+retain*b*(1.-kp);
   if(mode&8192)kc=kp=.025;
   double change=clamp(err,-scal,scal);
   c[u]+=kc*change+damp*(bas[u]-c[u]);
   p[v]+=kp*change+damp*(bb[v]-p[v]);
   REPORT
  }
  last[s.p[N-1]]=-1;
  for(int i=0;i<N;i++){
   res[i]=bas[i]+.92*(c[i]-bas[i]);
   bid[i]=bb[i]+.92*(p[i]-bb[i]);
  }
 }
} purse;
