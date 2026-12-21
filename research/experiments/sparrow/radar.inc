// Estimate the reward of a requested join after charging for the two
// old endpoints, slot displacement, and moving between precedence levels.
struct Radar{
 int mode=0;
 int nt[505],nb[505][12];
 double along=0;
 int left[505],right[505];
 void intervals(const State&s){
  for(int u=0;u<N;u++){
   int l=lo[u],h=hi[u];
   for(int v:pred[u])l=max(l,s.pos[v]+1);
   for(int v:succ[u])h=min(h,s.pos[v]-1);
   left[u]=l;right[u]=h;
  }
 }
 double rank(const State&s,int u,int v,bool incoming,double r)const{
  int i=s.pos[u],j=s.pos[v],p=s.at(j-1),y=s.at(i+1);
  double earn=sv(u,v)*s.invQG-.002*rv(u,v);
  double reg=(earn-res[u]-bid[v])*r;
  double margin=incoming?
   (y==-1?0.:(sv(u,y)*s.invQG-.002*rv(u,y)-res[u]-bid[y])*r):
   (p==-1?0.:(sv(p,v)*s.invQG-.002*rv(p,v)-res[p]-bid[v])*r);
  int f=j-(i<j),g=i+(i<j),di=abs(j-i-1);
  int a=WindowPenalty::distance(u,f),b=WindowPenalty::distance(v,g);
  auto pay=[&](int z,int k){int h=s.pos[z];return ((s.PO[k]-s.PO[h])*PIN[z]-(s.PP[k]-s.PP[h])*O[z])*(r*INV_B);};
  auto cut=[](double x){return clamp(x,-.5,1.2);};
  double pu=pay(u,j),pv=pay(v,i+1);
  double pos=0;
  if(mode&1){
   int lower=max(lo[u],lo[v]-1),upper=min(hi[u],hi[v]-1);
   int l=max(left[u],left[v]-1),h=min(right[u],right[v]-1);
   double z=1e5;
   if(lower<=upper)for(int k:{i,j-1,(i+j)/2,l,h}){
    k=clamp(k,lower,upper);
    double d=pay(u,k)+pay(v,k+1)+.024*max({0,l-k,k-h})+.003*(abs(k-i)+abs(k+1-j));
    z=min(z,d);
   }
   pos=-3.15*cut(z)-.45*(l>h)-1.34*min(1.,.12*min(a,b))-.21*min(1.,di/60.)-.24*min(1.,di/12.);
   pos-=.42*((left[u]>f||right[u]<f)&&(left[v]>g||right[v]<g));
  }else{
   double c=cut(min(pu+.095*a,pv+.095*b));
   pos=-1.07*cut(pu)-.9*cut(pv)+1.02*cut(min(pu,pv))-.4*c-2.8*max(0.,c);
   pos+=-.71*min(1.,di/60.)-.72*min(1.,.1*a)-.42*min(1.,.1*b)+1.52*min(1.,.12*min(a,b));
  }
  double h=12.*reg-3.05*margin-3.65*min(1.,tax[u][v]*r)-.09*(i>j)+.84*isAnc(v,u);
  if(mode&2)h+=1.8*(earn*r-reg);
  if(mode&4)h-=1.4*trust[incoming?u:(p<0?u:p)]/16.;
  if(mode&8)h+=v==preferred[u].front()?1.5:0.;
  if(mode&16)h+=1.7*min(1.,di/60.);
  if(mode&32)h+=.9*pos;
  return h+pos-((i+1==j)?(mode&64?2.3:15.):0.);
 }
} radar;
