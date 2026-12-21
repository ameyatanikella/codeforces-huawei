 // Earliest still-available index, subject to the first saturated deadline.
 // The order already respects every dependency. A nonready vertex has
 // an earlier predecessor with an earlier release and a tighter deadline.
 int projects=0,legalized=0;
 void project(bool rev,bool inject){
  if(!route.debt)return;
  ++projects;
  int p[M],deadline[M],due[M]={},release[M],head[M],link[M];
  U alive[8]={};
  fill_n(head,n,-1);
  for(int k=0;k<n;k++){
   auto &x=job[route.id[rev?n-k-1:k]];
   release[k]=rev?n-1-x.hi:x.lo;deadline[k]=rev?n-1-x.lo:x.hi;
   ++due[deadline[k]];link[k]=head[release[k]];head[release[k]]=k;
  }
  // Maintain the tightest possible cut incrementally. Removing a job
  // with deadline d decreases the slack only for cuts strictly before d.
  int slack[M],total=0,cut=n;
  for(int i=0;i<n;i++){total+=due[i];slack[i]=i+1-total;if(!slack[i])cut=min(cut,i);}
  for(int k=0;k<n;k++){
   for(int a=head[k];a>=0;a=link[a])alive[a/64]|=U(1)<<(a%64);
   if(cut<k){cut=k;while(cut<n&&slack[cut])++cut;}
   int v=-1;
   for(int b=0;b*64<n&&v<0;b++){
    U z=alive[b];while(z){
     int w=b*64+__builtin_ctzll(z);
     if(deadline[w]<=cut){v=w;break;}
     z&=z-1;
    }
   }
   if(v<0||deadline[v]<k)return;
   alive[v/64]&=~(U(1)<<(v%64));
   p[rev?n-k-1:k]=route.id[rev?n-v-1:v];
   for(int j=k+1;j<deadline[v];j++)if(!--slack[j])cut=min(j,cut);
  }
  Result q;
  if(!q.evaluate(p))return;
  ++legalized;
  if(q.score>answer.score)answer=q;
  if(inject&&count<limit){save(count++,p);next+=step;}
 }
