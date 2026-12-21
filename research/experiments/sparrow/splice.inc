// Let common anchors retain their mutual order. Differences in the gaps
// flanking them are connected whenever the same vertex moves between two
// gaps. Each component can be copied as a whole without duplicates.
struct Splice{
 int a[507],b[507],l[507],f[507],id[507],comp[507],cnt[507],next[507],last[507],tail[507],comb[507];
 int find(int k){return f[k]==k?k:f[k]=find(f[k]);}
 int count=0,segments=0,evals=0,valid=0,wins=0,agents=0,small=0,giant=0,crossed=0;
 bool mix(State&s,const int16_t*q,RNG&r,int mode){
  int m=0;
  for(int k=0;k<N;++k){
   int p=s.pos[q[k]],j;
   if(!m||tail[m-1]<p)j=m++;else j=lower_bound(tail,tail+m,p)-tail;
   tail[j]=p;l[j]=k;next[k]=j?l[j-1]:-1;
  }
  if(m==N)return false;
  int k=l[m-1];
  for(int i=m;i;i--){a[i]=s.pos[q[k]];b[i]=k;k=next[k];}
  a[0]=b[0]=-1;a[m+1]=b[m+1]=N;
  for(int i=0;i<=m;i++){
   f[i]=i;cnt[i]=0;last[i]=-1;
   for(int j=a[i]+1;j<a[i+1];j++)id[s.p[j]]=i;
  }
  for(int i=0;i<=m;i++)for(int j=b[i]+1;j<b[i+1];j++){
   int h=find(i),p=find(id[q[j]]);
   if(h!=p)f[h]=p;
  }
  int c=0,largest=0;
  for(int i=0;i<=m;i++){
   int h=find(i),x=a[i+1]-a[i]-1;
   if(x||b[i+1]>b[i]+1){
    if(last[h]<0)comp[c++]=h;
    next[i]=last[h];last[h]=i;
    cnt[h]+=x;largest=max(largest,cnt[h]);
   }
  }
  ++count;agents+=N-m;segments+=c;giant+=largest;
  if(c==1&&! (mode&32))return false;
  auto P=s.p;auto Y=P;double high=s.F();double initial=high;
  last[m+1]=-1;
  fill_n(comb,m+1,0);
  if(mode&1)for(int i=1;i<c;i++)swap(comp[i],comp[r.range(i+1)]);
  if(mode&2)sort(comp,comp+c,[&](int u,int v){return cnt[u]<cnt[v];});
  int tries=mode&8?min(1<<min(c,7),80):0;
  int opened=0;
  for(int ix=0;ix<c+tries;ix++){
   int h=ix<c?comp[ix]:comp[0];
   if(ix<c&&(mode&4)&&cnt[h]<2)continue;
   if(ix<c)comb[h]^=1;else{
    int rnd=c<=6?ix-c:r.next();
    for(int j=0;j<c;j++)comb[comp[j]]=j<31?(rnd>>j&1):int(r.next()&1);
   }
   ++evals;
   int u=0;bool ok=true;
   for(int i=0;i<=m;i++){
    if(comb[f[i]]){
     for(int j=b[i]+1;j<b[i+1];++j)P[u++]=q[j];
    }else for(int j=a[i]+1;j<a[i+1];++j)P[u++]=s.p[j];
    if(i<m)P[u++]=s.p[a[i+1]];
   }
   if(u!=N)abort();
   ll cost=fullCost(P);
   double F=cost<=B?scoreF(P):-1e100;
   if(F>high+1e-12&&validOrder(P)){
    ++valid;high=F;Y=P;opened++;
    if(ix<c&&(mode&16))comb[h]^=1;
   }else if(ix<c)comb[h]^=1;
  }
  if(high>initial+1.e-12){
   s.init(Y);offerBest(s);wins++;return true;
  }
  return false;
 }
 void solve(State&s,RNG&r,int mode,double stop){
  int step=(mode&64)?20:(mode&128)?1:5;
  int start=net.n-1;
  if(mode&256)start=net.n*3/4;
  for(int i=start;i>=0&&elapsed()<stop;i-=step)mix(s,net.p[i],r,mode);
 }
 void print(){fprintf(stderr,"%d %d %d %d %d %d %d %d\n",count,agents,segments,giant,evals,valid,wins,crossed);}
} splice;
