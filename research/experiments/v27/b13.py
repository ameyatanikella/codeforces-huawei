exec(open('core.py').read())
pre('static void slotPrices(){','''static double blend,addR,addW;
static ll mass(ll O1,ll P1){
 static ll a[505],b[505];static int id[505];
 if(!b[N]){
  iota(id,id+N,0);
  sort(id,id+N,[](int i,int j){return O[i]*PIN[j]<O[j]*PIN[i];});
  for(int i=0;i<N;i++)a[i+1]=a[i]+O[id[i]],b[i+1]=b[i]+PIN[id[i]];
 }
 int l=0,r=N;
 while(l<r){int m=(l+r)/2;if(O[id[m]]*P1<O1*PIN[id[m]])l=m+1;else r=m;}
 return (2*b[l]-b[N])*O1+(a[N]-2*a[l])*P1;
}
''')
pre(' for(int u=0;u<N;u++)for(int v=0;v<N;v++){\n  int l=max(lowP', ''' ll H[505];
 for(int u=0;u<N;u++)H[u]=mass(O[u],PIN[u]);''')
rep('  tax[u][v]=INV_B*f(l);','''  ll regret=(H[u]+H[v]-mass(O[u]+O[v],PIN[u]+PIN[v]))/2+max(0LL,O[u]*PIN[v]-O[v]*PIN[u]);
  tax[u][v]=INV_B*(blend*regret+(1-blend)*f(l));''')
rep(' toll=.15;slotPrices();',''' blend=atof(envs("BETA","1"));addR=atof(envs("ARC",".14"));addW=atof(envs("TEMP","0"));
 toll=atof(envs("WT",".32"));slotPrices();''')
rep(' rent=.05;', ' rent=addR;')
rep(' return q-sv(x,y)*s.invQG+.002*rv(x,y);',' return q-sv(x,y)*s.invQG+.002*rv(x,y)+addW*min(.002,tax[x][y]);')
put("lab.cpp")
