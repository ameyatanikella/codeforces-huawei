// Adding a charge per source and per destination changes no complete
// order comparison including the dummy. Also cancels in crossVal().
struct Pricing{
 int bank[4][505][505];
 int mode=atoi(envs("GAUGE","1")),stride=atoi(envs("ROTATE","4"));
 double alpha=atof(envs("SCARCE",".68")),tilt=atof(envs("TILT",".12"));
 double from=atof(envs("GSTART",".05")),to=atof(envs("GEND","1"));
 int row[505],column[505];
 int view(int phase,double fraction)const{
  if(fraction<from||fraction>to)return 0;
  int slot=phase/stride;
  if(mode==4)return 2+(slot&1);
  if(mode==5)return slot&1;
  if(mode==6)return slot&3;
  return mode;
 }
 void set(const State&s,double q,double scale){
  for(int i=0;i<N;i++){
   // The determinant estimates the charge of moving from end to end.
   // It changes sign under reflection followed by exchanging resources.
   double d=clamp((O[i]*s.PP[N]-PIN[i]*s.PO[N])*INV_B*scale,-62000.,62000.);
   row[i]=int(alpha*clamp(scale*res[i],-29000.,29000.)+tilt*d);
   column[i]=int(alpha*clamp(scale*bid[i],-29000.,29000.)-tilt*d);
  }
  row[N]=column[N]=0;
  for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
   int a=i==N||j==N?0:int(scale*(q*sv(i,j)-.002*rv(i,j)));
   bank[0][i][j]=a;
   bank[1][i][j]=a-row[i]-column[j];
   bank[2][i][j]=a-row[i];
   bank[3][i][j]=a-column[j];
  }
 }
} pricing;
static int (*merit)[505]=pricing.bank[0];
