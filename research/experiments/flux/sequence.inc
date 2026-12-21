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
   int stride=p>root?1:-1;
   for(int k=1;k<=4;k++){
    int a=k<=2?k:3+dice(k==3?4:12);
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
