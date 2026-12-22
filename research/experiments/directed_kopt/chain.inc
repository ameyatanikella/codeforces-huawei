 // A chain can be grown in either direction. Each link selects an untouched
 // cut y. Its exposed end becomes the next open end. The other end of the
 // alternating chain stays fixed. The cover can contain several cycles.
 double kick=.24,prob=.055,credit=.15;
 int len=0;
 bool chain(int root,bool rev){
  int path[L];int n=1;path[0]=root;
  int x=root;used[root]=1;
  int pieces=label();
  double heat=kick*(.3+gen->uni()*1.4),bound=margin*(.55+gen->uni());
  double sum=0;
  ++stats.starts;
  while(n<min(N+1,depth)){
   int hole=rev?root:x,u=c.out[hole],v=c.in[c.to[hole]];
   int pick=-1;double key=-1e33,paid=0;
   ++ticks;
   auto tryNext=[&](int y,bool close){
    if(used[y]||marks[y]==ticks)return;
    marks[y]=ticks;
    int a=c.out[y],b=c.in[y];
    int l=rev?a:u,h=rev?v:b,m=rev?u:a,t=rev?b:v;
    if(q.cost[l][h]>1e6)return;
    bool join=pieces>1&&group(y)!=part[hole];
    double gain=q.price(a,b)-q.price(l,h);
    if(pieces==2&&join&&q.cost[m][t]<1e6){
     c.toggle(hole,y);
     ++stats.closed;
     if(raw()>-.55+threshold/q.unit)test(0);
     c.toggle(hole,y);
    }
    if(close||n+1==depth||(!join&&pieces>2))return;
    double step=gain-fee*q.gap[l][h];
    double value=step+heat*gen->uni()+credit*join;
    if(value>key)pick=y,key=value,paid=gain;
   };
   auto&row=rev?q.prev[v]:q.next[u];
   for(int j=0;j<min(row.m,degree);j++)
    tryNext(rev?c.tail(row.at[j]):c.head(row.at[j]),false);
   for(int p:{x,root})for(int d:{-1,1,-2,2}){
    int y=p+d;if(y>=0&&y<=N)tryNext(y,false);
   }
   if(pieces==2){
    auto&row=rev?q.next[u]:q.prev[v];
    for(int j=0;j<min(row.m,degree);j++)
     tryNext(rev?c.head(row.at[j]):c.tail(row.at[j]),true);
   }
   if(!proposed.empty()||pick<0||(n>2&&sum+paid< -bound))break;
   sum+=paid;
   used[pick]=1;path[n++]=pick;
   c.toggle(hole,pick);x=pick;
   pieces=label();++stats.steps;
   if(pieces>1){
    ++stats.multi;
    if(pieces<=repair&&sum> -bound&&gen->uni()<prob){
     patch(pieces,3,2);
     if(!proposed.empty())break;
     label();
    }
   }
  }
  len=n;
  for(int j=n-1;j>=1;j--){
   c.toggle(rev?root:path[j-1],path[j]);used[path[j]]=0;
  }
  used[root]=0;
  return !proposed.empty();
 }
 // Factor a donor path into disjoint alternating cycles. A full cycle
 // changes all its links at once. Two or more cycles can be sampled
 // together. Only after the whole exchange do we attempt a reconnection.
 template<class U> bool combine(const U&p,double fraction){
  int target[L],changed[L],a[L],b[L],m=0;bool seen[L]={};
  int prev=N;
  for(int j=0;j<=N;j++){
   int v=j<N?p[j]:N;
   target[c.tail(prev)]=c.head(v);prev=v;
  }
  auto finalize=[&](){
   if(m){
    ++stats.elite;
    int pieces=label();
    if(pieces==1)test(1);
    else if(pieces<=repair)patch(pieces,5,3);
   }
   while(m>0){--m;c.toggle(a[m],b[m]);}
  };
  for(int r=0;r<=N;r++)if(!seen[r]&&target[r]!=r){
   bool take=fraction<=0||gen->uni()<fraction;
   int x=r;
   do{
    seen[x]=true;int y=target[x];
    if(take&&y!=r){a[m]=x;b[m]=y;++m;c.toggle(x,y);}
    x=y;
   }while(x!=r);
   if(fraction<=0)finalize();
  }
  finalize();
  return !proposed.empty();
 }
 void begin(State&s,RNG&r,int rounds=15,double local=.65,double mix=.2){
  init(s,r);q.build(s,rounds,local,mix);
 }
 int improve(State&s,RNG&r,double stop){
  int k=0;
  while(elapsed()<stop){
   int root=r.range(N+1);
   if(chain(root,r.range(2))){
    bool win=commit(s);
    if(win)++k;
    init(s,r);
   }
  }
  return k;
 }
};
