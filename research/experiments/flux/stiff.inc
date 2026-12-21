struct Lists{
 static constexpr int D=24;
 int cand[2][M][D],cnt[2][M];
 double row[M],col[M];
 bool active[M][M];
 int maskBefore[M][M];
 void build(){
  for(int u=0;u<n;u++)for(int v=0;v<n;v++)
   active[u][v]=u!=v&&!before[v][u]&&max(low[u],low[v]-1)<=min(high[u],high[v]-1);
  for(int pass=0;pass<6;pass++){
   for(int i=0;i<n;i++){
    double first=-2.,second=-2.;
    for(int j=0;j<n;j++){
     int u=pass&1?j:i,v=pass&1?i:j;
     if(!active[u][v])continue;
     double h=utility[u][v]-(pass&1?row[j]:col[j]);
     if(h>first)second=first,first=h;else second=max(second,h);
    }
    double&price=(pass&1?col[i]:row[i]);
    price=.5*price+.28*first+.22*second;
   }
  }
  for(int side=0;side<2;side++)for(int i=0;i<n;i++){
   pair<double,int>b[M];int m=0;
   for(int j=0;j<n;j++){
    int u=side?j:i,v=side?i:j;
    if(!active[u][v])continue;
    int a=max(low[u],low[v]-1),z=min(high[u],high[v]-1);
    auto tax=[&](int t){return model.charge[u][t]+model.charge[v][t+1];};
    while(a<z){int mid=(a+z)>>1;if(tax(mid)<tax(mid+1))z=mid;else a=mid+1;}
    double r=utility[u][v]-.76*(side?row[u]:col[v])-.32*tax(a)/Prices::scale;
    b[m++]={-r,j};
   }
   int len=cnt[side][i]=min(D,m);
   partial_sort(b,b+len,b+m);
   for(int j=0;j<len;j++)cand[side][i][j]=b[j].second;
  }
 }
} nearList;
// Round time-labelled matchings by scheduling complete chains whenever a
// release date, precedence edge or tight deadline permits the whole chain.
struct Consensus{
 int votes[M][M],seen=0,earliest[M],latest[M],placed[M];
 Plan plans[10];double middle[M];
 void setup(double stop){
  int rounds=clamp(integer("STEPS",4),1,10);
  do{
   Plan&h=plans[seen];
   model.solve(h);
   for(int i=0;i<n;i++){votes[i][h.next[i]]++;middle[i]+=h.rank[i];}
   seen++;
  }while(seen<rounds&&sec()<stop);
  for(int i=0;i<n;i++)middle[i]/=seen;
 }
 V pack(int round,Plan &h){
  h=plans[round%seen];
  A head,tail,size,back={},due={},need={},pos;
  struct C{double y;int u,v;};vector<C> list;
  for(int u=0;u<n;u++){
   h.next[u]=n;back[u]=n;earliest[u]=low[u];latest[u]=high[u];
   head[u]=tail[u]=u;size[u]=1;
   due[high[u]]++;need[u]=pred[u].size();pos[u]=-1;
   for(int v=0;v<n;v++)if(votes[u][v])
    list.push_back({double(votes[u][v])/seen+.75*(utility[u][v]-nearList.row[u]-nearList.col[v])-.002*abs(middle[u]-middle[v])+(round?.45:0)*dice.u(),u,v});
  }
  sort(list.begin(),list.end(),[](const C&x,const C&y){return x.y>y.y;});
  int maxWidth=round?4+dice(16):10;
  double density=round?.45*dice.u():.13;
  for(auto e:list){
   int u=e.u,v=e.v;
   if(e.y<density||h.next[u]!=n||back[v]!=n)continue;
   int s=head[u],t=tail[v];
   if(s==v||size[s]+size[v]>maxWidth)continue;
   int l=max(earliest[s],earliest[v]-size[s]),z=min(latest[s],latest[v]-size[s]);
   if(l>z)continue;
   bool legal=true;
   for(int x=s;x<n&&legal;x=h.next[x])for(int y=v;y<n;y=h.next[y])if(before[y][x]){legal=false;break;}
   if(!legal)continue;
   h.next[u]=v;back[v]=u;tail[s]=t;head[t]=s;size[s]+=size[v];
   earliest[s]=l;latest[s]=z;
  }
  V order;order.reserve(n);
  double strength=round?.003+.028*dice.u():.012;
  int last=n;
  // Compute the earliest tight deadlines for each possible size of block.
  for(int k=0;k<n;){
   int slack[M],minDue[M];int val=0;
   for(int t=k;t<n;t++){val+=1-due[t];slack[t]=val;}
   int m=min(n-k,maxWidth);
   for(int s=0;s<m;s++)minDue[s]=n;
   for(int t=n-1;t>=k;t--)if(slack[t]>=0&&slack[t]<m)minDue[slack[t]]=t;
   for(int s=1;s<m;s++)minDue[s]=min(minDue[s],minDue[s-1]);
   int chosen=-1,extent=0;double best=-1e20;
   for(int a=0;a<n;a++)if(!need[a]&&pos[a]<0&&low[a]<=k&&k<=high[a]&&high[a]<=minDue[0]){
    int b=a,q=0,deadlines[32];
    double z=utility[last][a]-nearList.col[a]+(last<n&&h.next[last]==a?.38:0.);
    if(back[a]!=n&&pos[back[a]]<0)z-=.26;
    for(;b<n&&q<m;b=h.next[b]){
     if(k+q<low[b]||k+q>high[b]||pos[b]>=0)break;
     bool ok=true;
     if(need[b])for(int u:pred[b])if(pos[u]<0){ok=false;break;}
     if(!ok)break;
     pos[b]=k+q;
     int idx=q;while(idx&&deadlines[idx-1]>high[b])deadlines[idx]=deadlines[idx-1],idx--;
     deadlines[idx]=high[b];
     double diff=middle[b]-(k+q);
     z-=strength*(diff>0?diff:-diff*.12);
     z+=.13/(1+high[b]-k-q);
     if(q)z+=.19+.1*votes[back[b]][b]/seen;
     q++;
     bool pass=true;
     for(int i=0;i<q;i++)if(deadlines[i]>minDue[q-1-i]){pass=false;break;}
     if(pass&&z>best)best=z,chosen=a,extent=q;
    }
    for(int u=a;q>0;q--,u=h.next[u])pos[u]=-1;
   }
   if(chosen<0)return {};
   for(int i=0;i<extent;i++){
    int u=chosen;
    order.push_back(u);pos[u]=k++;due[high[u]]--;
    for(int v:succ[u])need[v]--;
    last=u;chosen=h.next[u];
   }
  }
  if(objective(order,false)<-1e12)return {};
  return order;
 }
} census;

