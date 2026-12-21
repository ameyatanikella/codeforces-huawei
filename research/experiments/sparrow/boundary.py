from peregrine import *
from goshawk import goshawk

def seal(z):
 # No legal incident edge means the vertex must be at that end.
 # Give the unused side zero payoff instead of its search initializer.
 s='if(second<-10)second=best<-10?0:best;'
 assert z.count(s)==1
 return z.replace(s, 'if(best<-10)best=0;\n   if(second<-10)second=best;')
def strand(z):
 z=seal(z)
 z=z.replace('static void slotPrices(){','''static int shore;
static long noleg[2],visits[4];
static void slotPrices(){
 shore=atoi(envs("MODE","0"));''')
 z=z.replace('  for(int k=x;k<=y;k++)p[k]-=base;', '''  for(int k=x;k<=y;k++)p[k]-=base;
  tax[N][u]=x?1.e6:p[0]*INV_B;
  tax[u][N]=y+1!=N?1.e6:p[N-1]*INV_B;''')
 q=z.index('static void edgePrices');q1=z.index('static void alternatives',q)
 head=z[q:q1]
 head=head.replace(' for(int pass=0;pass<depth;++pass){', ''' // Include the missing edge before the first job and after the
 // last job as an optional zero-paying assignment.
 for(int i=0;i<N;i++){
  double k=shore&8?.0:shore&16?.66:toll;
  weight[N][i]=tax[N][i]<1.e5?-k*tax[N][i]:-1.e9;
  weight[i][N]=tax[i][N]<1.e5?-k*tax[i][N]:-1.e9;
 }
 weight[N][N]=-1.e9;
 int count=N+!!(shore&4);
 for(int pass=0;pass<depth;++pass){''').replace('i<N;++i','i<count;++i').replace('j<N;++j','j<count;++j')
 head=head.replace('if(best<-10)best=0;', '''if(best<-10){
    ++noleg[pass%2];
    if(!(shore&1))best=shore&32?-.001:shore&64?.001:0.;
   }''').replace('if(second<-10)second=best;', 'if(second<-10)second=best<-10?0:best;')
 assert head.count('count;++')==2
 z=z[:q]+head+z[q1:]
 z=z.replace('swap(res[i],bid[i]);xc[i]=0;', '''if(!i)swap(res[N],bid[N]);
  swap(weight[N][i],weight[i][N]);swap(tax[N][i],tax[i][N]);
  swap(res[i],bid[i]);xc[i]=0;''')
 z=z.replace('static void prepareIncoming(){', '''static int firstChoice[505],lastChoice[505],nf,nl;
static void ends(){
 nf=nl=0;
 auto key1=[](int u){return bid[u]-weight[N][u];};
 auto key2=[](int u){return res[u]-weight[u][N];};
 for(int u=0;u<N;u++){
  if(weight[N][u]>-10.)firstChoice[nf++]=u;
  if(weight[u][N]>-10.)lastChoice[nl++]=u;
 }
 partial_sort(firstChoice,firstChoice+min(nf,12),firstChoice+nf,[&](int a,int b){return key1(a)<key1(b);});
 partial_sort(lastChoice,lastChoice+min(nl,12),lastChoice+nl,[&](int a,int b){return key2(a)<key2(b);});
 if(!(shore&4)||(shore&1024)){
  int j=shore&128?3:shore&256?1:0;
  res[N]=nf?-key1(firstChoice[min(nf-1,j)]):0.;
  bid[N]=nl?-key2(lastChoice[min(nl-1,j)]):0.;
 }
}
static void prepareIncoming(){
 ends();''')
 z=z.replace('  if(k<=0||k>=N)return;\n  int x=s.p[k-1],y=s.p[k];','''  if(!(shore&2)&&(k<=0||k>=N))return;
  int x=k?s.p[k-1]:N,y=k<N?s.p[k]:N;''')
 z=z.replace('  if(z<low)g=k,low=z;','''  if(x==N||y==N)z+=scal*(shore&512?.06:shore&2048?-.12:0.);
  if(z<low)g=k,low=z;''')
 z=z.replace('if(x>=0&&s.at(s.pos[x]+1)==heads[k][j])inspect(s.pos[x]+1);','''if(x>=0&&s.at(s.pos[x]+1)==heads[k][j])inspect(s.pos[x]+1);
  if(x<0&&s.p[0]==heads[k][j])inspect(0);''')
 z=z.replace(' if(g>0){\n  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);\n  int n=min(invK,nr[v]);',''' if(g>=0){
  int u=g?s.p[g-1]:N,v=g<N?s.p[g]:N;
  bool tip=u==N||v==N;
  visits[tip]++;
  int limit=min(u==N?nf:PREFN[u],stepK);
  int n=min(invK,v==N?nl:nr[v]);''')
 z=z.replace('int a0=s.p[g-1],b0=s.p[g];uint32_t old=','int a0=u,b0=v;uint32_t old=')
 z=z.replace('int tc=chronicle.moves','int tc=tip?0:chronicle.moves')
 z=z.replace('if(z<limit)j=s.pos[PREF[u*24+z]&65535];\n   else i=s.pos[invQ[v][z-limit]]+1;', '''if(z<limit)j=s.pos[u==N?firstChoice[z]:PREF[u*24+z]&65535];
   else i=s.pos[v==N?lastChoice[z-limit]:invQ[v][z-limit]]+1;''')
 z=z.replace('if(x==N||y==N)return 0.;\n     double q=res[x]+bid[y];', 'if(!(shore&2)&&(x==N||y==N))return 0.;\n     double q=res[x]+bid[y];')
 z=z.replace('turn(s,w,h,p);return true;', '++visits[2+tip];turn(s,w,h,p);return true;')
 z=z.replace(' const vector<int>&out=', ''' fprintf(stderr,"shore %ld %ld %ld %ld %ld %ld\\n",noleg[0],noleg[1],visits[0],visits[1],visits[2],visits[3]);
 const vector<int>&out=''')
 for x in ('visits[tip]','2+tip','int tc=tip?0','if(g>=0){','firstChoice[z]','lastChoice[z-limit]','x=k?s.p[k-1]:N','a0=u,b0=v','++noleg','static void ends','tax[N][u]=x','ends();'):assert x in z,x
 return z
if __name__=='__main__':(b/'strand.cpp').write_text(strand(goshawk()))
