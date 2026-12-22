// Open a gap at g. Two of the three new arcs of a rotation can both
// be chosen from shortlists. The third is free to become the next gap.
// Enumerate all three locations for that free arc in circular order.
struct Rendezvous{
 int mode=0;
 long calls=0,proposed=0,tried=0,immediate=0,advanced=0,checked=0;
 int extra(const State&s,int g,Chronicle::Trio *a,int base,int depth){
  if(!mode||((mode&64)&&depth<prevDepth)||((mode&128)&&depth==prevDepth))return base;
  int x=s.p[g-1],y=s.p[g];
  unsigned h=x*1301081u+y*988243u+tide.at*0xa55faeadu;
  if((mode&256)&&(h>>30))return base;
  if((mode&512)&&!chronicle.active)return base;
  if((mode&1024)&&chronicle.active)return base;
  ++calls;
  int used=base,n=mode&8?2:mode&16?5:3;
  int cap=base+(mode&32?12:5);
  auto close=[&](int j,int k){
   // Join cut g to j, j to k, k to g. The interval [0,N]
   // has two boundary cuts, which denote the two ends of the path.
   if(j==g||k==g||k==j||!j&&k==N)return;
   if(g<j?(k>g&&k<j):(k<j||k>g))return;
   if(!(mode&2048)){
    int v=abs(g-j),u=abs(k-g),w=abs(j-k);
    if(min({v,u,w})<=2)return;
   }
   if(used>=cap)return;
   if(j<N)a[used++]={g,j,k};
   else if(k>0)a[used++]={k,g,j};
  };
  int o=min(n,PREFN[x]),b=min(n,nr[y]);
  for(int level=0;level<n&&used<cap;level++){
   int j=level<o?s.pos[PREF[x*24+level]&65535]:-1;
   int k=level<b?s.pos[invQ[y][level]]+1:-1;
   for(int t=0;t<n&&used<cap;t++){
    int v=(h>>24)%3;
    if(!(mode&6)&&(!(mode&4096)||!v)&&j>=0&&t<b)close(j,s.pos[invQ[y][t]]+1);
    if(!(mode&5)&&(!(mode&4096)||v==1)&&j>0&&j!=g){
     int u=s.p[j-1];
     if(t<PREFN[u])close(j,s.pos[PREF[u*24+t]&65535]);
    }
    if(!(mode&3)&&(!(mode&4096)||v==2)&&k>=0&&k<N&&k!=g){
     int u=s.p[k];
     if(t<nr[u])close(s.pos[invQ[u][t]]+1,k);
    }
   }
  }
  proposed+=used-base;
  if((mode&8192)&&base<used)rotate(a,a+base,a+used);
  return used;
 }
 void verify(const State&s,const Move&m){
  ++checked;vector<int> p=s.p;rotate(p.begin()+m.a,p.begin()+m.b,p.begin()+m.c+1);
  ll g=0,e=0;
  for(int i=1;i<N;i++){auto z=junction[p[i-1]][p[i]];g+=z&524287;e+=z>>19;}
  if(fullCost(p)!=s.cost+m.dC||g!=s.Gi+m.dGi||e!=s.Ei+m.dEi)abort();
 }
} rendezvous;
