exec(open('b14.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static vector<int>assignment(const vector<double>&w,int n,double sign){','''static double dualU[505],dualV[505],rhoJ,addJ,rankJ;''')
rep(' return p;\n}\nstatic vector<int>cycleCoverPath', ''' for(int i=0;i<N;i++)dualU[i]=-u[i+1],dualV[i]=-v[i+1];
 return p;
}
static vector<int>cycleCoverPath''')
pre('static void makeCandidates(){','''static void priceAssignment(){
 int n=N+1;
 vector<double>h(n*n,-1e7);
 for(int u=0;u<N;u++){
  if(!lo[u])h[N*n+u]=-firstTax[u]*INV_B*.25;
  if(hi[u]==N-1)h[u*n+N]=-lastTax[u]*INV_B*.25;
  for(int v=0;v<N;v++)h[u*n+v]=weight[u][v];
 }
 assignment(h,n,-1);
 double adj=0;
 for(int u=0;u<N;u++)adj+=res[u]-dualU[u]+dualV[u]-bid[u];
 adj/=(2*N);
 for(int u=0;u<N;u++){
  res[u]+=rhoJ*(dualU[u]+adj-res[u]);
  bid[u]+=rhoJ*(dualV[u]-adj-bid[u]);
 }
}''')
rep(' edgePrices(1.0/QG_EST);\n makeCandidates();',''' rhoJ=atof(envs("RHO",".65"));addJ=atof(envs("EXT",".14"));rankJ=atof(envs("ORDER",".75"));
 edgePrices(1.0/QG_EST);priceAssignment();
 makeCandidates();''')
rep('if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));', 'if(heat>.5&&N>=50){edgePrices(1.0/max(1.0,Qsum+s.G));priceAssignment();}')
rep('  double z=sv(x,y)*s.invQG-.002*rv(x,y);\n  if(z<low)', '''  double z=sv(x,y)*s.invQG-.002*rv(x,y)-rankJ*(res[x]+bid[y]+min(addJ*tax[x][y],.65*scal));
  if(z<low)''')
rep('     return q-sv(x,y)*s.invQG+.002*rv(x,y);','     return q-sv(x,y)*s.invQG+.002*rv(x,y)+min(addJ*tax[x][y],.65*scal);')
rep('      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;', '      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002+min(addJ*tax[x][y],.65*scal);')
s=s.replace('"JS","1"','"JS","1.667"').replace('"SH",".3"','"SH","0"')
put("lab.cpp")
