from pathlib import Path

base = Path('research/sources/former_names/solver_v27b.cpp').read_text()

# --- X1: 4x more global O(N) Gibbs heatBath (GRate=64) + cut weak braid/four in half (mode=1) + junction in heatBath ---
x1 = base
x1 = x1.replace('const int chance=4, GRate=256;', 'const int chance=4, GRate=64;', 1)
x1 = x1.replace('const int mode=2,width=4,bias=6;', 'const int mode=1,width=4,bias=6;', 1)
x1 = x1.replace('auto value=[&](int i,int j){uint32_t z=sr(i,j);return int(z&131071)*s.invQG*.001-int(z>>17)*2.e-6;};',
                'auto value=[&](int i,int j){if(i<0||j<0)return 0.0;uint32_t z=junction[i][j];return int(z&524287)*s.invQG*.001-int(z>>19)*2.e-6;};', 1)
Path('research/experiments/v32/v32_x1.cpp').write_text(x1)

# --- X2: Warm LK transition (smoothly re-warm T by +0.45 in log-T when layers=7 turns on at frac=0.62, then cool cleanly to Tend) ---
x2 = base
x2 = x2.replace(' long accepted=0,iters=0;', ' long accepted=0,iters=0;\n bool warmed=false;', 1)
old_inv = '   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));'
new_inv = '''   if(mainPass&&shortlist&&!warmed&&frac>=origin){
    warmed=true;
    adj=min(1.0,max(adj+0.45,0.15));
   }
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));'''
assert old_inv in x2
x2 = x2.replace(old_inv, new_inv, 1)
Path('research/experiments/v32/v32_x2.cpp').write_text(x2)

# --- X3: Earlier full LK engine (origin=0.40, startCredit=0.42, freq=10) + keep soft active when win.freeAll ---
x3 = base
x3 = x3.replace('layers=7;origin=.62;recovery=2.2;', 'layers=7;origin=.40;recovery=2.2;', 1)
x3 = x3.replace('const double grantW=1,startCredit=.63,gateW=1,radiusW=1.5;\n const int freq=8;',
                'const double grantW=1,startCredit=.42,gateW=1,radiusW=1.5;\n const int freq=10;', 1)
x3 = x3.replace('    if(u>=1.0)closeWindows();', '    if(u>=1.0&&!win.freeAll)closeWindows();', 1)
Path('research/experiments/v32/v32_x3.cpp').write_text(x3)

# --- X4: Exact O(N) 4-cut Gibbs swapBath (every 512 iters) + mode=1 ---
x4 = base
swap_fn = '''
static bool swapBath(const State&s,RNG&r,Move&m,double invT,double price,double pressure,double&carry){
 int len=(r.next()&3)?1:2;
 int a=(BADN&&r.range(4)==0)?(s.pos[BADA[r.range(BADN)]]):r.range(N-len+1);
 if(a+len>N)a=N-len;
 int b=a+len;
 int loX=0,hiX=N-len;
 for(int i=a;i<b;i++){
  int u=s.p[i];
  loX=max(loX,lo[u]-i+a);hiX=min(hiX,hi[u]-i+a);
  for(int v:pred[u])if(s.pos[v]<a)loX=max(loX,s.pos[v]+1);
  for(int v:succ[u])if(s.pos[v]>=b)hiX=min(hiX,s.pos[v]-len);
 }
 if(loX>hiX)return false;
 int x0=s.p[a],x1=s.p[b-1],xl=s.at(a-1),xr=s.at(b);
 auto val=[&](int u,int v){
  if(u<0||v<0||u>=N||v>=N)return 0.0;
  uint32_t z=junction[u][v];
  return int(z&524287)*s.invQG*.001-int(z>>19)*2.e-6;
 };
 double baseX=val(xl,x0)+val(x1,xr);
 unsigned mask=r.next()&65535;
 double T=therm/invT,ss=0;
 int bestC=-1;
 double best=T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8);
 double pB=price*INV_B;
 for(int c=loX;c<=hiX;c++){
  if(c>=a-len&&c<=b)continue;
  int d=c+len;
  bool ok=true;
  for(int t=0;t<len;t++){int u=s.p[c+t];if(a+t<lo[u]||a+t>hi[u]){ok=false;break;}}
  if(!ok)continue;
  int y0=s.p[c],y1=s.p[d-1],yl=s.at(c-1),yr=s.at(d);
  double dGR=(val(xl,y0)+val(y1,xr)+val(yl,x0)+val(x1,yr))-(baseX+val(yl,y0)+val(y1,yr));
  int A=a<c?a:c, B2=A+len, C=a<c?c:a, D=C+len;
  ll dC=(s.PO[D]-s.PO[B2])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B2])*(s.PO[C]-s.PO[A]);
  double z=dGR-pB*double(dC);
  double nx=shock[(mask+c)&65535]*T;
  if(z+nx>best)best=z+nx,bestC=c,ss=nx;
 }
 if(bestC<0)return false;
 int A=a<bestC?a:bestC, B2=A+len, C=a<bestC?bestC:a, D=C+len;
 m.type=2;m.a=A;m.b=B2;m.j=C;m.c=D-1;
 m.dC=(s.PO[D]-s.PO[B2])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B2])*(s.PO[C]-s.PO[A]);
 m.dGi=0;m.dEi=0;
 auto addE=[&](int u,int v,int sgn){
  if(u<0||v<0||u>=N||v>=N)return;
  uint32_t z=junction[u][v];m.dGi+=sgn*int(z&524287);m.dEi+=sgn*int(z>>19);
 };
 int xl2=s.at(A-1),xr2=s.at(B2),yl2=s.at(C-1),yr2=s.at(D);
 int u0=s.p[A],u1=s.p[B2-1],v0=s.p[C],v1=s.p[D-1];
 addE(xl2,v0,1);addE(v1,xr2,1);addE(yl2,u0,1);addE(u1,yr2,1);
 addE(xl2,u0,-1);addE(u1,xr2,-1);addE(yl2,v0,-1);addE(v1,yr2,-1);
 carry=max(0.,ss);return true;
}
'''
x4 = x4.replace('static int invK,invQ[505][12],nr[505];', swap_fn + 'static int invK,invQ[505][12],nr[505];', 1)
x4 = x4.replace('const int mode=2,width=4,bias=6;', 'const int mode=1,width=4,bias=6;', 1)
x4 = x4.replace(
    '  if(shortlist&&iters%GRate==0){\n   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;\n  }',
    '  if(shortlist&&iters%GRate==0){\n   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;\n  }else if(shortlist&&(iters&511)==128){\n   if(!swapBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;\n  }', 1
)
Path('research/experiments/v32/v32_x4.cpp').write_text(x4)
print("Built v32_x1, x2, x3, x4")
