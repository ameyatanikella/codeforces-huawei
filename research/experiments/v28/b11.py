exec(open("b7.py").read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static int keepWidth,outerK,innerK,outerLen;
static double spare;''')
pre(' const double lose=2.4;', ''' outerK=atoi(envs("AK","4"));innerK=atoi(envs("BK","2"));outerLen=atoi(envs("LEN","2"));keepWidth=atoi(envs("KEEP","20"));spare=atof(envs("SP",".5"));''')
rep('  int trials=span?nextK:0;','''  int outer=depth==prevDepth?outerK:innerK;
  int trials=span?keepWidth:0;
  int rank=-1,len=1,idx=-1,offset=1;
  int finish=trials+2*outer*outerLen;''')
cut('  for(int t=0;t<trials;t++){','   if(h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;', '''  for(int t=0;t<finish;t++){
   Move h;
   if(t<trials){
    // Two orientations share their fixed pair of cuts.
    if(!(t&1)&&++rank==span)rank=0,len++;
    int z=limit==n?rank/2+(rank%2?limit:0):rank;
    int i=g,j=g;
    if(z<limit)j=s.pos[PREF[u*24+z]&65535];
    else i=s.pos[invQ[v][z-limit]]+1;
    if(i==j||j==i-1)continue;
    if(i<j){
     if(t&1){if(j==N)continue;h.a=i;h.b=j;h.c=min(N,j+len)-1;}
     else {if(i==0)continue;h.a=max(0,i-len);h.b=i;h.c=j-1;}
    }else{
     h.a=j;h.c=i-1;h.b=t&1?min(i-1,j+len):max(j+1,i-len);
    }
   }else{
    if(!((t-trials)&1)&&++idx==outer)idx=0,offset++;
    int a=g,b=g,k;
    if((t-trials)&1){
     b+=offset;if(b>=N)continue;
     int x=s.p[b-1];if(idx>=PREFN[x])continue;
     k=s.pos[PREF[x*24+idx]&65535];
    }else{
     a-=offset;if(a<=0)continue;
     int x=s.p[a];if(idx>=nr[x])continue;
     k=1+s.pos[invQ[x][idx]];
    }
    if(a<=k&&k<=b)continue;
    h.a=min(a,k);h.c=max(k,b)-1;h.b=k<a?a:b;
   }
''')
rep('  double bound=depth?-extension-limitR*scal:0.;','  double bound=depth?-extension-(depth==prevDepth?limitR:spare)*scal:0.;')
rep('static int nextK,stepK;', 'static int stepK;')
rep(' nextK=30;stepK=5;', ' stepK=5;')
put("lab.cpp")
