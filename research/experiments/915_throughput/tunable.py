#!/usr/bin/env python3
"""crowd.cpp -> tune.cpp : every hand-set constant becomes a named runtime setting (env TUNE="a=1,b=2").
PARAMS holds name -> (default, low, high, is_int). Defaults reproduce crowd.cpp exactly."""
import re,sys,json
P={}
def D(n,d,lo,hi,i=0):P[n]=(d,lo,hi,i)
# --- schedule and temperature
D('curve',.11,-.25,.45);D('stopsoft',.982,.972,.99);D('CH',.059,.035,.1);D('fade',.058,.04,.084)
D('factor',1.82,1.35,2.45);D('initprice',.35,.2,.6);D('pEnd',.747,.6,.88)
D('live',.874,.78,.95);D('kept',1.4,1.1,1.8);D('rho',.27,.18,.4);D('lambda',.05,.033,.075)
D('tz',.38,.28,.52);D('tend',.055,.041,.074);D('amin',-1.8,-2.4,-1.3);D('amax',1.,.6,1.5)
D('sens',.92,.6,1.3);D('goalTune',1.1,.95,1.27);D('startLag',.28,.2,.38);D('tau',15,10,22,1)
D('flow',.5625,.3,.9);D('fdet',.07,.045,.11)
# --- windows
D('pr0',.075,.045,.125);D('pr1',2.,1.2,3.3);D('cgain',.1,.06,.17);D('wup',2,1,3,1);D('wmax',20,12,32,1)
# --- move mix
D('mode',1,0,2,1);D('bw',4,3,6,1);D('bbias',6,3,10,1);D('scan',2,1,3,1);D('term',.6,.35,1.)
D('gmask',255,127,511,1);D('therm',1.18,.9,1.55);D('baseNoise',1.,.75,1.3);D('lenG',7,5,10,1);D('keepG',5,3,8,1)
D('chA',10,8,12,1);D('chB',11,9,13,1);D('liftR',7,4,11,1);D('maxBlock',4,3,6,1);D('extendC',6,3,10,1);D('multiK',4,2,6,1)
D('rare',13,11,15,1);D('activeP',4,2,6,1);D('oldA',2,1,3,1);D('oldB',4,3,5,1);D('GAP',6,4,9,1);D('coalP',6,5,7,1)
D('conf',1.5,.75,3.);D('prior',.06,.03,.12);D('rent',.05,.025,.1);D('badf',.1,.065,.15)
D('q3',0,0,3,1);D('f3',0,0,3,1)
# --- chains
D('layers',12,9,16,1);D('recovery',1.63,1.3,2.05);D('nextK',30,22,40,1);D('stepK',5,4,6,1)
D('weightR',.82,.62,1.08);D('limitR',.34,.2,.55);D('pruneR',.7,.5,1.)
D('grantW',.76,.5,1.1);D('gateW',1.,.75,1.3);D('radiusW',1.5,1.1,2.1);D('freq',8,4,12,1)
D('caution',.3,.18,.5);D('timeoutR',3,2,5,1);D('lose',2.52,2.05,3.1);D('ramp',1.875,1.3,2.7)
D('extra',8,4,14,1);D('memoT',1024,512,2048,1);D('memoR',.024,.01,.055);D('tide',32,16,64,1)
D('fgate',1.78,1.35,2.3);D('frate',.72,.58,.9);D('foff',.45,.25,.65);D('l3',0,0,2,1)
# --- prices and lists
D('blend',.253,.15,.42);D('alive',1.29,.8,2.);D('valuePrice',1.16,.8,1.65);D('drop',2.4,1.6,3.6)
D('alpha',.72,.55,.9);D('bPrice',.55,.38,.75);D('gammaX',.48,.33,.65);D('toll',.15,.09,.25)
D('mloc',.47,.3,.72);D('mdis',.65,.4,1.05);D('mcost',.72,.48,1.08);D('mtax',.075,.04,.14)
D('pstep',.05,.028,.09);D('pblend',.92,.75,1.);D('pdamp',.1,.05,.2);D('pmask',4095,2047,8191,1)
# --- archive, reflections, merges
D('refl',.385,.31,.46);D('rstep',.25,.2,.31);D('nm',.625,.54,.71);D('nmstep',.085,.055,.13)
D('amA',32767,16383,65535,1);D('amB',131071,65535,262143,1);D('sim',.9,.84,.95);D('cwmask',8191,4095,16383,1)
D('cq',58,46,70,1);D('cbrk',16,9,28,1);D('clen',16,10,26,1)
# --- relief, circuits, pivots, arches
D('rstr',.855,.55,1.3);D('rhur',.035,.018,.07);D('rlim',.7,.45,1.1);D('rbas',.22,.13,.38);D('adjstep',.052,.032,.085)
D('cmask',16383,8191,32767,1);D('cheat',1.78,1.3,2.4);D('crounds',1024,512,2048,1);D('cspan',20,13,31,1)
D('pivmask',2047,1023,4095,1);D('pheat',.35,.2,.6);D('archN',8,4,14,1);D('aheat',1.3,.95,1.8)
# --- end game
D('cutA',.91,.87,.945);D('cutB',.82,.76,.88)
D('bwid',244,160,370,1);D('bdeg',15,11,20,1);D('bspan',112,80,126,1);D('fee',.188,.11,.32);D('noise',.044,.025,.08)
D('alpha0',.24,.12,.42);D('disp',.12,.07,.2);D('wobble',.1,.05,.2);D('mix',1.37,.8,2.3);D('bchance',.81,.66,.94);D('breadth',1.04,.7,1.5);D('wide',1.4,1.,1.95)

