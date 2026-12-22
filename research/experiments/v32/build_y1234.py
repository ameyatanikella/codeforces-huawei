from pathlib import Path

base = Path('research/sources/former_names/solver_v27b.cpp').read_text()

# Fast split-loop junction heatBath
old_hb_loop = ''' auto value=[&](int i,int j){uint32_t z=sr(i,j);return int(z&131071)*s.invQG*.001-int(z>>17)*2.e-6;};
 double alpha=price*INV_B*(s.PP[b]-s.PP[a]),beta0=price*INV_B*(s.PO[b]-s.PO[a]);
 double c0=value(l,x)+value(y,h)-value(l,h)-alpha*s.PO[a]+beta0*s.PP[a];
 unsigned mask=r.next()&65535;double T=therm/invT,ss=0;
 int pos=-1;double best=c0+T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8);
 for(int k=lo0;k<=hi0+len;k++){
  if((k>=a&&k<=b)||(k<a?k:k-len)<lo0||(k<a?k:k-len)>hi0)continue;
  int i=s.at(k-1),j=s.at(k);
  double z=value(i,x)+value(y,j)-value(i,j)-alpha*s.PO[k]+beta0*s.PP[k];
  double nx=shock[(mask+k)&65535]*T;
  if(z+nx>best)best=z+nx,pos=k,ss=nx;
 }'''

new_hb_loop = ''' const double sc=s.invQG*.001;
 auto value=[&](int i,int j){if(i<0||j<0)return 0.0;uint32_t z=junction[i][j];return int(z&524287)*sc-int(z>>19)*2.e-6;};
 double alpha=price*INV_B*(s.PP[b]-s.PP[a]),beta0=price*INV_B*(s.PO[b]-s.PO[a]);
 double c0=value(l,x)+value(y,h)-value(l,h)-alpha*s.PO[a]+beta0*s.PP[a];
 unsigned mask=r.next()&65535;double T=therm/invT,ss=0;
 int pos=-1;double best=c0+T*baseNoise*shock[r.next()&65535]-min(2.e-3,pressure*8);
 const int*__restrict pp=s.p.data();
 const ll*__restrict po=s.PO.data(),*__restrict pi=s.PP.data();
 auto scanRange=[&](int k0,int k1){
  for(int k=k0;k<=k1;k++){
   int i=k?pp[k-1]:N,j=k<N?pp[k]:N;
   uint32_t z1=junction[i][x],z2=junction[y][j],z3=junction[i][j];
   int dg=int((z1&524287)+(z2&524287))-int(z3&524287);
   int dr=int((z1>>19)+(z2>>19))-int(z3>>19);
   double z=dg*sc-dr*2.e-6-alpha*po[k]+beta0*pi[k];
   double nx=shock[(mask+k)&65535]*T;
   if(z+nx>best)best=z+nx,pos=k,ss=nx;
  }
 };
 if(lo0<a)scanRange(lo0,min(a-1,hi0));
 if(b+1<=hi0+len)scanRange(max(b+1,lo0+len),hi0+len);'''
assert old_hb_loop in base
fast_hb = base.replace(old_hb_loop, new_hb_loop, 1)

# Y1: GRate=64 + mode=1 + fast split-loop heatBath
y1 = fast_hb.replace('const int chance=4, GRate=256;', 'const int chance=4, GRate=64;', 1)\
            .replace('const int mode=2,width=4,bias=6;', 'const int mode=1,width=4,bias=6;', 1)
Path('research/experiments/v32/v32_y1.cpp').write_text(y1)

# Y2: Y1 + earlyLK (origin=0.40, startCredit=0.42, freq=10, keep soft when freeAll)
y2 = y1.replace('layers=7;origin=.62;recovery=2.2;', 'layers=7;origin=.40;recovery=2.2;', 1)\
       .replace('const double grantW=1,startCredit=.63,gateW=1,radiusW=1.5;\n const int freq=8;',
                'const double grantW=1,startCredit=.42,gateW=1,radiusW=1.5;\n const int freq=10;', 1)\
       .replace('    if(u>=1.0)closeWindows();', '    if(u>=1.0&&!win.freeAll)closeWindows();', 1)
Path('research/experiments/v32/v32_y2.cpp').write_text(y2)

# Y3: Y2 + swapBath every 512 iters
swap_fn = Path('research/experiments/v32/v32_x4.cpp').read_text()
i0 = swap_fn.index('\nstatic bool swapBath(')
i1 = swap_fn.index('static int invK,invQ[505][12],nr[505];')
swap_code = swap_fn[i0:i1]
y3 = y2.replace('static int invK,invQ[505][12],nr[505];', swap_code + 'static int invK,invQ[505][12],nr[505];', 1)\
       .replace(
           '  if(shortlist&&iters%GRate==0){\n   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;\n  }',
           '  if(shortlist&&iters%GRate==0){\n   if(!heatBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;\n  }else if(shortlist&&(iters&511)==32){\n   if(!swapBath(s,rng,m,invT,price,soft?pressure:0,carry))continue;\n  }', 1
       )
Path('research/experiments/v32/v32_y3.cpp').write_text(y3)

# Y4: GRate=32 + mode=1 + earlyLK (8x heatBath!)
y4 = y2.replace('const int chance=4, GRate=64;', 'const int chance=4, GRate=32;', 1)
Path('research/experiments/v32/v32_y4.cpp').write_text(y4)
print("Built v32_y1, y2, y3, y4")
