"""Diversification by an arc potential with exact accounting on every realized rotation."""
from common import *
def field(s):
 for a,z in [('static inline bool quick','static int crossed'),('static inline bool fan','static int maxBlock'),('static bool chainStep','struct Survival'),('auto rescue=','if(d+coin+pressure*old<=0)')]:
  k=s.index(a); l=s.index(z,k)
  s=s[:k]+s[k:l].replace('junction[','guide46[')+s[l:]
 s=sub(s,'static int oldP=',r'''static unsigned guide46[505][505];
static bool guided46;
static void charge46(const State&s,double scale,double frac){
 static int last[505],age[505];
 static vector<pair<int,int>> touched;
 static int mode=atoi(envs("MODE46","0"));
 static double intensity=atof(envs("POWER46","0.09"));
 static double start=atof(envs("START46","0.26"));
 for(auto [x,y]:touched)guide46[x][y]=junction[x][y];
 touched.clear();
 guided46=frac>=start&&frac<.91;
 if(!guided46)return;
 double amplitude=intensity*min({1.,(frac-start)*10,(.91-frac)*9});
 for(int k=0;k<N-1;++k){
  int x=s.p[k],y=s.p[k+1];
  if(last[x]!=y)age[x]=0;
  last[x]=y;
  int a=++age[x];
  if(a<2)continue;
  double z=(res[x]+bid[y]-sv(x,y)*s.invQG+.002*rv(x,y))/scale;
  double w=mode==0?clamp(.6+z*1.8,.0,1.4):mode==1?1.:mode==2?clamp(1.-z*2,.0,1.5):0.;
  if(mode==3){
   int l=max(0,k-20),r=min(N,k+21);
   ll p=s.PP[r]-s.PP[l],o=s.PO[r]-s.PO[l];
   w=clamp(((O[x]-O[y])*p-(PIN[x]-PIN[y])*o)*INV_B/scale,0.,2.);
  }
  int add=int(clamp(w*amplitude*min(1.,.125*a)*scale*500000,0.,1640.));
  if(add){
   guide46[x][y]+=unsigned(add)<<19;
   touched.push_back({x,y});
  }
 }
}
static int oldP=''')
 s=sub(s,' if(w.freeAll){applyMove(s,m);return;}', ''' Move real46;
 if(guided46){
  real46=m;deltaBlock(s,real46);
 }
 if(w.freeAll){applyMove(s,guided46?real46:m);return;}''')
 s=sub(s,' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();\n}\nstatic bool chainStep(',''' s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=guided46?real46.dEi:m.dEi;s.syncGE();
}
static bool chainStep(''')
 s=sub(s,' if(shortlist)initQ(shortlist);',' if(shortlist){initQ(shortlist);memcpy(guide46,junction,sizeof junction);}')
 s=sub(s,'   if(soft&&dual.mode', '''   if(soft&&!(iters&32767))charge46(s,scale,frac);
   if(soft&&dual.mode''')
 s=sub(s,'  soft=false;','  if(guided46)charge46(s,scale,1.);\n  soft=false;')
 return s
if __name__=='__main__':write('field',counts(field(base())))