EXTRA=dict(e1=(0.,-1.,1.,0),e2=(0.,-1.,1.,0),e3=(0.,-1.,1.,0),e4=(0.,-1.,1.,0),e5=(0.,-1.,1.,0),e6=(0.,-1.,1.,0),e7=(0.,-1.,1.,0),e8=(0.,-1.,1.,0),e9=(0.,-1.,1.,0),e10=(0.,-1.,1.,0),q1=(0.,-.12,.12,0),q2=(0.,-.1,.1,0),q3p=(0.,-.08,.08,0),q4=(0.,-.06,.06,0),q5=(0.,-.05,.05,0),w1=(0.,-.4,.4,0),w2=(0.,-.4,.4,0),w3=(0.,-.4,.4,0),w4=(0.,-.4,.4,0),w5=(0.,-.4,.4,0),each=(2,0,3,1),rep=(2,0,2,1),h1=(0.,-.35,.35,0),h2=(0.,-.35,.35,0),h3=(0.,-.35,.35,0),h4=(0.,-.35,.35,0),h5=(0.,-.35,.35,0),lapm=(0,0,0,1),lapk=(.7,.4,1.,0),lapa=(.1,0,.3,0),lapb=(.9,.8,.97,0),lapn=(160,80,250,1),lapl=(70,40,100,1),lam=(0.,-.1,.1,0),lf2=(.6,.5,.7,0),lf3=(.8,.7,.9,0))
CLUSTER=r'''
// Exchange many non-adjacent pieces of equal length at once. The slots are
// refilled by an optimal assignment under noise of the current temperature.
struct Cluster{
 static constexpr int MX=250;
 double a[MX][MX],U[MX+1],V[MX+1],mn[MX+1];int P[MX+1],way[MX+1],to[MX],st[MX];char us[MX+1];
 long calls=0,moved=0,rej=0,pieces=0,prec=0;
 void lap(int m){
  // maximise. rows are inserted in order, starting from column minima as prices
  fill_n(U,m+1,0.);fill_n(P,m+1,0);V[0]=0;
  for(int j=1;j<=m;j++){double z=-1e18;for(int i=0;i<m;i++)z=max(z,a[i][j-1]);V[j]=-z;}
  // greedy start on tight columns
  static int row[MX+1];fill_n(row,m+1,0);
  for(int i=1;i<=m;i++){double z=1e18;int b=0;const double*r=a[i-1];for(int j=1;j<=m;j++){double c=-r[j-1]-V[j];if(c<z)z=c,b=j;}U[i]=z;if(!P[b])P[b]=i,row[i]=b;}
  for(int i=1;i<=m;i++)if(!row[i]){
   P[0]=i;int j0=0;fill_n(mn,m+1,1e18);fill_n(us,m+1,0);
   do{us[j0]=1;int i0=P[j0],j1=0;double d=1e18;const double*r=a[i0-1];double u=U[i0];
    for(int j=1;j<=m;j++){double c=-r[j-1]-u-V[j];bool q=!us[j]&&c<mn[j];mn[j]=q?c:mn[j];way[j]=q?j0:way[j];}
    for(int j=1;j<=m;j++)if(!us[j]&&mn[j]<d)d=mn[j],j1=j;
    for(int j=0;j<=m;j++)if(us[j])U[P[j]]+=d,V[j]-=d;else mn[j]-=d;j0=j1;}while(P[j0]);
   do{int j1=way[j0];P[j0]=P[j1];j0=j1;}while(j0);
  }
  for(int j=1;j<=m;j++)to[P[j]-1]=j-1;
 }
 int run(State&s,WindowPenalty&w,RNG&r,double T,double price,double pressure,int cap){
  int L=r.range(100)<K_lapl?1:2+r.range(3),m=0;cap=min(cap,MX);
  double step=max(0.,double(N-2)/cap-(L+1));
  for(double x=1+r.range(L+2);x+L<N&&m<cap;x+=L+1+step*2*r.uni())st[m++]=int(x);
  if(m<4)return 0;
  ++calls;const double sl=s.invQG*.001;
  auto link=[&](int u,int v){uint32_t h=junction[u][v];return (h&524287)*sl-(h>>19)*.000002;};
  static int item[MX],last[MX];
  for(int i=0;i<m;i++)item[i]=s.p[st[i]],last[i]=s.p[st[i]+L-1];
  unsigned seed=r.next();
  for(int i=0;i<m;i++){
   int x=st[i],l=0,h=N;double o=double(s.PO[x+L]-s.PO[x])*price*INV_B,q=double(s.PP[x+L]-s.PP[x])*price*INV_B;
   for(int z=0;z<L;z++){int y=s.p[x+z];for(int u:pred[y])if(s.pos[u]<x)l=max(l,s.pos[u]+1);for(int u:succ[y])if(s.pos[u]>=x+L)h=min(h,s.pos[u]-L);}
   double*z=a[i];const double base0=q*s.PO[x]-o*s.PP[x],base1=q*s.PO[x+L]-o*s.PP[x+L];
   for(int j=0;j<m;j++){
    int y=st[j];if(i!=j&&(y<l||y>h)){z[j]=-1.;continue;}
    double f=link(s.p[y-1],item[i])+link(last[i],s.p[y+L]);
    if(y<x)f-=q*s.PO[y]-o*s.PP[y]-base0;else if(y>x)f-=q*s.PO[y+L]-o*s.PP[y+L]-base1;
    z[j]=f+T*shock[(seed+i*40503u+j*30011u)&65535];
   }
   for(int t=0;t<L;t++){int y=s.p[x+t],k=w.multiplier[y];for(int j=0;j<m;j++)z[j]-=pressure*k*w.distance(y,st[j]+t);}
  }
  lap(m);
  static char seen[MX];fill_n(seen,m,0);static int old[505],cyc[MX];int res=0;
  for(int i=0;i<m;i++)if(!seen[i]){
   int n=0,A=N,C=0;double noise=0;
   for(int x=i;!seen[x];x=to[x])seen[x]=1,cyc[n++]=x;
   if(n<2)continue;
   int was=0,now=0;ll money=0;int dG=0,dE=0;
   for(int t=0;t<n;t++){int x=st[cyc[t]];A=min(A,x);C=max(C,x+L-1);
    noise+=shock[(seed+cyc[t]*40503u+to[cyc[t]]*30011u)&65535]-shock[(seed+cyc[t]*40503u+cyc[t]*30011u)&65535];}
   copy(s.p.begin()+A,s.p.begin()+C+1,old);
   auto arcs=[&](int g){for(int t=0;t<n;t++){int x=st[cyc[t]];uint32_t h1=junction[s.p[x-1]][s.p[x]],h2=junction[s.p[x+L-1]][s.p[x+L]];dG+=g*(int(h1&524287)+int(h2&524287));dE+=g*(int(h1>>19)+int(h2>>19));}};
   arcs(-1);
   for(int k=A;k<=C;k++)money-=PIN[s.p[k]]*s.PO[k];
   for(int t=0;t<n;t++){int x=st[cyc[t]],y=st[to[cyc[t]]];for(int z=0;z<L;z++)was+=w.multiplier[old[x-A+z]]*w.distance(old[x-A+z],x+z),now+=w.multiplier[old[x-A+z]]*w.distance(old[x-A+z],y+z),s.p[y+z]=old[x-A+z];}
   arcs(1);
   ll c=s.PO[A];for(int k=A;k<=C;k++){money+=PIN[s.p[k]]*c;c+=O[s.p[k]];s.pos[s.p[k]]=k;}
   bool ok=s.cost+money<=B;
   if(ok)for(int t=0;t<n&&ok;t++){int y=st[to[cyc[t]]];for(int z=0;z<L&&ok;z++){int v=s.p[y+z];for(int u:pred[v])if(s.pos[u]>y+z){ok=false;break;}if(ok)for(int u:succ[v])if(s.pos[u]<y+z){ok=false;break;}}}
   if(!ok)++prec;
   double d=dlogqFast(s.G,s.invQG,dG*.001)-price*double(money)*INV_B-dE*2e-6-pressure*(now-was)+T*noise;
   if(ok&&d>0){s.rebuild(A,C);s.cost+=money;s.Gi+=dG;s.Ei+=dE;s.syncGE();w.total+=now-was;++moved;pieces+=n;res+=n;}
   else{copy(old,old+C-A+1,s.p.begin()+A);for(int k=A;k<=C;k++)s.pos[s.p[k]]=k;++rej;}
  }
  if(res){w.init(s);w.prefix[0]=0;for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];w.total=w.prefix[N];tide.record(s);if(!w.total)offerBest(s);}
  return res;
 }
} cluster;
'''
def build(src,skip=()):
    s=open(src).read()
    def r(a,b,c=1):
        nonlocal s
        k=s.count(a)
        if k!=c: raise SystemExit(f'expected {c} found {k}: {a[:80]!r}')
        s=s.replace(a,b)
    r('const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=.058;','const double curve=K_curve,cooldown=1,stopsoft=K_stopsoft,CH=K_CH,fade=K_fade;')
    r('const int mode=1,width=4,bias=6;','const int mode=K_mode,width=K_bw,bias=K_bbias;')
    r('const double factor=1.82,initprice=.35,pEnd=0.747;','const double factor=K_factor,initprice=K_initprice,pEnd=K_pEnd;')
    r(' scan=2;term=.6;',' scan=K_scan;term=K_term;')
    r('const double live=0.874,kept=1.4,rho=.27,lambda=.05;','const double live=K_live,kept=K_kept,rho=K_rho,lambda=K_lambda;')
    r('int chance=8;const int GRate=256;','int chance=8;')
    r('if(shortlist&&iters%GRate==0){','if(shortlist&&!(iters&K_gmask)){')
    r('therm=1.18;baseNoise=1;lenG=7;keepG=5;','therm=K_therm;baseNoise=K_baseNoise;lenG=K_lenG;keepG=K_keepG;')
    r('weightR=.82;limitR=.34;pruneR=.7;','weightR=K_weightR;limitR=K_limitR;pruneR=K_pruneR;')
    r('layers=12;recovery=1.63;','layers=K_layers;recovery=K_recovery;')
    r('layers=frac<.44?12:12;','')
    r('nextK=30;stepK=5;','nextK=K_nextK;stepK=K_stepK;')
    r('const double grantW=0.76,gateW=1,radiusW=1.5;','const double grantW=K_grantW,gateW=K_gateW,radiusW=K_radiusW;')
    r('const int freq=8;','const int freq=K_freq;')
    r('caution=.30;timeoutR=3;','caution=K_caution;timeoutR=K_timeoutR;')
    r('const double lose=2.52;','const double lose=K_lose;')
    r('ramp=lose*1.875,','ramp=lose*K_ramp,')
    r('const int liftR=7;','const int liftR=K_liftR;')
    r('maxBlock=4;extendC=6;','maxBlock=K_maxBlock;extendC=K_extendC;')
    r('multiK=4;nShift=GAP;','multiK=K_multiK;nShift=K_GAP;')
    r('rare=13;activeP=4;oldP=2;GAP=6;coalP=6;','rare=K_rare;activeP=K_activeP;oldP=K_oldA;GAP=K_GAP;coalP=K_coalP;')
    r('oldP=3+(frac<.45?-1:1)*1;','oldP=frac<.45?K_oldA:K_oldB;')
    r('conf=1.5;prior=.06;','conf=K_conf;prior=K_prior;')
    r(' rent=.05;',' rent=K_rent;')
    r('scale*(mainPass?0.38:0.135)','scale*(mainPass?K_tz:0.135)')
    r('double Tend=adapt?scale*0.055:','double Tend=adapt?scale*K_tend:')
    r('chance=frac<.42?10:11;','chance=frac<.42?K_chA:K_chB;')
    r('double reflect=.385;','double reflect=K_refl;');r('reflect+=.25;','reflect+=K_rstep;')
    r('adjustAt=frac+.052;','adjustAt=frac+K_adjstep;')
    r('!(iters&(circuit.plan&8192?4095:circuit.plan&16384?32767:16383))','!(iters&K_cmask)')
    r('if(soft&&frac>=archStart&&!(iters&(archEvery-1)))','if(soft&&frac>=archStart)')
    r('for(int j=0;j<max(1,256/archEvery);j++)','for(int j=0;j<K_archN;j++)')
    r('constexpr double archStart=.29,archHeat=1.3;','constexpr double archStart=.29;static const double archHeat=K_aheat;')
    r('!(iters&(dual.every-1))','!(iters&K_pivmask)')
    r('double heat=.35,start=.28;','double heat=K_pheat,start=.28;')
    r('double nextMerge=.625;','double nextMerge=K_nm;');r('nextMerge+=.085;','nextMerge+=K_nmstep;')
    r('if(!(iters&4095))purse.sample(s);','if(!(iters&K_pmask))purse.sample(s);')
    r('if((iters&8191)==0)updateCoalitions(s,rng);','if((iters&K_cwmask)==0)updateCoalitions(s,rng);')
    r('(iters&(chronicle.active?32767:131071))==0','(iters&(chronicle.active?K_amA:K_amB))==0')
    r('pressure=scale*.075*.25*control*pow(2.0/.075,u*u);','pressure=scale*K_pr0*.25*control*pow(K_pr1/K_pr0,u*u);')
    r('exp(.10*(CH*.18-feasibleSamples/32.0))','exp(K_cgain*(CH*.18-feasibleSamples/32.0))')
    r('constexpr double sens=.92,goalTune=1.1,startLag=.28;','const double sens=K_sens,goalTune=K_goalTune,startLag=K_startLag;')
    r('constexpr int tau=15;','const int tau=K_tau;')
    r('adj=clamp(adj+step,-1.8,1.0);','adj=clamp(adj+step,K_amin,K_amax);')
    r('w=clamp(w+(D[k]?2:-1),4,20);','w=clamp(w+(D[k]?K_wup:-1),4,K_wmax);')
    r('retried=false,extraSteps=8;','retried=false,extraSteps=K_extra;')
    r('tide.at-cell.when<1024&&room<=cell.room+.024*scal','tide.at-cell.when<K_memoT&&room<=cell.room+K_memoR*scal')
    r('s.Ei+m.dEi)]<=32;','s.Ei+m.dEi)]<=K_tide;')
    r('else base+=.22*(h-base);','else base+=K_rbas*(h-base);')
    r('double h=loss[x]+.035*unit;','double h=loss[x]+K_rhur*unit;')
    r('  strength=.855;','  strength=K_rstr;');r('limit=.70*unit;','limit=K_rlim*unit;')
    r('static const double blend=0.253,alive=1.29,valuePrice=1.16;','static const double blend=K_blend,alive=K_alive,valuePrice=K_valuePrice;')
    r('static const double drop=2.4;','static const double drop=K_drop;')
    r('alpha=.72;bPrice=.55;gammaX=.48;','alpha=K_alpha;bPrice=K_bPrice;gammaX=K_gammaX;')
    r('toll=.15;slotPrices();','toll=K_toll;slotPrices();')
    r('const double local=.47,dis=.65,cost=.72;','const double local=K_mloc,dis=K_mdis,cost=K_mcost;')
    r('-.075*tax[u][v]-local*','-K_mtax*tax[u][v]-local*')
    r('double t=(plan&128?.95:plan&256?2.85:1.78)/invT;','double t=K_cheat/invT;')
    r('int rounds=plan&16?256:plan&64?4096:1024;','int rounds=K_crounds;')
    r('int span=min(N,plan&1?8:plan&2?55:20);','int span=min(N,K_cspan);')
    r('double step=.05;','double step=K_pstep;');r('double blend=.92;','double blend=K_pblend;');r('double damp=.1;','double damp=K_pdamp;')
    r('if(raw+coin<bump-1.78*scal)return false;','if(raw+coin<bump-K_fgate*scal)return false;')
    r('(accept-(.72*(.45+frac))*paid)','(accept-(K_frate*(K_foff+frac))*paid)')
    r('int qidx=((N-1)*58)/100;','int qidx=((N-1)*K_cq)/100;')
    r('i-start+1>=16||!rng.range(16)','i-start+1>=K_clen||!rng.range(K_cbrk)')
    r('BADN=max(1,min(n,N/10));','BADN=max(1,min(n,int(N*K_badf+1e-9)));')
    r('response=exp(0.5625*movement);','response=exp(K_flow*movement);');r('&&detect<0.07','&&detect<K_fdet')
    r('slot=same*10>=N*9?close:worst;','slot=same+1e-9>=N*K_sim?close:worst;')
    r('M<3*N?.91:.82;','M<3*N?K_cutA:K_cutB;')
    r('int width=244,degree=15,span=112,cap=6;','int width=K_bwid,degree=K_bdeg,span=K_bspan,cap=6;')
    r('double fee=0.188,noise=.044,alpha0=.24,disp=.12;','double fee=K_fee,noise=K_noise,alpha0=K_alpha0,disp=K_disp;')
    r('double wobble=.1,mix=1.37,chance=0.81,grip=1;','double wobble=K_wobble,mix=K_mix,chance=K_bchance,grip=1;')
    r('double breadth=1.04,capRange=.6,wide=1.4;','double breadth=K_breadth,capRange=.6,wide=K_wide;')
    r('if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd)'+('' if 'lam' in skip else '-K_lam*clamp((K_lf3-frac)/(K_lf3-K_lf2),0.,1.)')+('' if 'path' in skip else '+pathPrice(frac)')+';')
    if 'lap' not in skip:
        r('static void anneal(State&s',CLUSTER+'static void anneal(State&s')
        r('   if(soft&&frac>=archStart)','   if(K_lapm&&soft&&frac>=K_lapa&&frac<K_lapb&&!(iters&K_lapm))accepted+=cluster.run(s,win,localChain,K_lapk/invT,price,pressure,K_lapn)>0;\n   if(soft&&frac>=archStart)')
    r('  constexpr int each=2;','  const int each=K_each;')
    r('  int n=2;\n \n  for(int v=0;v<n;v++){' if '  int n=2;\n \n  for(int v=0;v<n;v++){' in s else '  int n=2;\n\n  for(int v=0;v<n;v++){','  int n=K_rep;\n\n  for(int v=0;v<n;v++){')
    if 'knots' not in skip:
        r('*pow(decay,frac*(1+curve*(1-frac))*cooldown);','*pow(decay,frac*(1+curve*(1-frac))*cooldown)*(shortlist&&mainPass?knots(frac):1.);')
    if 'path' not in skip:
        r('pressure=scale*K_pr0*.25*control*pow(K_pr1/K_pr0,u*u);','pressure=scale*K_pr0*.25*control*pow(K_pr1/K_pr0,u*u)*pathPressure(frac);')
        r('static void anneal(State&s','static double curveAt(const double*h,double f){double x=clamp((f-.1)/.2,0.,3.9999);int i=int(x);x-=i;return h[i]*(1-x)+h[i+1]*x;}\nstatic double pathPrice(double f){const double h[5]={K_q1,K_q2,K_q3p,K_q4,K_q5};return curveAt(h,f)*clamp((.95-f)/.05,0.,1.);}\nstatic double pathPressure(double f){const double h[5]={K_w1,K_w2,K_w3,K_w4,K_w5};return exp(curveAt(h,f));}\nstatic void anneal(State&s')
    r('static void anneal(State&s','static double knots(double f){const double h[5]={K_h1,K_h2,K_h3,K_h4,K_h5};double x=clamp((f-.1)/.2,0.,3.9999);int i=int(x);x-=i;return exp(h[i]*(1-x)+h[i+1]*x);}\nstatic void anneal(State&s')
    if 'warp' not in skip:
        r('   double frac=(t-start)*invDur;fraction=frac;','   double frac=(t-start)*invDur;if(mainPass&&stageCut[10]>0)frac=stage(frac);fraction=frac;')
        r('static void anneal(State&s','static double stageCut[11];static void stages(){const double e[10]={K_e1,K_e2,K_e3,K_e4,K_e5,K_e6,K_e7,K_e8,K_e9,K_e10};double t=0;bool on=false;for(int i=0;i<10;i++){stageCut[i]=t;t+=exp2(e[i]);on|=e[i]!=0;}stageCut[10]=on?t:0;}\nstatic double stage(double u){u*=stageCut[10];int i=0;while(i<9&&u>=stageCut[i+1])i++;return .1*(i+min(1.,(u-stageCut[i])/(stageCut[i+1]-stageCut[i])));}\nstatic void anneal(State&s')
        r(' double start=elapsed(),invDur=1.0/max(1e-9,deadline-start);',' double start=elapsed(),invDur=1.0/max(1e-9,deadline-start);if(mainPass)stages();')
    if 'l3' not in skip:
        # --- new option l3: third cuts that create a second listed link
        r('''   for(int side=0;side<(t<0?1:2);side++){
    int k=t<0?options[~t].k:side?k1:k0;
    if(k==a||k==b)continue;''','''   int K3[14],n3=0;
   if(t<0)K3[n3++]=options[~t].k;
   else{
    K3[n3++]=k0;K3[n3++]=k1;
    if(K_l3&&gap==1){
     auto put=[&](int k){if(i>j?(k>a&&k<b):(k<a||k>b))if(k!=k0&&k!=k1)K3[n3++]=k;};
     if(xj<N)for(int q=0;q<K_l3&&q<PREFN[xj];q++)put(s.pos[PREF[xj*24+q]&65535]);
     if(yi<N)for(int q=0;q<K_l3&&q<nr[yi];q++)put(s.pos[invQ[yi][q]]+1);
    }
   }
   for(int side=0;side<n3;side++){
    int k=K3[side];
    if(k==a||k==b)continue;''')
    if 'q3' not in skip:
        # --- new option q3: the same idea for the first move in quick(); f3 for fan()
        r(''' int z=side?y+gap:x+1-gap;
 int a=m.a=left?''',''' int z=side?y+gap:x+1-gap;
 if(K_q3&&int(r>>59&15)<K_q3){
  // cuts i=x+1, j=y. Third cut k: follow p[j-1] or precede p[i].
  int i=x+1,xj=y?s.p[y-1]:N,yi=i<N?s.p[i]:N,k=-1;
  if(r>>58&1){if(xj<N&&PREFN[xj])k=s.pos[PREF[xj*24+((r>>4&255)*min(3,PREFN[xj])>>8)]&65535];}
  else if(yi<N&&nr[yi])k=s.pos[invQ[yi][(r>>4&255)*min(3,nr[yi])>>8]]+1;
  if(k<0||k==i||k==y)return false;
  if(left?(k>i&&k<y):(k<y||k>i))return false;
  int A=min({i,y,k}),C=max({i,y,k}),B=i+y+k-A-C;
  m.a=A;m.b=B;m.c=C-1;deltaBlock(s,m);return true;
 }
 int a=m.a=left?''')
    if 'f3' not in skip:
        r(' int k=side?min(mx,j+gap):max(mn,i-gap);',''' int k=side?min(mx,j+gap):max(mn,i-gap);
 if(K_f3&&int(a>>59&15)<K_f3){
  int q=-1;
  if(side){if(y<N&&PREFN[y])q=s.pos[PREF[y*24+((a>>4&255)*min(3,PREFN[y])>>8)]&65535];}
  else if(x<N&&nr[x])q=s.pos[invQ[x][(a>>4&255)*min(3,nr[x])>>8]]+1;
  if(q<mn||q>mx||q==i||q==j)return false;
  k=q;
 }''')
    decl='static double KN(const char*k,double d){const char*e=getenv("TUNE");size_t n=strlen(k);while(e&&*e){if(!strncmp(e,k,n)&&e[n]==\'=\')return atof(e+n+1);e=strchr(e,\',\');if(e)++e;}return d;}\n'
    for n,(d,lo,hi,i) in {**P,**EXTRA}.items(): decl+=f'static const {"int" if i else "double"} K_{n}=KN("{n}",{d});\n'
    j=s.index('using ll=long long;')+len('using ll=long long;')
    s=s[:j]+'\n'+decl+s[j:]
    # options that need later-declared tables
    s=s.replace('static int oldP=2,GAP=6,coalP=3;','extern int invQ[505][12],nr[505];\nstatic int oldP=2,GAP=6,coalP=3;')
    s=s.replace('static int invK,invQ[505][12],nr[505];','static int invK;int invQ[505][12],nr[505];')
    return s
if __name__=='__main__':
    if len(sys.argv)>2: open(sys.argv[2],'w').write(build(sys.argv[1]))
    else: print(len(P))
