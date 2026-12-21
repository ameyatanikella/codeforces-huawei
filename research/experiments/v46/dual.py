"""Max-sum messages on the sparse directed assignment relaxation."""
from common import *
from batch import batch
def change(s,opt=0):
 s=sub(s,'static int nextK,stepK;',r'''static int nextK,stepK;
struct Market46{
 struct Entry{
  int winner;
  double best,other;
  void add(int y,double a){
   if(a>best)other=best,best=a,winner=y;
   else if(a>other)other=a;
  }
  double leave(int y)const{return y==winner?other:best;}
 };
 Entry row[505],col[505];
 double r[505],c[505],ar[505],ac[505];
 int frequency=atoi(envs("PERIOD46","131072")),iters=atoi(envs("REPS46","3"));
 double blend=atof(envs("LINK46",".64")),use=atof(envs("FOCUS46",".56")),toll=atof(envs("TOLL46",".09"));
 void run(const State&s,double scale){
  for(int u=0;u<N;u++)row[u]={-1,res[u],res[u]},col[u]={-1,bid[u],bid[u]};
  static double value[505][10];
  for(int x=0;x<N;x++){
   int i=s.pos[x];
   for(int k=0;k<min(PREFN[x],10);k++){
    int y=PREF[24*x+k]&65535,j=s.pos[y];
    int d=abs(i+1-j);
    double q=sv(x,y)*s.invQG-.002*rv(x,y);
    double f=min(3.,d*.021+.17*min(WindowPenalty::distance(y,i+1),WindowPenalty::distance(x,j-1)));
    value[x][k]=q-scale*toll*f;
   }
  }
  for(int t=0;t<iters;t++){
   Entry a[505],b[505];
   for(int x=0;x<N;x++){
    a[x]={-1,res[x]-.4*scale,res[x]-.4*scale};
    b[x]={-1,bid[x]-.4*scale,bid[x]-.4*scale};
   }
   for(int x=0;x<N;x++)for(int k=0;k<min(PREFN[x],10);k++){
    int y=PREF[24*x+k]&65535;
    double q=value[x][k];
    a[x].add(y,q-col[y].leave(x));
    b[y].add(x,q-row[x].leave(y));
   }
   for(int x=0;x<N;x++){
    row[x]=a[x];col[x]=b[x];
   }
  }
  for(int x=0;x<N;x++){
   r[x]=res[x]+blend*(.5*(row[x].best+row[x].other)-res[x]);
   c[x]=bid[x]+blend*(.5*(col[x].best+col[x].other)-bid[x]);
   ar[x]=use*r[x];ac[x]=use*c[x];
  }
 }
} market46;''')
 s=sub(s,'    refreshBad(s);','''     if(mainPass&&shortlist&&!(iters&(market46.frequency-1)))market46.run(s,scale);
    refreshBad(s);''')
 s=sub(s,'  if(z<low)g=k,low=z;','''  z-=market46.ar[x]+market46.ac[y];
  if(z<low)g=k,low=z;''')
 s=sub(s,'     double q=res[x]+bid[y];','     double q=market46.r[x]+market46.c[y];')
 s=sub(s,'      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;', '      return market46.r[x]+market46.c[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;')
 return s
if __name__=='__main__':write('dual',counts(change(batch(base()))))
