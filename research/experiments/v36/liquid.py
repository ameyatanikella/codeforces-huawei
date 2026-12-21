exec(open('slim.py').read())
add('static void offerBest','static bool puddle=false;')
rep(' if(s.cost>B)return;\n double f=s.F();',' if(puddle||s.cost>B)return;\n double f=s.F();')
# Save strongest surrogate states and independently rescore at end of modified stage.
add(' for(;;iters++){', ''' const double fade=atof(envs("FADE",".48")),cap=atof(envs("SOFT",".45")),ratio0=atof(envs("ELASTIC",".72"));
 const int levels=atoi(envs("LEVELS","4")),form=atoi(envs("FORM","0"));
 const double taxes=atof(envs("TAX","0")),blend=atof(envs("BLEND","0"));
 vector<uint32_t> original;
 double oldQ=s.invQG;
 int offset=-1;
 State solid;double hiF=-1e30;
 auto soften=[&](int ix){
  if(!ix){original=SR;oldQ=(s.invQG+1./QG_EST)*.5;}
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   int at=u*N+v;uint32_t e=original[at];int g=e&131071,r=e>>17;
   if(ix<levels){
    double base=g*.001*oldQ-r*2e-6;
    double regret=(1.-blend)*(res[u]+bid[v])+blend*(75.*oldQ-.0002)-base;
    double room=scale*cap+min(scale*.65,taxes*tax[u][v]);
    double slack=0;
    if(form==0)slack=max(0.,regret-room);
    if(form==1)slack=max(0.,regret-room)/(1.+max(0.,regret-room)/scale);
    if(form==2)slack=max(0.,regret)-min(max(0.,regret),room)*.5;
    if(form==3)slack=min(max(0.,-regret-.12*scale),scale*.5);
    if(form==4)slack=max(0.,regret-room)-max(0.,regret-room-scale*.45);
    double p=slack*ratio0*(1.-ix*1./levels);
    int a=min(r,int(p*500000.));r-=a;p-=a*2.e-6;
    g=min(130999,g+int(.5+p*1000./oldQ));
   }
   SR[at]=g+(r<<17);junction[u][v]=g+(r<<19);
  }
  puddle=ix<levels;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
  if(!puddle&&!solid.p.empty()){solid.init(solid.p);offerBest(solid);}
 };''')
add('   if(N>=20&&(iters&16383)==0){','''   if(mainPass&&shortlist&&offset<levels&&fade>0){
    int ix=min(levels,int(levels*frac/fade));
    if(ix>offset)soften(offset=ix);
    if(puddle&&!win.total&&s.cost<=B&&s.F()>hiF){hiF=s.F();solid=s;}
   }''')
rep(' closeWindows();\n offerBest(s);',' if(puddle)soften(levels);\n closeWindows();\n offerBest(s);')
