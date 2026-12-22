// Install a directed chain and move every ancestor in the interval to
// its left, every descendant to the right. Free jobs split stably at a
// pivot. Advancing this pivot moves one free job, even when the forced
// ones are scattered all across the interval. Its bill and the at most
// six changed links are updated exactly. Position charges are piecewise
// linear functions of the pivot count.
struct Gate{
 int mode=0;
 long runs=0,open=0,pivots=0,accepted=0,changes=0,peak=0,checked=0,records=0,forced=0;
 double spent=0;
 int core[18],n,L,H,freeN,group[505],order[505],seq[505];
 int flat[505],slope[505];
 int first,last;
 void part(int a,int b,int intercept,int gradient=0){
  if(a>b)return;
  flat[a]+=intercept;flat[b+1]-=intercept;
  slope[a]+=gradient;slope[b+1]-=gradient;
 }
 void position(const WindowPenalty&w,int u,int a,int b,int origin,bool sliding){
  if(a>b||w.freeAll)return;
  int c=w.multiplier[u];
  if(!sliding){
   int z=w.distance(u,origin);
   if(z)part(a,b,z>8?1000000:z*c);
   return;
  }
  int low=lo[u]-origin,high=hi[u]-origin;
  if(a<low)part(a,min(b,low-1),low*c,-c);
  if(b>high)part(max(a,high+1),b,-high*c,c);
  part(a,min(b,low-9),1000000);
  part(max(a,high+9),b,1000000);
 }
 bool select(const State&s,RNG&r){
  int u=r.range(N);
  if(BADN&&r.range(4))u=BADA[r.range(BADN)];
  int v=0;
  if(nr[u]&&r.range(2))v=u,u=invQ[u][r.range(min(6,nr[u]))];
  else{
   if(!PREFN[u])return false;
   v=PREF[u*24+r.range(min(7,PREFN[u]))]&65535;
  }
  if((mode&128)&&recent.count&&r.range(2))v=recent.next[u][r.range(recent.count)];
  if(v<0||v==u||s.pos[v]==s.pos[u]+1)return false;
  int i=s.pos[u]+1,j=s.pos[v];
  if((mode&256)&&i>j)return false;
  if((mode&512)&&i<j)return false;
  int x=1,y=1;
  if(!(mode&1)&&((mode&8)||r.range(2))){
   if(!(mode&4)&&r.range(2))x=coalBwd[u],y=coalFwd[v];
   else x=1+r.range(4),y=1+r.range(4);
  }
  x=min({i,x,7});y=min({N-j,y,7});
  int a=i-x,b=j+y;
  if(max(a,j)<min(i,b))return false;
  L=min(a,j);H=max(i,b);n=0;
  for(int k=a;k<i;k++)core[n++]=s.p[k];
  for(int k=j;k<b;k++)core[n++]=s.p[k];
  if((mode&2)&&PREFN[core[n-1]]){
   int t=core[n-1],z=PREF[t*24+r.range(min(5,PREFN[t]))]&65535;
   for(int k=0;k<n;k++)if(core[k]==z)return false;
   core[n++]=z;L=min(L,s.pos[z]);H=max(H,s.pos[z]+1);
  }
  int extra=mode&16?32:mode&32?N:mode&64?0:6;
  L=max(0,L-extra);H=min(N,H+extra);
  first=L?s.p[L-1]:N;last=H<N?s.p[H]:N;
  return H-L>n;
 }
 void assemble(const State&s,int m,vector<int>&q){
  q=s.p;int k=L,seen=0;
  for(int i=L;i<H;i++)if(group[i]==1||(!group[i]&&seen++<m))q[k++]=s.p[i];
  for(int i=0;i<n;i++)q[k++]=core[i];
  seen=0;
  for(int i=L;i<H;i++)if(group[i]==2||(!group[i]&&seen++>=m))q[k++]=s.p[i];
 }
 void verify(const State&s,const WindowPenalty&w,int m,const Move&d,int paid,double credit){
  vector<int>q;assemble(s,m,q);
  ll g,e;fullGEi(q,g,e);
  if(g-s.Gi!=d.dGi||e-s.Ei!=d.dEi||fullCost(q)-s.cost!=d.dC)abort();
  int where[505],raw=0;bool invalid=false;
  double bonus=0;
  for(int i=0;i<N;i++){
   where[q[i]]=i;
   if(i&&relief.strength)bonus+=double(relief.rebate[q[i-1]][q[i]])-relief.rebate[s.p[i-1]][s.p[i]];
   if(L<=i&&i<H){
    int y=w.distance(q[i],i);if(y>8)invalid=true;
    raw+=y*w.multiplier[q[i]];
   }
  }
  if(abs(bonus-credit)>1.e-9||invalid!=(paid>=1000000)||(!invalid&&raw!=paid))abort();
  for(int u=0;u<N;u++)for(int v:succ[u])if(where[u]>=where[v])abort();
  ++checked;
 }
 bool run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  ++runs;
  if(!select(s,r))return false;
  uint64_t left[8]={},right[8]={};
  fill(group+L,group+H,0);
  for(int k=0;k<n;k++){
   int u=core[k];group[s.pos[u]]=3;
   for(int t=0;t<k;t++)if(isAnc(core[t],u))return false;
   for(int h=0;h<ANC_W;h++){
    left[h]|=ANC_BS[u*ANC_W+h];right[h]|=DESC_BS[u*ANC_W+h];
   }
  }
  int count=0;freeN=0;
  ll crossO=0,crossP=0;
  for(int i=L;i<H;i++)if(!group[i]){
   int u=s.p[i];
   int code=int(left[u>>6]>>(u&63)&1)+2*int(right[u>>6]>>(u&63)&1);
   if(code==3)return false;
   group[i]=code;
   if(code==1)order[count++]=u;
   freeN+=code==0;
  }
  ++open;
  for(int j=0;j<n;j++)order[count+j]=core[j];
  int k=count+n;
  for(int i=L;i<H;i++)if(group[i]==0||group[i]==2)order[k++]=s.p[i];
  fill_n(flat,freeN+2,0);fill_n(slope,freeN+2,0);
  for(int i=0;i<n;i++)position(w,core[i],0,freeN,L+count+i,true);
  int a=0,b=count+n,t=0;
  for(int i=L;i<H;i++){
   int u=s.p[i];
   if(group[i]==3)continue;
   if(group[i]==1){
    position(w,u,0,t,L+a,true);position(w,u,t+1,freeN,L+a+t,false);a++;
   }else if(group[i]==2){
    position(w,u,0,t,L+b,false);position(w,u,t+1,freeN,L+b-t,true);b++;
   }else{
    position(w,u,0,t,L+b,false);position(w,u,t+1,freeN,L+a+t,false);b++;t++;
   }
  }
  Move d;double credit=0;
  auto add=[&](int u,int v,int sign){
   uint32_t e=junction[u][v];
   d.dGi+=sign*int(e&524287);d.dEi+=sign*int(e>>19);
   if(relief.strength)credit+=sign*double(relief.rebate[u][v]);
  };
  ll out=s.PO[L];
  for(int i=0;i<=k;i++){
   int u=i<k?order[i]:last;
   add(i?order[i-1]:first,u,1);
   add(i?s.p[L+i-1]:first,i<k?s.p[L+i]:last,-1);
   if(i==k)break;
   d.dC+=(out-s.PO[s.pos[u]])*PIN[u];out+=O[u];
   if(i<count+n)crossO+=O[u],crossP+=PIN[u];
  }
  int old=w.total?w.prefix[H]-w.prefix[L]:0;
  int at=-1,diff=0,c0=0,c1=0;
  double room=coins[r.next()&4095]/invT*(mode&1024?.15:mode&2048?1.8:1.);
  double best=-1.e20;
  auto consider=[&](int m){
   ++pivots;
   c0+=flat[m];c1+=slope[m];
   int paid=c0+c1*m;
   if((mode&65536)&&((open%53)==1||checked<200))verify(s,w,m,d,paid,credit);
   if(paid>=1000000||s.cost+d.dC>B||(!d.dGi&&!d.dEi&&!d.dC))return;
   double g=deltaF(s,d,1,price)-pressure*(paid-old)+((mode&4096)?0.:credit);
   if(g+room<=0)return;
   if(!(mode&8192))g+=(mode&16384?.92:.32)*shock[r.next()&65535]/invT;
   if(g>best)at=m,best=g,diff=paid-old;
  };
  consider(0);
  int lp=first,rp=core[n-1];a=0;b=count+n;t=0;
  for(int i=L;i<H;i++){
   int u=s.p[i];
   if(group[i]==3)continue;
   if(group[i]==1){lp=u;a++;crossO-=O[u];crossP-=PIN[u];continue;}
   if(group[i]==2){rp=u;b++;crossO+=O[u];crossP+=PIN[u];continue;}
   int lv=order[a],rv=b+1<k?order[b+1]:last;
   add(lp,lv,-1);add(lp,u,1);add(u,lv,1);
   add(rp,u,-1);add(u,rv,-1);add(rp,rv,1);
   d.dC+=O[u]*crossP-PIN[u]*crossO;
   lp=u;b++;consider(++t);
  }
  if(at<0)return false;
  vector<int>q;assemble(s,at,q);
  int z=0;
  for(int i=0;i<N;i++)z+=s.at(s.pos[q[i]]+1)!=(i+1<N?q[i+1]:-1);
  ++accepted;changes+=z;peak=max(peak,long(z));forced+=freeN+n<H-L;
  s.init(q);
  if(!w.freeAll){Move m;m.a=L;m.c=H-1;w.update(s,m,diff);}
  tide.record(s);
  double record=BEST_F;
  if(!w.total)offerBest(s);
  if(BEST_F>record+1.e-12)++records;
  return true;
 }
} gate;
