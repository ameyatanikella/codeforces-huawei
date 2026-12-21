 // Optimize neighboring intervals together. Their internal deltas
 // separate, and the only shared term is the crossing edge.
 int links,reach,periods,chains=0,complex=0;
 struct Edit{
  Change op;
  int first,last,parent,count;
  double local,best;
 };
 bool ribbon(){
  int q=dice.pick(n-1)+1;
  if(menu.nweak&&dice.pick(3))q=min(n-1,route.pos[menu.weak[dice.pick(menu.nweak)]]+1);
  int nsec=links;
  int l[6]={};
  l[0]=max(0,q-reach);l[1]=q;l[2]=min(n,q+reach);
  for(int i=2;i<nsec;i++){
   int r=l[i]+3+dice.pick(reach);
   if(r>n){nsec=i;break;}
   l[i+1]=r;
  }
  Edit pool[4][92];int size[4];
  auto v=[&](int a,int b){return cash(edge[a][b],route.slope);};
  for(int i=0;i<nsec;i++){
   int start=l[i],end=l[i+1],last=route.left(end),first=route.id[start];
   int count=1;
   auto *p=pool[i];p[0]={{},first,last,-1,0,0,0};
   auto put=[&](int a,int b,int c){
    Change h=route.make(a,b,c);
    if(!route.assess(h,dist,1e90,fee)||!route.precedes(h))return;
    int u=a==start?route.id[b]:first,w=c==end?route.left(b):last;
    double d=route.upper(h,price)-h.violation*fee;
    if(a==start)d+=v(route.left(a),first)-v(route.left(a),u);
    if(c==end)d+=v(last,route.id[c])-v(w,route.id[c]);
    if(d< -2.7*unit)return;
    p[count++]={h,u,w,-1,1,d,0};
   };
   if(i==0){
    for(int b=end-1;b>start;b--)for(int a=b-1;a>=max(start,b-5);a--)put(a,b,end);
   }else if(i+1==nsec){
    for(int b=start+1;b<end;b++)for(int c=b+1;c<=min(end,b+5);c++)put(start,b,c);
   }else{
    for(int b=start+1;b<end;b++)put(start,b,end);
   }
   size[i]=count;
   for(int j=0;j<count;j++){
    auto&x=p[j];double old=v(route.left(start),first);
    x.best=-1.e100;int use=0;
    for(int t=0;t<(i?size[i-1]:1);t++){
     int u=i?pool[i-1][t].last:route.left(start);
     double y=v(u,x.first)-old+(i?pool[i-1][t].best:0.);
     if(y>x.best){x.best=y;x.parent=t;use=i?pool[i-1][t].count:0;}
    }
    x.best+=x.local;x.count+=use;
    if(x.op.b)x.best+=.21*temperature*gumbel[dice.bits()&16383];
   }
  }
  double best=-1e90;int at=-1;
  for(int k=0;k<size[nsec-1];k++){
   auto&x=pool[nsec-1][k];if(!x.count)continue;
   double y=x.best+v(x.last,route.id[l[nsec]])-v(route.left(l[nsec]),route.id[l[nsec]]);
   if(y>best)at=k,best=y;
  }
  if(at<0)return false;
  double coin=temperature*exponential[dice.bits()&4095];if(best+coin<-.7*temperature)return false;
  Change acts[4];int m=0;double val=coin;
  for(int i=nsec;i-->0;){
   Edit &e=pool[i][at];at=e.parent;
   if(!e.op.b)continue;
   auto h=route.make(e.op.a,e.op.b,e.op.c);h.violation=e.op.violation;
   val+=route.delta(h,price)-fee*h.violation;
   acts[m++]=h;route.move(h);
  }
  if(val>0){chains++;complex+=m>1;return true;}
  while(m)route.undo(acts[--m]);
  return false;
 }
