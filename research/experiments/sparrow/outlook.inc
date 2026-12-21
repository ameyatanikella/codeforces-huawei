// Diagnostics for predicting later performance using live route data on
// generated instances. All columns are computed independently of the future.
struct Outlook{
 int sample=1;
 void row(const State&s,WindowPenalty&w,int it,int accepted,double f,double price,double pressure,double temp){
  if(f*20<sample||sample>19)return;
  double scale=.001+38*s.invQG;
  double loss[505],z[40]={};
  z[0]=s.F();z[1]=BEST_F;z[2]=s.F()-pressure*w.total-(price-1.)*INV_B*s.cost;
  z[3]=s.cost*INV_B;z[4]=s.G/N;z[5]=s.E/N;z[6]=w.total;
  z[7]=pressure/scale;z[8]=temp/scale;z[9]=flow.nov;z[10]=flow.turn;z[11]=double(na)/N;
  z[12]=accepted;z[13]=it;
  for(int k=0;k<N;k++){
   int u=s.p[k];
   int l=lo[u],r=hi[u];
   for(int x:pred[u])l=max(l,s.pos[x]+1);
   for(int x:succ[u])r=min(r,s.pos[x]-1);
   z[14]+=max(0,r-l);
   z[15]+=(l>=k||r<=k);
   z[16]+=(hi[u]<=k||lo[u]>=k);
   z[17]+=min(16,min(k-l,r-k));
   double regret=0.;
   for(int p=l;p<=r;p+=max(1,(r-l)/12)){
    int v=p+(p>k);
    regret=max(regret,((s.PP[v]-s.PP[k])*O[u]-(s.PO[v]-s.PO[k])*PIN[u])*INV_B/scale);
   }
   z[18]+=min(1.,regret);z[19]+=regret;
   if(k+1==N)continue;
   int v=s.p[k+1];unsigned e=junction[u][v];
   double reward=((e&524287)*.001*s.invQG-(e>>19)*.000002)/scale;
   double q=(res[u]+bid[v])/scale-reward;
   loss[k]=q;
   z[20]+=q;z[21]+=q*q;z[22]+=max(0.,q);
   z[23]+=max(0.,q-.12);z[24]+=min(0.,q+.09);
   z[25]+=min(.8,tax[u][v]/scale);
   z[26]+=min(.35,tax[u][v]/scale);
   z[27]+=double(trust[u]);z[28]+=trust[u]>12;
   z[29]+=reward*reward;
   z[30]+=!BEST.p.empty()&&BEST.at(BEST.pos[u]+1)==v;
   z[31]+=preferred[u].size()&&preferred[u].front()==v;
   z[32]+=find(preferred[u].begin(),preferred[u].end(),v)==preferred[u].end();
   z[33]+=floor(4*double(q>.0))*(trust[u]>.6*recent.count);
   z[34]+=max(0.,q)*min(.8,regret);
   z[35]+=min(.35,tax[u][v]/scale)*(trust[u]>.65*recent.count);
   z[36]+=min(1.,regret)*(trust[u]>.65*recent.count);
  }
  sort(loss,loss+N-1);
  z[37]=loss[N-2];z[38]=loss[(N-2)*94/100];z[39]=loss[(N-2)/20];
  fprintf(stderr,"outlook,%d",sample++);
  for(double v:z)fprintf(stderr,",%.10g",v);
  fputc('\n',stderr);
 }
} outlook;
