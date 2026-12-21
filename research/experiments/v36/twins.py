cut('  for(int t=0;t<trials;t++){','   // Concavity bounds','''  int z0=0,len=1;
  for(int t=0;t<trials;t+=2){
   int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;
   int i=g,j=g;
   if(z<limit)j=s.pos[PREF[u*24+z]&65535];
   else i=s.pos[invQ[v][z-limit]]+1;
   int gap=len;
   if(++z0==span)z0=0,++len;
   if(i==j||i==j+1)continue;
   int a=min(i,j),b=max(i,j);
   int xi=s.p[i-1],yi=i==N?N:s.p[i],xj=j?s.p[j-1]:N,yj=s.p[j];
   uint32_t one=junction[xi][yj],two=junction[xi][yi]+junction[xj][yj];
   ll po=s.PO[i],pp=s.PP[i],O2=s.PO[j]-po,P2=s.PP[j]-pp;
   for(int side=0;side<2;side++){
    int k;
    if(i>j)k=side?min(b-1,a+gap):max(a+1,b-gap);
    else k=side?min(N,b+gap):max(0,a-gap);
    if(k==a||k==b)continue;
    Move h;
    int L=h.a=min(a,k),D=max(b,k),C=h.b=a+b+k-L-D;h.c=D-1;
    if(L==m.a&&D-1==m.c&&C==cuts[1])continue;
    int xk=k?s.p[k-1]:N,yk=k<N?s.p[k]:N;
    uint32_t A=one+junction[xj][yk]+junction[xk][yi],Z=two+junction[xk][yk];
    h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;
''')
rep('max({weak(i1,j2),weak(i2,j3),weak(i3,j1)})','max({weak(xi,yj),weak(xj,yk),weak(xk,yi)})')
rep('    int x=j1,y=i3;','    int x=s.p[L],y=s.p[D-1];')
rep('  if(more.b){','  }\n  if(more.b){')
