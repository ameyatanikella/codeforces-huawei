 int entry=atoi(envs("ENTRY","1")),cuts=atoi(envs("BREAK","0")),tease=atoi(envs("PARTIAL","1"));
 double opening=atof(envs("OPEN",".0")),lean=atof(envs("LEAN",".0")),nearby=atof(envs("NEAR",".0"));
 Mask fixed,openAll;
 int endOf[M],alt[M];
 unsigned bits[M];
 void directions(const State&s,RNG&rng,int l,int r,bool rev){
  int m=r-l,t=m;bits[0]=0;
  fixed={};
  for(int j=m-1;j>=0;j--){
   int x=rev?r-j:l+j;
   endOf[j]=t;
   if(!j||brk[x-1])fixed.mark(j),t=j;
  }
  openAll=prefix(m);
  double best=1e30;int pivot=-1;
  for(int j=m-1;j>=0;j--){
   if(endOf[j]==j+1)best=1e30,pivot=-1;
   else{
    int k=rev?r-j-1:l+j+1,x=s.p[k-1],y=s.p[k];
    double z=net.byArc[x][y]-.035*shock[rng.next()&65535];
    if(z<best)pivot=j+1,best=z;
   }
   alt[j]=pivot;
  }
  for(int j=0;j<m;j++)bits[j+1]=bits[j]^key[j];
 }
 // Check jobs against remaining predecessors, true window and all
 // external deadlines, shortening the contiguous suffix at the first stop.
 int reach(const Line&t,const Mask&a,int i,int e,int at,int expires)const{
  Mask rest=a;
  for(int h=i;h<e;h++){
   auto&z=job[h];int u=at+h-i;
   if(z.early>u||z.late<u||(z.pred&rest)){e=h;break;}
   rest.del(h);
  }
  if(e==i||at+e-i<=expires)return e;
  Mask q=t.due;
  while(q){
   int u=dueOrder[q.pop()],v=job[u].late;
   if(v>=at+e-i)break;
   if(u<i||u>=e)return max(i,i+v-at);
  }
  return e;
 }
