// Each cycle moves equal-length runs into fixed slots. Its internal
// transitions and internal bills cancel. Earlier changes contribute
// to either the prefix duration or the suffix input rate of this slot.
struct Grove{
 int mode=0;
 RNG r{94676123};
 struct D{Move m;int fee=0;};
 bool go(State&s,WindowPenalty&w,double inv,double price,double pressure){
  int h=mode&8?1:mode&16?2+r.range(3):1+r.range(4);
  int a[12],last=mode&2?1:mode&32?9:5;
  ll x[12],y[12];
  a[0]=r.range(N-h+1);
  if(BADN&&!(mode&64)&&r.range(4))a[0]=clamp(s.pos[BADA[r.range(BADN)]]+(r.next()&1?1:1-h),0,N-h);
  double coin=coins[r.next()&4095]/inv;
  auto arc=[&](int i,int j){
   unsigned f=i?junction[s.p[i-1]][s.p[j]]:0;
   return i+h<N?f+junction[s.p[j+h-1]][s.p[i+h]]:f;
  };
  auto change=[&](D&v,int k,int j){
   int i=a[k];ll u=x[k]=s.PO[j+h]-s.PO[j]-s.PO[i+h]+s.PO[i];
   ll t=y[k]=s.PP[j+h]-s.PP[j]-s.PP[i+h]+s.PP[i];
   v.m.dC+=t*s.PO[i]+u*(s.PP[N]-s.PP[i+h]);
   for(int z=0;z<k;z++)v.m.dC+=a[z]<i?x[z]*t:u*y[z];
   unsigned e=arc(i,j),b=arc(i,i);
   v.m.dGi+=int(e&524287)-int(b&524287);
   v.m.dEi+=int(e>>19)-int(b>>19);
   bool legal=true;
   if(!w.freeAll)for(int l=0;l<h;l++){
    int p=s.p[j+l],d=w.distance(p,i+l);
    legal&=d<=8;
    v.fee+=d*w.multiplier[p]-w.D[i+l];
   }
   return legal;
  };
  D v;
  for(int k=0;k<last;k++){
   int i=a[k],id=-1;double high=-1.e50;
   int left=i?s.p[i-1]:N,right=i+h<N?s.p[i+h]:N;
   for(int t=0;t<16;t++){
    int z=t/2,j;
    if(!(t&1)&&left<N&&z<PREFN[left])j=s.pos[PREF[left*24+z]&65535];
    else if((t&1)&&right<N&&z<nr[right])j=s.pos[invQ[right][z]]+1-h;
    else j=r.range(N-h+1);
    if(j<0||j+h>N)continue;
    int l=0;while(l<=k&&abs(a[l]-j)>h)l++;
    if(l<=k)continue;
    D q=v;
    if(!change(q,k,j))continue;
    a[k+1]=j;
    bool ok=change(q,k+1,a[0]);
    Move&m=q.m;
    CHECK
    double val=coin+deltaF(s,m,1,price)-pressure*q.fee;
    if(ok&&val>0&&!tide.avoid(s,m,val)){
     State b=s;
     for(int u=0;u<=k+1;u++)copy_n(s.p.begin()+(u==k+1?a[0]:a[u+1]),h,b.p.begin()+a[u]);
     b.rebuild(0,N-1);
     for(int u=0;u<=k+1&&ok;u++)for(int p=a[u];p<a[u]+h;p++){
      int f=b.p[p];
      for(int e:succ[f])if(b.pos[e]<=p)ok=false;
      for(int e:pred[f])if(b.pos[e]>=p)ok=false;
     }
     if(ok){
      b.Gi+=m.dGi;b.Ei+=m.dEi;b.cost+=m.dC;b.syncGE();
      s=move(b);
      w.init(s);
      for(int p=0;p<N;p++)w.prefix[p+1]=w.prefix[p]+w.D[p];
      w.total=w.prefix[N];
      COMMIT
      return true;
     }
    }
    double score=m.dGi*.001*s.invQG-m.dEi*2.e-6-price*m.dC*INV_B;
    unsigned f=arc(j,a[0]),e=arc(j,j);
    double end=(int(f&524287)-int(e&524287))*.001*s.invQG-(int(f>>19)-int(e>>19))*2e-6;
    double key=score-(mode&4?0.:.77)*end-min(q.fee*pressure,.7*scal)+shock[r.next()&65535]*.12*scal;
    if(key>high)id=j,high=key;
   }
   if(id<0)break;
   a[k+1]=id;change(v,k,id);
  }
  return false;
 }
} grove;
