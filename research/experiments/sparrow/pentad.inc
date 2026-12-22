// Two selected arrows make two short cycles under the usual rotation.
// One extra break on each cycle permits either of two connected tours.
struct Pentad{
 CONF
 RNG roll{334721};
 COUNTERS
 bool attempt(State&s,WindowPenalty&w,int g,int j,int i,double room,double price,double pressure,int depth){
  TRY
  int ring=N+1,L=g-j,R=i-g;
  if(L<0)L+=ring;
  if(R<0)R+=ring;
  if(L<2||R<2||L+R>=ring)return false;
  LIVE
  int mask=roll.range(4);
  int len[4]={coalFwd[s.p[j]],coalBwd[s.p[g-1]],coalFwd[s.p[g]],coalBwd[s.p[i-1]]};
  if(mode&128)for(int &x:len)x=1+roll.range(3);
  for(int pass=0;pass<((mode&8)?4:1);pass++){
   int k=mask^pass;
   int q=(k&1)?L-len[1]:len[0],r=(k&2)?R-len[3]:len[2];
   if(q<=0||q>=L)q=(k&1)?L-1:1;
   if(r<=0||r>=R)r=(k&2)?R-1:1;
   q+=j;r+=g;
   if(q>=ring)q-=ring;
   if(r>=ring)r-=ring;
   int c[5]={j,q,g,r,i},x[5],y[5];
   int first=0,stop=0;
   uint32_t sub=0;
   double refund=0;
   for(int a=0;a<5;a++){
    if(c[a]<c[first])first=a;
    if(c[a]>c[stop])stop=a;
    x[a]=c[a]?s.p[c[a]-1]:N;y[a]=c[a]==N?N:s.p[c[a]];
    sub+=junction[x[a]][y[a]];
    if(relief.strength)refund-=relief.rebate[x[a]][y[a]];
   }
   static const int link[2][5]={{1,3,0,4,2},{3,4,0,1,2}};
   for(int h=0;h<((mode&16)?2:1);h++){
    CHECK
    Move m;m.a=c[first];m.c=c[stop]-1;
    uint32_t add=0;double bonus=refund;
    int a=first,u[4],v[4];
    ll t=s.PO[m.a];
    for(int k=0;k<5;k++){
     int f=link[h][a];
     add+=junction[x[a]][y[f]];
     if(relief.strength)bonus+=relief.rebate[x[a]][y[f]];
     if(k==4)break;
     a=f==4?0:f+1;
     int l=u[k]=c[f],d=v[k]=c[a];
     m.dC+=(t-s.PO[l])*(s.PP[d]-s.PP[l]);t+=s.PO[d]-s.PO[l];
    }
    m.dGi=int(add&524287)-int(sub&524287);m.dEi=int(add>>19)-int(sub>>19);
    int diff=-w.before(m),o=m.a;
    double total=room+bonus+deltaF(s,m,1,price);
    auto reject=[&](int d){return total<=pressure*d;};
    AUDIT
    if(reject(diff))continue;
    bool ok=true;
    if(!w.freeAll)for(int k=0;k<4;k++){
     if(!w.run(u[k],v[k]-1,o-u[k],diff,reject)){ok=false;break;}
     o+=v[k]-u[k];
    }
    if(!ok||reject(diff)||tide.avoid(s,m,total-pressure*diff))continue;
    array<ll,3> key={s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi};
    int ix=depth;while(ix<=prevDepth&&oldKey[ix]!=key)++ix;
    if(ix<=prevDepth)continue;
    int p[505],pos[505];
    o=m.a;
    for(int k=0;k<4;k++)for(int j=u[k];j<v[k];j++){
     int z=s.p[j];p[o]=z;pos[z]=o++;
    }
    for(int j=m.a;j<=m.c&&ok;j++)for(int y:succ[p[j]])if(s.pos[y]<=m.c&&pos[y]<=j){ok=false;break;}
    if(!ok)continue;
    copy(p+m.a,p+m.c+1,s.p.begin()+m.a);
    s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
    w.update(s,m,diff);
    COMPLETE
    return true;
   }
  }
  return false;
 }
 bool choose(State&s,WindowPenalty&w,int g,double room,double price,double pressure,int depth,int j,int i){
  if((mode&1)&&i>0&&attempt(s,w,g,j,i,room,price,pressure,depth))return true;
  if(mode&2){
   int a=s.p[g-1],b=s.p[g];
   if(!nr[b]||!PREFN[a])return false;
   i=s.pos[invQ[b][roll.range(min(nr[b],4))]]+1;
   j=s.pos[PREF[24*a+roll.range(min(PREFN[a],4))]&65535];
   if(attempt(s,w,g,j,i,room,price,pressure,depth))return true;
  }
  return false;
 }
} pentad;