struct Action{
 int a,b,c,dg,dr,dd;
 I dc;
 double value=-1.e20;
};
struct Engine{
 int a[M+2],loc[M],g,r,over,age[M][M],step=1,tabu=7;
 int bad[M],nb,old[M],out[M],group[M];
 int16_t early[M],late[M];
 I cost,token[M],price[M];
 double tax,beta,edgeW,riskW,fee;
 int chosen=0,inspected=0,strict=0,depth=0,origin;
 int range=integer("CUT",12),size=integer("SIZE",96),ban=integer("BAN",1);
 double threat=realvar("HOT",.07);
 A aim;
 V best;
 double highScore;
 int at(int i){return i<0?n:a[i];}
 void rebuild(int l,int h){
  I c=token[l],p=price[l];
  for(int k=l;k<h;k++){
   int u=a[k];loc[u]=k;
   token[k+1]=c+=len[u];price[k+1]=p+=pin[u];
   early[k]=low[u]-k;late[k]=k-high[u];
  }
 }
 void init(const V&p){
  copy_n(p.begin(),n,a);a[n]=n;rebuild(0,n);
  g=r=over=0;cost=fixedBill;
  for(int k=0;k<n;k++){
   int u=at(k-1),v=a[k];
   g+=gain[u][v];r+=risk[u][v];
   cost+=token[k]*pin[v];over+=max({0,int(early[k]),int(late[k])});
  }
 }
 double exact()const{return log(max(1.e-30,Q+.001*g))-cost*inv-.000002*r;}
 void save(){
  if(over||cost>budget)return;
  double val=exact();if(val<=highScore+1.e-13)return;
  highScore=val;best.assign(a,a+n);
  if(val>record+1.e-13){assert(objective(best)>-1e10);record=val;winner=best;}
 }
 void weak(){
  double best[M];int nodes[M];nb=min(n,1+n/6);
  for(int k=0;k<n;k++){
   int u=a[k],v=a[k+1];nodes[k]=u;
   best[u]=utility[u][v]-nearList.row[u]-nearList.col[v]-.24*max({0,int(early[k]),int(late[k])});
  }
  nth_element(nodes,nodes+nb-1,nodes+n,[&](int u,int v){return best[u]<best[v];});
  copy_n(nodes,nb,bad);
 }
 bool valid(int l,int m,int h){
  if(m-l<=h-m){
   for(int i=l;i<m;i++)for(int j:succ[a[i]])if(loc[j]>=m&&loc[j]<h)return false;
  }else for(int i=m;i<h;i++)for(int j:pred[a[i]])if(loc[j]>=l&&loc[j]<m)return false;
  return true;
 }
 int penalty(int l,int m,int h){
  int d=-over;
  if(!over)d=0;
  else{
   d=0;for(int k=l;k<h;k++)d-=max({0,int(early[k]),int(late[k])});
  }
  int worst=0;
  auto seg=[&](int a,int b,int sh){
   int mx=0,sum=0;
   for(int k=a;k<b;k++){
    int v=max(0,max(early[k]-sh,late[k]+sh));
    mx=max(mx,v);sum+=v;
   }
   worst=max(mx,worst);d+=sum;
  };
  seg(l,m,h-m);seg(m,h,l-m);
  return worst>strict?10000000:d;
 }
 inline void test(int l,int m,int h,Action&take){
  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],z=a[h];
  if(frozen[u]==x||frozen[v]==y||frozen[w]==z)return;
  int dg=gain[u][y]+gain[w][x]+gain[v][z]-gain[u][x]-gain[v][y]-gain[w][z];
  int dr=risk[u][y]+risk[w][x]+risk[v][z]-risk[u][x]-risk[v][y]-risk[w][z];
  I dc=(token[h]-token[m])*(price[m]-price[l])-(token[m]-token[l])*(price[h]-price[m]);
  double q=dg*edgeW-dr*riskW-dc*beta;
  if(q+over*fee<=take.value)return;
  if(age[u][y]>=step||age[w][x]>=step||age[v][z]>=step)return;
  int dd=penalty(l,m,h);
  if(dd>=10000000)return;
  q-=fee*dd;
  if(q>take.value&&valid(l,m,h))take={l,m,h,dg,dr,dd,dc,q};
 }
 inline void propose(Action&take,int root=-1){
  U d=dice.next();
  int side=d>>63;
  int u=root>=0?root:((d>>58&3)==0?bad[((d>>24&65535)*nb)>>16]:int((uint32_t(d)*U(n))>>32));
  int cnt=nearList.cnt[side][u];
  if(!cnt)return;
  int v;int dir=d>>50&1;
  if(!side&&(d>>54&15)<3&&aim[u]<n)v=aim[u];
  else{
   int rank=(((d>>32)&1023)*((d>>43)&1023)*cnt)>>20;
   if(period&&int(d>>36&15)<period){
    Pair r=ranked[side][u][rank];v=r.j;
    if(d>>56&3)dir=r.dir;
   }else v=nearList.cand[side][u][rank];
  }
  if(side)swap(u,v);
  int i=loc[u]+1,j=loc[v];
  if(i==j)return;
  bool right=dir;
  int len=1+int((d>>15&255)*(d>>7&255)*range>>16);
  int k;
  if(i<j)k=right?min(n,j+len):max(0,i-len);
  else k=right?min(i-1,j+len):max(i-len,j+1);
  if(k==i||k==j)return;
  int l=min({i,j,k}),h=max({i,j,k});
  int m=i+j+k-l-h;
  if(low[a[m]]>l+strict||high[a[m]]<l-strict||high[a[l]]<l+(h-m)-strict)return;
  test(l,m,h,take);
 }
 void commit(const Action&q){
  int l=q.a,m=q.b,h=q.c;
  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],z=a[h];
  age[u][x]=age[v][y]=age[w][z]=step+tabu;
  int tmp[M];
  if(m-l<=h-m){
   memcpy(tmp,a+l,4*(m-l));memmove(a+l,a+m,4*(h-m));memcpy(a+l+h-m,tmp,4*(m-l));
  }else{
   memcpy(tmp,a+m,4*(h-m));memmove(a+l+h-m,a+l,4*(m-l));memcpy(a+l,tmp,4*(h-m));
  }
  cost+=q.dc;over+=q.dd;g+=q.dg;r+=q.dr;rebuild(l,h);
  step++;chosen++;save();
 }
 void project(bool reset){
  if(!over)return;
  Plan h;
  for(int k=0;k<n;k++){h.rank[a[k]]=k;h.next[a[k]]=n;}
  h.next[n]=n;
  V v=decode(h,30,0,0,0);
  if(!v.empty()){
   double y=objective(v);
   if(y>highScore){best=v;highScore=y;offer(v);}
   if(reset)init(v);
  }
 }
 // Price a connected series of rotations by the value after the whole
 // series. Each continuation has to reconnect the weakest new boundary.
 int limitDepth=integer("DEPTH",5),fanout=integer("FAN",6);
 double reserve=realvar("RESERVE",.9),decay=realvar("DECAY",.72);
 int totalTry=0,totalOK=0;
 int mark[M];int epoch=0;
 void undo(const Action&q){
  int l=q.a,h=q.c,m=l+h-q.b;
  rotate(a+l,a+m,a+h);
  cost-=q.dc;g-=q.dg;r-=q.dr;over-=q.dd;rebuild(l,h);
  age[at(l-1)][a[l]]=age[a[q.b-1]][a[q.b]]=age[a[h-1]][a[h]]=0;
  step--;chosen--;
 }
 void atGap(Action&pick,int s,int t,int k){
  if(t==k||s==t||s==k||k<0||k>n)return;
  int i=min({s,t,k}),h=max({s,t,k}),m=s+t+k-i-h;
  if(low[a[m]]>i+strict||high[a[m]]<i-strict||high[a[i]]<i+h-m-strict)return;
  test(i,m,h,pick);
 }
 bool grow(const Action&z,double room,double width,int depth){
  int l=z.a,m=z.b,h=z.c;
  int u=at(l-1),v=a[m-1],w=a[h-1],x=a[l],y=a[m],t=a[h];
  auto margin=[&](int i,int j){
   return i==n||j==n?0.:nearList.row[i]+nearList.col[j]-utility[i][j];
  };
  double space=room+z.value;
  double loss=margin(u,y);int root=l;
  double q=margin(v,t);if(q>loss)loss=q,root=h;
  q=margin(w,x);if(q>loss)loss=q,root=l+h-m;
  if(space+reserve*max(0.,loss)<-.12*width||root<=0||root>=n)return false;
  commit(z);edgeW=.001/(max(Q+.001*g,1.)*unit);
  int s=a[root-1],d=a[root];
  Action pick{};pick.a=-1;
  double allowed=depth>1?(.09+.33*width):0.;
  pick.value=-space-allowed;
  int span=fanout;
  for(int i=0;i<span;i++){
   int side=i&1,weak=side?d:s,cnt=nearList.cnt[side][weak];if(!cnt)continue;
   int ix=i<4?(i>>1):dice(min(10,cnt));
   if(ix>=cnt)continue;
   int other=nearList.cand[side][weak][ix],p=loc[other]+side;
   if(p==root)continue;
   // Prefer near ends of both runs, with one long cut for diversification.
   int stride=side?-1:1;
   for(int k=1;k<=4;k++){
    int a=k<=2?k:3+dice(k==3?4:12);if((p-root)*stride<0&&abs(p-root)<=a)continue;
    atGap(pick,p,root,p+stride*a);
    atGap(pick,p,root,root-stride*a);
   }
   if(pick.a>=0&&pick.value+space>0.)break;
  }
  if(pick.a>=0&&pick.value+space>0.){commit(pick);return true;}
  if(depth>1&&pick.a>=0&&grow(pick,space,width*decay,depth-1))return true;
  undo(z);
  return false;
 }

 // Proposal scores include the true bill of crossing the intervening jobs
 // with either endpoint. Refresh small portions of the list incrementally.
 struct Pair{int j,dir;};
 Pair ranked[2][M][24];
 int period=integer("PERIOD",8),rows=integer("ROWS",12);
 int warm=0;
 void update(int side,int u){
  double key[24];int size=0;
  for(int rank=0;rank<nearList.cnt[side][u];rank++){
   int other=nearList.cand[side][u][rank];
   int a0=side?other:u,b0=side?u:other;
   int i=loc[a0],j=loc[b0],prev=at(j-1),next=at(i+1);
   int x=i+(i<j),y=j-(i<j);
   I dt=token[j]-token[i+1],dp=price[j]-price[i+1];
   double cb=inv*(len[b0]*dp-pin[b0]*dt)/unit;
   double ca=inv*(pin[a0]*dt-len[a0]*dp)/unit;
   double placeA=.04*min(15,max({0,low[a0]-y,y-high[a0]}))+.8*clamp(ca,-.3,1.);
   double placeB=.04*min(15,max({0,low[b0]-x,x-high[b0]}))+.8*clamp(cb,-.3,1.);
   double v=utility[a0][b0]-.55*(nearList.row[a0]+nearList.col[b0])-.85*min(placeA,placeB);
   v-=.30*(utility[a0][next]+utility[prev][b0]-nearList.row[prev]-nearList.col[next]);
   v-=.001*abs(i-j)+2*(i+1==j)+.006*rank;
   int pos=size++;
   while(pos&&key[pos-1]<v){key[pos]=key[pos-1];ranked[side][u][pos]=ranked[side][u][pos-1];pos--;}
   key[pos]=v;ranked[side][u][pos]={other,placeB<=placeA};
  }
 }
 int recentC[32];int poolSize=0;
 int degree=integer("WIDTH",3),gear=integer("GEAR",1);
 double floor=realvar("LOW",.07),ceiling=realvar("HIGH",.49),allow=realvar("LINK",.26),pace=realvar("PACE",1.);
 A frozen;
 double keep=realvar("KEEP",.68),baseI=realvar("BASE",.73);
 V search(const V&p,const A&target,double stop,double intensity=1.){
  if(p.empty()||n<3)return p;
  init(p);aim=target;step+=2000;best.clear();highScore=-1.e20;save();
  double t=sec(),duration=max(1.e-7,stop-t);

  double skip=intensity<1?baseI:realvar("TOP",0);
  frozen.fill(-1);
  if(skip>0)for(int k=0;k+1<n;k++)if(aim[a[k]]==a[k+1]&&dice.u()<keep)frozen[a[k]]=a[k+1];
  if(intensity>.9){
   double force=realvar("FORCE",.5);
   for(int i=0;i+1<n;i++)if(census.votes[a[i]][a[i+1]]*4>=census.seen*3&&dice.u()<force)frozen[a[i]]=a[i+1];
  }
  double release=realvar("RELEASE",.52),snapshot=0;
  double samples=min(640.,max(65.,duration*3200));
  int checks=0,distance=integer("DIST",6);
  double amplitude=ceiling,stepGain=realvar("RISE",.12);
  if(period)for(int i=0;i<n;i++)for(int j=0;j<2;j++)update(j,i);
  double acceptance=.04*pow(.036,skip);amplitude=.36*pow(.32,skip);

  while(t<stop){
   double portion=(t-stop+duration)/duration;
   if(portion>=release&&release<1){frozen.fill(-1);release=2.;}
   double f=skip+(1.-skip)*portion;
   if(portion>snapshot){archive.push(a);snapshot+=1./samples;}
   strict=f>.975?0:distance;
   if(!strict&&over)project(true);
   tabu=ban;
   beta=inv/unit*(cost>budget?5.:1.+max(0.,1.1-1.6*f));
   fee=threat*(.4+f*f*f*6.6);
   riskW=.000002/unit;
   if(!(checks&7))weak();
   if(period)for(int j=0;j<rows;j++){
    update(warm/n,warm%n);if(++warm==2*n)warm=0;
   }
   if(!(checks&1))edgeW=.001/(max(Q+.001*g,1.)*unit);
   double target=pace*(.035*pow(.036,f));
   if(gear&&checks%4==3){
    double ratio=acceptance/target;
    amplitude=clamp(amplitude*exp(stepGain*clamp(1.-ratio,-1.,1.)),.012,.77);
   }
   if(!gear)amplitude=floor+(ceiling-floor)*(1-f)*(1-f);
   int count=0;
   double aperture=allow*(.36+1.55*f);
   for(int j=0;j<512;j+=degree){
    Action move;
    move.value=-amplitude-aperture;
    for(int r=0;r<degree;r++)propose(move);
    if(move.value>-amplitude){
     commit(move);count++;
     edgeW=.001/(max(Q+.001*g,1.)*unit);
    }else if(move.value>-amplitude-aperture&&limitDepth){
     totalTry++;
     if(grow(move,amplitude,.79*(1.-f),limitDepth)){count++;totalOK++;}
     edgeW=.001/(max(Q+.001*g,1.)*unit);
    }
   }
   inspected+=512;
   acceptance+=.13*(count/512.-acceptance);
   if(over&&checks%256==255)project(false);
   if(getenv("TRACE")&&!(checks%512))fprintf(stderr,"%.3f t %.5f f %.5f miss %d amp %.4f accept %.4f\n",f,points(exact()),points(highScore),over,amplitude,acceptance);
   checks++;t=sec();
  }
  if(getenv("TRACE"))fprintf(stderr,"chains %d hits %d\n",totalTry,totalOK);
  project(false);if(!best.empty())archive.push(best.data());return best.empty()?p:best;
 }
} engine;
