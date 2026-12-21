exec(open("rolling.py").read())
add('static void rerank(const State&s,int u){','''static double blend=atof(envs("BLEND","1")),alive=atof(envs("HISTORY0",".8")),valuePrice=atof(envs("TAR","1"));
static double drop=atof(envs("DROP","1.5")),heatChoice=atof(envs("HEAT0","0"));
static float odds[505][24];
static int style=atoi(envs("STYLE","0"));
''')
rep(' int i=s.pos[u],count=0;', ''' int i=s.pos[u],count=0;
 double r=1./(.001+38*min(.01,s.invQG));''')
add('  int k=count++;\n  while(k&&key[k-1]<value){', '''  double z=join*r,reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[u][v];
  double pu=dCu*(r*INV_B),pv=dCv*(r*INV_B);
  double place=clamp(min(pu+.1*du,pv+.1*dv),-1.,3.);
  double win=.29*min(8.,.2*min(du,dv))-.74*min(1.,.2*du)-.54*min(1.,.2*dv);
  double fresh=1.9*z+3.02*reg-1.16*max(0.,reg)-1.18*forgone*r-1.37*min(1.,fee);
  fresh+=win-.4*min(5.,di/60)+.41*(di<12)-.16*(i>j)+.51*(v==preferred[u].front());
  fresh-=alive*(p>=0?trust[p]/16.:0.);
  fresh-=valuePrice*(.39*clamp(pu,-1.,3.)+.25*clamp(pv,-1.,3.)-.24*clamp(min(pu,pv),-1.,2.)+.71*place+.51*clamp(place,0.,2.));
  if(style==1)fresh+=min(3.,di/30.)*(-.2)+(di<4)*.5+(p>=0?.9*lost*r-1.1*res[p]*r:0.);
  if(style==2)fresh-=min(2.,double(du+dv)/24)+.25*min(4.,fee);
  value=(1.-blend)*value*(r*4.9)+blend*fresh-drop*(i+1==j);
''')
rep('  row[k]=entry;\n }\n}\nstatic double initialExtraPrice','''  row[k]=entry;
 }
 if(heatChoice>0&&count){
  for(int j=0;j<count;j++)odds[u][j]=fastAccept((key[j]-key[0])*heatChoice);
 }
}
static double initialExtraPrice''')
add(' for(int i=0;i<32;++i){\n  int h=slotsQ[cs][i];',''' if(heatChoice>0&&cs&&odds[u][0]){
  float total=0;for(unsigned j=0;j<cs;j++)total+=odds[u][j]+.01f;
  float t=0;unsigned k=0;
  for(int i=0;i<32;i++){
   while(k<cs&&total*(i+.5f)>32*t)t+=odds[u][k++]+.01f;
   tableQ[u][i]=PREF[u*24+k-1];
  }
  return;
 }''')
