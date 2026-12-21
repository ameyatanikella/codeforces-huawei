# Choose lengths according to the hole which closing a block leaves
# behind. Use the assignment prices of the two exposed ends.
inject('static void updateCoalitions(','''
static short seamL[505],seamR[505];
static double matchCut;
static int cutOdds,cutMax,cutChain;
static void seam(const State&s){
 double hiL[505],hiR[505];
 fill_n(hiL,N,-1e10);fill_n(hiR,N,-1e10);
 auto value=[&](int x,int y){return sv(x,y)*s.invQG-.002*rv(x,y);};
 for(int i=0;i<N;i++){
  int x=s.at(i-1),a=s.p[i];double A=value(x,a);
  for(int j=i;j<min(N,i+cutMax);j++){
   int b=s.p[j],y=s.at(j+1);
   double w=value(x,y)-A-value(b,y)+matchCut*(res[b]+bid[a])-(j-i)*.012*(.001+38*s.invQG);
   if(w>hiL[b])hiL[b]=w,seamL[b]=j-i+1;
   if(w>hiR[a])hiR[a]=w,seamR[a]=j-i+1;
  }
 }
}
''')
change('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if((iters&8191)==0){updateCoalitions(s,rng);seam(s);}''')
change('const double lose=2.52;', '''const double lose=2.52;
 cutOdds=atoi(envs("ODDS","4"));cutMax=atoi(envs("MAXLEN","8"));cutChain=atoi(envs("CHAIN","0"));matchCut=atof(envs("MATCH",".84"));''')
change('if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];','''if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];
 if(int((r>>27)&15)<cutOdds)gap=side?seamR[v]:seamL[u];''')
change('int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;', '''if(int((a>>27)&15)<cutOdds)gap=side?seamR[v]:seamL[u];
 int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;''')
change('   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);','''   int gl=gap,gr=gap;
   if(cutChain&&gap>1){
    if(xi<N&&seamL[xi]>1)gl=seamL[xi];
    if(yj<N&&seamR[yj]>1)gr=seamR[yj];
   }
   int k0=i>j?max(a+1,b-gl):max(0,a-gl),k1=i>j?min(b-1,a+gr):min(N,b+gr);''')
