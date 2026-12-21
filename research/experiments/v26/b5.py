exec(open('b3.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static double taxR,anchorR,arcPrice[505][505];static int schema;''')
pre(' nextK=atoi(envs("NK","36"));stepK=atoi(envs("SK","3"));', ''' taxR=atof(envs("TAX",".75"));anchorR=atof(envs("ANCH","1"));schema=atoi(envs("SC","0"));
 if(N>=50)for(int u=0;u<N;u++)for(int v=0;v<N;v++)
  arcPrice[u][v]=(1-taxR)*scal*.5+taxR*(res[u]+bid[v]);''')
rep('  double z=sv(x,y)*s.invQG-.002*rv(x,y);','  double z=sv(x,y)*s.invQG-.002*rv(x,y)-anchorR*arcPrice[x][y];')
rep('double q=closure?res[x]+bid[y]:scal*.55;', 'double q=closure?arcPrice[x][y]:scal*.55;')
cut('  for(int t=0;t<nextK&&span;++t){','   // Concavity', '''  int stride=span?max(1,nextK/(2*span)):0;
  for(int r=0;r<span;r++){
   int z=(schema&1)?(r%2?limit+r/2:r/2):r;
   if((schema&1)&&(limit!=n))z=r;
   int i=g,j=g;
   if(z<limit)j=s.pos[PREF[u*24+z]&65535];
   else i=s.pos[invQ[v][z-limit]]+1;
   if(j==i||j==i-1)continue;
   int a=min(i,j),b=max(i,j);
   int i1=s.p[i-1],j2=s.p[j],j1=i<N?s.p[i]:N,i2=j?s.p[j-1]:N;
   ll P=s.PP[j]-s.PP[i],O0=s.PO[j]-s.PO[i];
   uint32_t e0=junction[i1][j2],e1=junction[i1][j1]+junction[i2][j2];
   for(int t=0;t<2*stride;t++){
    bool side=t&1;int len=1+t/2;
    int k=side?j+len:i-len;
    if(i>j?(k<=j||k>=i):(k<0||k>N))continue;
    int i3=k?s.p[k-1]:N,j3=k<N?s.p[k]:N;
    uint32_t A=e0+junction[i2][j3]+junction[i3][j1],Z=e1+junction[i3][j3];
    Move h;
    h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
    h.dC=(s.PO[k]-s.PO[i])*P-(s.PP[k]-s.PP[i])*O0;
    h.a=min(a,k);h.c=max(b,k)-1;h.b=i+j+k-h.a-h.c-1;
    if(h.a==m.a&&h.c==m.c&&h.b==cuts[1])continue;
''')
rep('  if(more.b&&chainStep','  }\n  if(more.b&&chainStep')
put("lab.cpp")
