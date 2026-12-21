// Score both ways to install a desired arc. Closing the hole we
// leave behind and opening the other seam are equally important.
struct Viaduct{
 int mode=0;
 COUNTS
 void rate(const State&s,int u,int v,ll cu,ll cv,int du,int dv,double r,double &value,int &entry){
  int i=s.pos[u],j=s.pos[v];
  if(i+1==j||!mode)return;
  int x=s.at(i+1),y=s.at(j-1),w=s.at(i-1),d=s.at(j+1);
  auto val=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
  double base=val(u,v)-val(u,x)-val(y,v);
  double U=base+val(w,x)+val(y,u)-val(w,u);
  double V=base+val(y,d)+val(v,x)-val(v,d);
  AUDIT
  // Include displacement in the directional preference. The exact
  // constraints still guard every attempt made from the ranked table.
  U=r*(U-cu*INV_B);V=r*(V-cv*INV_B);
  if(!(mode&32)){U-=min(2.,.18*du);V-=min(2.,.18*dv);}
  double a=mode&4?.23:mode&8?.78:.46;
  double best=max(U,V);
  if(mode&1)value+=a*clamp(best,-3.,2.);
  if((mode&2)&&fabs(U-V)>(mode&16?.0:.4))entry=v|((V>=U?2:1)<<16);
  RESULT
 }
} viaduct;
