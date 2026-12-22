  // Keeping a move requires keeping the previous writer of every tail
  // it touched. A minimum cut selects the best closed family of moves.
  if(q<next||total<6)return false;
  next=q+(mode&2?4096:mode&4?32768:12288);
  int age=min(total,mode&8?480:mode&16?60:176);
  if(mode&4096)age=min(age,11);
  int from=total-age;
  int source=age,sink=age+1;
  Dinic flow0(age+2);
  int prev[505];fill_n(prev,N+1,-1);
  GRAPH
  for(int i=0;i<age;i++){
   auto &x=ring[(from+i)%M];
   double gain=x.improvement;
   if(!(mode&64))gain+=(1.-price)*x.dc*INV_B-pressure*x.charge;
   if(mode&32)gain+=.5*(1.-coins[r.next()&4095])/invT;
   if(gain>0)flow0.add(source,i,gain);
   else flow0.add(i,sink,-gain);
   WEIGHT
   int old=-1;
   for(int j=0;j<x.n;j++){
    int &p=prev[x.a[j].u];
    if(p>=0&&p!=old){
     flow0.add(i,p,1e12);
     EDGE
    }
    old=p;p=i;
   }
  }
  flow0.flow(source,sink);
  int edits=0;
  copy_n(succ0,N+1,temp);
  for(int i=age-1;i>=0;i--)if(flow0.lvl[i]<0){
   auto &x=ring[(from+i)%M];
   for(int j=0;j<x.n;j++){
    auto &a=x.a[j];
    UNDO
    temp[a.u]=a.old;
   }
   ++edits;
  }
  VERIFY
  if(!edits)return false;
