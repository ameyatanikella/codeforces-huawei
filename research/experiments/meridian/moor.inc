// Make u immediately precede v. In their intervening sequence the
// ancestors of the last endpoint must move left, and the descendants
// of the first must move right. Split the other agents stably. As the
// split advances, one free agent crosses just the pair and these two
// exceptional sets. Maintain the exact pair bill and all seam values.
struct Moor{
 int code=0;
 bool place(State&s,WindowPenalty&w,RNG&rng,double invT,double rate,double fee){
  int u=(BADN&&rng.range(4)<2)?BADA[rng.range(BADN)]:rng.range(N);
  int n=min(PREFN[u],code&4?11:6);
  if(!n)return false;
  int v=PREF[u*24+rng.range(n)]&65535;
  int i=s.pos[u],j=s.pos[v];
  if(j==i+1||i==j||!canBeAdj(u,v))return false;
  int l=min(i,j),r=max(i,j),a=s.p[l],b=s.p[r];
  if((code&16)&&r-l>96)return false;
  int side[505],p[505],bestOrder[505];
  int left=0,right=0,cap=(code&1?2:code&2?10:5);
  for(int t=l+1;t<r;t++){
   int y=s.p[t];
   side[t]=isAnc(b,y)?-1:isAnc(y,a)?1:0;
   left+=side[t]<0;
  }
  int start=l+1;
  while(left>cap){
   left-=side[start]<0;right+=side[start]>0;
   if(right>cap)return false;
   ++start;
  }
  int h=l;
  auto before=[&](int t){return side[t]<0||(side[t]==0&&t<start);};
  for(int t=l+1;t<r;t++)if(before(t))p[h++]=s.p[t];
  p[h]=u;p[h+1]=v;
  int end=h+2;
  for(int t=l+1;t<r;t++)if(!before(t))p[end++]=s.p[t];
  p[r+1]=r+1<N?s.p[r+1]:N;
  int prev=l?s.p[l-1]:N;
  Move d,best;d.a=l;d.b=l+1;d.c=r;
  int charge=-w.before(d),over=0,diff=0;
  double relief0=0;
  auto edge=[&](int a,int b,int sign){
   unsigned z=junction[a][b];
   d.dGi+=sign*int(z&524287);d.dEi+=sign*int(z>>19);
   if(relief.strength)relief0+=sign*relief.rebate[a][b];
  };
  auto win=[&](int u,int k,int sign){
   if(w.freeAll)return;
   int d=w.distance(u,k);
   charge+=sign*d*w.multiplier[u];over+=sign*(d>8);
  };
  ll po=s.PO[l];
  int old=prev,cur=prev;
  for(int t=l;t<=r;t++){
   int x=p[t],y=s.p[t];
   d.dC+=(po-s.PO[s.pos[x]])*PIN[x];po+=O[x];
   if(x!=y||old!=cur)edge(old,y,-1),edge(cur,x,1);
   cur=x;old=y;
   win(x,t,1);
  }
  if(cur!=old)edge(cur,p[r+1],1),edge(old,p[r+1],-1);
  double coin=coins[rng.next()&4095]/invT;
  double top=(code&8)?0.:-(code&32?1.75:.98)*scal;
  int pivot=-1;
  auto consider=[&](){
   if(over||s.cost+d.dC>B)return;
   double estimate=coin+relief0-priceValue(d,rate)-charge*fee;
   if(estimate+d.dGi*.001*s.invQG<=top)return;
   double score=deltaF(s,d,1,rate)+coin+relief0-charge*fee;
   if(score<=top||tide.avoid(s,d,score))return;
   top=score;diff=charge;best=d;pivot=h;
   copy(p+l,p+r+1,bestOrder+l);
  };
  consider();
  for(int t=start;t<r;t++){
   if(side[t]<0){--left;continue;}
   if(side[t]>0){if(++right>cap)break;continue;}
   int x=h-left,y=h+2+right;
   int z=p[y],c=x>l?p[x-1]:prev;
   edge(c,p[x],-1);edge(p[y-1],z,-1);edge(z,p[y+1],-1);
   edge(c,z,1);edge(z,p[x],1);edge(p[y-1],p[y+1],1);
   win(z,y,-1);win(z,x,1);
   for(int k=y;k>x;--k){
    int q=p[k-1];
    win(q,k-1,-1);win(q,k,1);
    d.dC+=O[z]*PIN[q]-O[q]*PIN[z];
    p[k]=q;
   }
   p[x]=z;++h;consider();
  }
  if(pivot<0)return false;
  State saved=s;
  copy(bestOrder+l,bestOrder+r+1,s.p.begin()+l);s.rebuild(l,r);
  s.cost+=best.dC;s.Gi+=best.dGi;s.Ei+=best.dEi;s.syncGE();w.update(s,best,diff);
  if(top<=0){
   int z=0;double gap=1.e6;
   for(int k=max(1,l);k<=min(N-1,r+1);k++){
    int u=s.p[k-1],v=s.p[k];
    if(saved.pos[u]+1==saved.pos[v])continue;
    uint32_t e=junction[u][v];
    double g=(e&524287)*.001*s.invQG-.000002*(e>>19)-res[u]-bid[v];
    if(g<gap)gap=g,z=k;
   }
   prevDepth=layers;
   oldKey[prevDepth]={saved.cost,saved.Gi,saved.Ei};
   best.type=3;best.j=z;
   if(!z||!chainStep(s,w,best,top,rate,fee,prevDepth)){
    s=move(saved);w.update(s,best,-diff);return false;
   }
  }
  tide.record(s);
  if(!w.total)offerBest(s);
  return true;
 }
 static double priceValue(const Move&d,double rate){return rate*d.dC*INV_B+d.dEi*.000002;}
} moor;
