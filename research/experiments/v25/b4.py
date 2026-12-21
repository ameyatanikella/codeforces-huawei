exec(open('base.py').read())
pre('static int nextK,stepK;', '''static int rim,skip,spanD,selK;
static long trial,npass,nnew;''')
pre(' nextK=48;stepK=4;', ''' rim=atoi(envs("RIM","4"));skip=atoi(envs("SKIP","0"));spanD=atoi(envs("SPAN","20"));selK=atoi(envs("SEL","0"));''')
rep(' nextK=48;stepK=4;',' nextK=atoi(envs("NK","48"));stepK=atoi(envs("SK","4"));')
rep(' invK=4;',' invK=stepK;')
rep('const double lose=2.8;', 'const double lose=atof(envs("X","2.8"));')
rep('const double ramp=2,pivot=.15;', 'const double ramp=atof(envs("RAMP","2")),pivot=atof(envs("WHEN",".15"));')
cut('  for(int t=0;t<nextK&&span;++t){','   if(k==a||k==b)continue;', '''  ++trial;
  int pairs=min(PREFN[u],rim),back=min(nr[v],rim);
  for(int t=-pairs*back;t<nextK&&span;++t){
   int i=g,j=g,k=0;
   if(t<0){
    int r=-t-1;
    int a=s.pos[PREF[u*24+(r%pairs)]&65535],b=s.pos[invQ[v][r/pairs]]+1;
    if((b-a>spanD&&g-a>spanD&&b-g>spanD)||a==b||a==g||b==g)continue;
    if(a<g&&b>g)continue;
    if(a<b){
     if(b-a>spanD&&min(abs(g-a),abs(g-b))>spanD)continue;
     if(skip&&b-a<=skip)continue;
     i=min(a,b);j=max(a,b);k=g;
    }else{
     if(selK&&a-b>spanD)continue;
     if(g<=b||g>=a)continue;
     i=b;j=a;k=g;
    }
   }else{
    int z=(t>>1)%span;
    if(z<limit)j=s.pos[PREF[u*24+z]&65535];
    else i=s.pos[invQ[v][z-limit]]+1;
    if(j==i||j==i-1)continue;
    bool side=t&1;int len=1+t/(2*span);
    int a=min(i,j),b=max(i,j);
    if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);
    else k=side?min(N,b+len):max(0,a-len);
   }
   int a=min(i,j),b=max(i,j);
''')
rep('   applyMove(s,h);w.update(s,h,p);return true;', '   npass++;nnew+=t<0;applyMove(s,h);w.update(s,h,p);return true;')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld/%ld/%ld/%ld",nnew,npass,trial,accepted,iters);''')
put("lab.cpp")
