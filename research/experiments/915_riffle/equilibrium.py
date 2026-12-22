from build import *
s=(d/'crowd.cpp').read_text()
def make(strength,mode):
 return s.replace(' const double local=.47,dis=.65,cost=.72;', ''' // Estimate the shared landing site of both endpoints. Compute the
 // crossing bill against the live route at every candidate boundary.
 static float delta[505][506];
 for(int u=0;u<N;u++)for(int k=0;k<=N;k++){
  int i=s.pos[u],pos=k-(i<k);
  int debt=max({0,lower[u]-pos,pos-upper[u]});
  ll c=(s.PO[k]-s.PO[i])*PIN[u]-(s.PP[k]-s.PP[i])*O[u];
  delta[u][k]=clamp(c*INV_B,-2.*scal,3.*scal)+scal*min(2.,.27*debt);
 }
 const double local=.47,dis=.65,cost=.72;''').replace('  weight[u][v]=sv(u,v)*s.invQG-.002*rv(u,v)-.075*tax[u][v]-local*(fee+scal*.55*abs(i-j)/N);','''  double raw=sv(u,v)*s.invQG-.002*rv(u,v);
  if(raw>bid[v]+res[u]-1.3*scal){
   int a=min(i,j),b=max(i,j);
   double opt=1e5;
   for(int z=0;z<=6;z++){
    int k=a+((b-a)*z+3)/6;
    if(z==5)k=clamp((lower[u]+upper[v])/2,0,N);
    double q=delta[u][k]+delta[v][k];
    MODE
    opt=min(opt,q);
   }
   fee+=STRENGTH*(opt-fee);
  }
  weight[u][v]=raw-.075*tax[u][v]-local*(fee+scal*.55*abs(i-j)/N);'''.replace('MODE',mode).replace('STRENGTH',str(strength)))
gap='''if(k&&k<N&&k!=i&&k!=j&&k-1!=i&&k-1!=j){
     int left=s.p[k-1],right=s.p[k];
     auto e=[&](int a,int b){return sv(a,b)*s.invQG-.002*rv(a,b);};
     q+=.4*clamp(e(left,right)+bid[u]+res[v]-e(left,u)-e(v,right),-scal,scal);
    }'''
v={'land':make(.74,''),'harbor':make(.64,gap),'inlet':make(.32,gap)}
compile_cases(v,sys.argv[1:])
