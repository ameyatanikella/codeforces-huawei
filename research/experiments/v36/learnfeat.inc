struct Hint{
 static constexpr int K=37;
 float x[K];
};
static int prevCap[505],postCap[505];
static inline void grange(const State&s){
 for(int i=0;i<N;i++){
  int u=s.p[i],a=-1,b=N;
  for(int x:pred[u])a=max(a,s.pos[x]);
  for(int x:succ[u])b=min(b,s.pos[x]);
  prevCap[u]=a;postCap[u]=b;
 }
}
static inline Hint attributes(const State&s,int u,int v,int active,int rank=0,int inv=0){
 int i=s.pos[u],j=s.pos[v],a=s.at(i+1),b=s.at(j-1);
 double scale=.001+38*min(.01,s.invQG),r=1./scale;
 auto q=[&](int x,int y){return sv(x,y)*s.invQG-.002*rv(x,y);};
 double z=q(u,v)*r,lost0=q(u,a)*r,lost1=q(b,v)*r;
 int dv=WindowPenalty::distance(v,i+(i<j)),du=WindowPenalty::distance(u,j-(i<j));
 double invB=double(r)*INV_B;
 int l=i+1,h=j+(i>j);
 ll dCv=O[v]*(s.PP[h]-s.PP[l])-PIN[v]*(s.PO[h]-s.PO[l]);
 int l1=i+(i<j),h1=j;
 ll dCu=(s.PO[h1]-s.PO[l1])*PIN[u]-(s.PP[h1]-s.PP[l1])*O[u];
 // Individual displacements in the unchanged background. Omit the other endpoint.
 double pu=dCu*invB,pv=dCv*invB;
 int du0=i<j?max(0,j-postCap[u]):max(0,prevCap[u]+1-j);
 int dv0=i<j?max(0,prevCap[v]-i):max(0,i+1-postCap[v]);
 double strength=(b<0?0:res[b])*r,strength2=(a<0?0:bid[a])*r;
 double place=min(pu+.1*du,pv+.1*dv);
 double di=abs(i-j+1);
 double s0=r*tax[u][v],reg=z-(bid[v]+res[u])*r;
 double cf=sv(u,v)*s.invQG*r;
 Hint out;int p=0;
 auto add=[&](double v){out.x[p++]=v;};
 add(z);add(min(1.,z));add(reg);add(max(0.,reg));add(cf);add(lost1);add(lost1-strength);add(lost0-strength2);
 add(min(1.,s0));add(min(5.,s0));add(s0>0);
 add(min(5.,di/60.));add(di<12);add(di<4);add(i>j);
 add(min(1.,du*.2));add(min(1.,dv*.2));add(min(1.,du0*.1));add(min(1.,dv0*.1));
 add(min(8.,min(du,dv)*.2));add(min(1.,min(du+du0,dv+dv0)*.2));
 add(clamp(pu,-1.,3.));add(clamp(pv,-1.,3.));add(clamp(min(pu,pv),-1.,2.));add(clamp(place,-1.,3.));
 add(max(0.,min(place,2.)));add(min(2.,(hi[v]-lo[v])*.013));add(min(2.,(hi[u]-lo[u])*.013));
 add(min(1.,abs(double(O[v])*s.PP[N]-PIN[v]*s.PO[N])*invB));
 add(min(1.,abs(double(O[u])*s.PP[N]-PIN[u]*s.PO[N])*invB));
 add(rank==1);add(inv==1);add(1./(rank+.2));add(1./(inv+.2));add(min(5.,log(1.+rank)));add(min(5.,log(1.+inv)));
 add(active);
 if(p!=Hint::K)abort();
 return out;
}
