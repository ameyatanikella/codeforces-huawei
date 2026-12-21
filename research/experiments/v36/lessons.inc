 struct Change{double slot,link,gain,risk,turn,energy,base;};
 struct Counter{
  Change q[2][W];
  void init(){q[0][0]={};}
  void advance(int k,int j,int p,Change c){
   auto&r=q[k&1][p];
   q[1-(k&1)][j]={r.slot+c.slot,r.link+c.link,r.gain+c.gain,r.risk+c.risk,r.turn+c.turn,r.energy+c.energy,r.base+c.base};
  }
 } check;
 struct Sample{float f[44];};
 Reference*active=nullptr;int trace=0;
 FILE*lessons=nullptr;RNG sample{252244};
 Change addinfo(const Line&t,int i,int l,int r,bool rev){
  int v=t.last;auto&z=job[i];int a=job[v].last,b=z.from,old=job[i?i-1:units].last;
  auto link=[&](int a,int b){return rev?net.byArc[b][a]:net.byArc[a][b];};
  auto edge=[&](int a,int b){return rev?junction[b][a]:junction[a][b];};
  double u=link(a,b)-link(old,b),pm=net.bySlot[rev?r-1-t.tm:l+t.tm][b]-net.bySlot[rev?r-1-pi[i]:l+pi[i]][b];
  uint32_t x=edge(a,b),y=edge(old,b);
  double gain=(int(x&524287)-int(y&524287))*slope/unit,risk=(int(y>>19)-int(x>>19))*.000002/unit;
  return {pm,u,gain,risk,double(a!=old),value[v][i],double(t.tm!=pi[i])};
 }
 Sample describe(Line*x,int m,int k,const Ed&c,int l,int r,bool rev){
  const Line&t=x[c.src];int v=t.last,j=c.job;
  Change h=addinfo(t,j,l,r,rev);auto&a=check.q[k&1][c.src];
  Mask mask=t.rem;mask.del(j);
  auto&b=job[j];int at=t.tm+b.len;
  int tail=mask.b?127-__builtin_clzll(mask.b):63-__builtin_clzll(mask.a);
  int head=mask.first();
  int dir=rev?-1:1;int base=rev?r-1:l;
  auto arc=[&](int i,int z){int u=job[i].last,b=job[z].from;return rev?net.byArc[b][u]:net.byArc[u][b];};
  auto freq=[&](int i,int y){return net.bySlot[base+dir*y][job[i].from];};
  double first=arc(v,j),slot=freq(j,t.tm);
  double gapPrice=0,gapVolume=0,gapDelay=0,runScore=0,needBack=0,bonus=0,bonus2=0;
  int u=j,top=0,firstDue=1000,npen=0,tm=at,peak=0,far=0;
  double next=-2.,hop=-2.,cost=0,charg=0;
  int touched=0,margin=1000;
  bool firstPiece=true,can=false;
  for(int i=head;i<=tail;i++){
   if(!mask.has(i))continue;
   auto&z=job[i];
   firstDue=min(firstDue,z.late-at);
   if(i==m-1)far=m;
   auto test=max(0,max(tm-z.late,z.early-tm));
   npen+=test>0;peak=max(peak,test);
   if(i!=u+1){
    gapPrice+=max(-1.,value[u][i]);runScore+=value[u][i];
    gapVolume+=abs(pi[i]-tm);gapDelay+=abs(z.len);
    needBack+=arc(i?i-1:m,i);
    bonus+=value[u][i]>-.45;bonus2+=value[u][i]>-.05;
    touched++;
   }
   if(z.early<=at&&at<=z.late&&!(z.pred&mask)){
    next=max(next,value[j][i]);hop=max(hop,value[j][i]-(cost*z.o-charg*z.p)*INV_B/unit);
    if(i==j+1)can=true;
   }
   firstPiece=false;cost+=z.p;charg+=z.o;tm+=z.len;u=i;
  }
  if(u+1!=m){gapPrice+=max(-1.,value[u][m]);runScore+=value[u][m];touched++;}
  Mask gone={~mask.a&prefix(m).a,~mask.b&prefix(m).b};
  top=gone.b?127-__builtin_clzll(gone.b):63-__builtin_clzll(gone.a);
  auto g0=[](double x){return log(1+abs(x));};
  double f[]={
   c.raw,double(c.groups),h.energy,c.raw-t.value-h.energy,first,slot,
   a.link+h.link,a.slot+h.slot,a.gain+h.gain,a.risk+h.risk,a.turn+h.turn,a.energy+h.energy,a.base+h.base,
   h.link,h.slot,h.risk,h.gain,h.turn,
   double(k+1-head),g0(pi[k+1]-pi[head]),g0(max(0,top-head)),g0(at-pi[j+1]),g0(firstDue),
   double(firstDue==0),double(npen),g0(peak),g0(gapVolume),g0(gapDelay),gapPrice,runScore,needBack,bonus,bonus2,
   next,hop,double(can),double(j+1<m&&mask.has(j+1)),value[j][head],double(touched),
   g0(b.len),g0(tm-at),double(b.late==t.tm),double(b.early==t.tm),double(head==k+1)
  };
  static_assert(sizeof(f)==44*sizeof(double));Sample e;copy_n(f,44,e.f);return e;
 }
 void compare(Line*x,int m,int k,int num,int aim,int l,int r,bool rev,int rank0,bool delivered){
  if(num<=1)return;
  int rank[W*(K+M/2+3)],end=min(num,2*width);
  int start[256]={};
  for(int a=0;a<num;a++)++start[cutbin[a]];
  int offset=0;for(int i=255;i>=0;i--){int v=start[i];start[i]=offset;offset+=v;}
  for(int a=0;a<num;a++)rank[start[cutbin[a]]++]=a;
  auto y=describe(x,m,k,pool[aim],l,r,rev);
  for(int t=0;t<7;t++){
   int index=t==0?0:t==1?min(width-1,end-1):sample.range(end),i=rank[index];
   if(i==aim)continue;
   auto z=describe(x,m,k,pool[i],l,r,rev);
   float info[]={float(active->gain),float(active->occurrences),float(trace),float(k),float(rank0),float(index),float(delivered),float(num)};
   fwrite(info,4,8,lessons);
   for(int j=0;j<44;j++)z.f[j]=y.f[j]-z.f[j];
   fwrite(z.f,4,44,lessons);
  }
 }
