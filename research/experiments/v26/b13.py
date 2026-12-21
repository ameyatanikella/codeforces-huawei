exec(open('b10.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static int releaseK,probeK,phaseK,freqR;static double widen;
static long triesR,yesR;''')
pre(' const int liftR=5;', ''' releaseK=atoi(envs("K","2"));probeK=atoi(envs("PROBE","20"));phaseK=atoi(envs("PH","3"));freqR=atoi(envs("FREQ","6"));widen=atof(envs("WID","1"));''')
rep(' if(!precedenceBlock(s,m))return false;\n int v=w.delta(s,m,old,no);',''' int loX=N,hiX=-1,loY=N,hiY=-1;
 if(!precedenceBlock(s,m)){
  if(!releaseK)return false;
  int L=m.b-m.a,R=m.c+1-m.b;
  auto see=[&](int i,int j){
   if(i<m.a||j>m.c)return;
   loX=min(loX,i+R);hiX=max(hiX,i+R);
   loY=min(loY,j-L);hiY=max(hiY,j-L);
  };
  if(L<R){for(int i=m.a;i<m.b;i++)for(int y:succ[s.p[i]])if(s.pos[y]>=m.b)see(i,s.pos[y]);}
  else for(int j=m.b;j<=m.c;j++)for(int x:pred[s.p[j]])if(s.pos[x]<m.b)see(s.pos[x],j);
  if(hiY<0||min(hiX-loX,hiY-loY)>=releaseK)return false;
 }
 int v=w.delta(s,m,old,no);''')
rep(' if(g>0){\n  int u=s.p[g-1]', ''' bool broken=hiX>=0;
 if(broken){g=cuts[1];triesR++;}
 if(g>0){
  int u=s.p[g-1]''')
cut('  for(int t=0;t<nextK&&span;++t){','   if(h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;', '''  for(int t=0;t<(broken?probeK:(span?nextK:0));++t){
   Move h;
   if(broken){
    bool left=t&1;int ax=(t/2)%releaseK,sel=t/(2*releaseK);
    int x=left?loY:hiX;
    int c=left?hiY+1+ax:loX-ax;
    if(c<=hiY||c>loX)continue;
    int d=left?hiX+1+sel:loY-sel;
    if(sel>=releaseK){
     int r=sel-releaseK;
     if(left){if(r>=nr[s.p[x]])continue;d=1+s.pos[invQ[s.p[x]][r]];}
     else{if(r>=PREFN[s.p[x]])continue;d=s.pos[PREF[s.p[x]*24+r]&65535];}
    }
    h.a=left?x:d;h.b=c;h.c=(left?d:x+1)-1;
    if(h.a>loY||h.c<hiX||h.a<0||h.c>=N)continue;
   }else{
    int z=(t>>1)%span;
    if(alternate&&limit==n)z=z/2+(z%2?limit:0);
    int i=g,j=g;
    if(z<limit)j=s.pos[PREF[u*24+z]&65535];
    else i=s.pos[invQ[v][z-limit]]+1;
    if(j==i||j==i-1)continue;
    bool side=t&1;int len=1+t/(2*span);
    int a=min(i,j),b=max(i,j),k;
    if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
    else k=side?min(N,b+len):max(0,a-len);
    if(k==a||k==b)continue;
    h.a=min(a,k);h.c=max(b,k)-1;h.b=a+b+k-h.a-h.c-1;
   }
''')
rep('if(gain>0){applyMove(s,h);','if(gain>0){yesR+=broken;applyMove(s,h);')
rep('    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){','''    if(!m.type&&(phaseK&1)&&int(rng.s>>38&15)<freqR){
     prevDepth=fraction>=origin?layers:0;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){++accepted;if(!win.total)offerBest(s);continue;}
    }
    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){''')
rep('     prevDepth=fraction>=origin?layers:0;\n     if(chainStep(s,win,m,d+coin,price,pressure,fraction>=origin?layers:0)){','''     prevDepth=fraction>=origin?layers:0;
     if(!(phaseK&2)&&!precedenceBlock(s,m))return;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){''')
rep('"%ld/%ld",accepted,iters','"%ld/%ld/%ld/%ld",triesR,yesR,accepted,iters')
s=s.replace('"ALT","0"','"ALT","1"').replace('"DP","5"','"DP","7"').replace('"WR",".76"','"WR",".9"')
put("lab.cpp")
