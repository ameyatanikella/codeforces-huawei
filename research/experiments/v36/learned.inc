static int extraIn[505][24],nx[505],option[505][16];
static double lamp,drive,oldFactor,signalP;
static void prepareIn(){
 for(int v=0;v<N;v++){
  nx[v]=0;
  for(int u=0;u<N;u++)if(weight[u][v]>-10){
   int n=nx[v];int i=min(23,n);
   double d=weight[u][v]-.72*res[u];
   if(n==24&&d<=weight[extraIn[v][23]][v]-.72*res[extraIn[v][23]])continue;
   while(i&&d>weight[extraIn[v][i-1]][v]-.72*res[extraIn[v][i-1]])
    extraIn[v][i]=extraIn[v][i-1],--i;
   extraIn[v][i]=u;nx[v]=min(n+1,24);
  }
 }
}
static inline double oddsLink(const State&s,int u,int v,ll dU,ll dV,int du,int dv){
 int i=s.pos[u],j=s.pos[v],a=s.at(i+1),b=s.at(j-1);
 double sc=.0005+28*s.invQG;
 auto w=[&](int x,int y){return sv(x,y)*s.invQG-.002*rv(x,y);};
 double cur1=a<0?-.5*sc:w(u,a)-res[u]-bid[a];
 double cur2=b<0?-.5*sc:w(b,v)-res[b]-bid[v];
 double cm=min(clamp(dU*INV_B,-2*sc,3*sc)+sc*min(.9,.05*du),clamp(dV*INV_B,-2*sc,3*sc)+sc*min(.9,.05*dv));
 double dist=sqrt(min(200,abs(i+1-j))*.04);
 double z=w(u,v)-.794*res[u]-.837*bid[v]-.256*cur1-.261*cur2;
 return z-signalP*(.445*min(2*sc,tax[u][v])+.165*cm+sc*(.217*dist+.297*min(1.,min(du,dv)*.04)+.191*min(1.,max(du,dv)*.04)));
}
static void inbound(const State&s,int v){
 int j=s.pos[v],n=0;double best[12];int*row=option[v];
 for(int a=0;a<nx[v];a++){
  int u=extraIn[v][a],i=s.pos[u];if(j==i+1)continue;
  int dv=WindowPenalty::distance(v,i+(i<j)),du=WindowPenalty::distance(u,j-(i<j));
  ll dCv,dCu;
  if(i<j){
   ll om=s.PO[j]-s.PO[i+1],pm=s.PP[j]-s.PP[i+1];
   dCv=O[v]*pm-PIN[v]*om;
   dCu=om*PIN[u]-pm*O[u];
  }else{
   ll om1=s.PO[i+1]-s.PO[j+1],pm1=s.PP[i+1]-s.PP[j+1],om2=s.PO[i]-s.PO[j],pm2=s.PP[i]-s.PP[j];
   dCv=om1*PIN[v]-pm1*O[v];
   dCu=O[u]*pm2-PIN[u]*om2;
  }
  double z=oddsLink(s,u,v,dCu,dCv,du,dv);
  double h=drive*z+(1-drive)*(weight[u][v]-.72*res[u]);
  if(n==12&&h<=best[11])continue;
  int q=min(n,11);while(q&&best[q-1]<h)best[q]=best[q-1],row[q]=row[q-1],--q;
  row[q]=u;best[q]=h;n=min(n+1,12);
 }
 if(!n)row[0]=v;
 for(int k=n;k<16;k++)row[k]=row[0];
}
