k='    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));'
assert k in s
s=s.replace(' void solve(State&s,double stop,int offset=0){','''
 void lattice(const State&s,int mode,int lag){
  int place[505],bucket[528],buf[505],tmp[505];
  for(int n0=0;n0<n;n0++){
   int offset=((n0*7+13)%19)-9;
   auto row=p[n0];
   if(mode==4){
    int band=lag,start[505],delta=(n0*13)%band;
    for(int j=0;j<=N/band+1;j++)start[j]=max(0,j*band-delta);
    for(int j=0;j<N;j++){
     int v=row[j];tmp[start[(s.pos[v]+delta)/band]++]=v;
    }
   }else{
    bool join=n0&1;
    if(mode==1||mode==3)offset=0;
    if(mode==1||mode==2){
     auto other=p[min(n-1,n0+1+n0%lag)];
     for(int j=0;j<N;j++)place[other[j]]=j;
    }else copy_n(s.pos.data(),N,place);
    fill_n(bucket,N+20,0);
    for(int j=0;j<N;j++){
     int t=place[row[j]]+offset;
     int k=9+(join?min(j,t):max(j,t));
     buf[j]=k;bucket[k+1]++;
    }
    for(int j=1;j<N+19;j++)bucket[j]+=bucket[j-1];
    for(int j=0;j<N;j++)tmp[bucket[buf[j]]++]=row[j];
   }
   copy_n(tmp,N,row);
  }
 }
 void solve(State&s,double stop,int offset=0){''')
if tag=='lattice':
 s=s.replace(k,'''    if(net.n){
     State entry=cur;
     net.solve(cur,tm+4);
     double t1=elapsed(),f1=BEST_F;State win=BEST;
     static int16_t sample[3840][505];
     memcpy(sample,net.p,sizeof(sample));
     for(int mode:{0,1,2,3,4,5}){
      cur=BEST=win;BEST_F=f1;
      double start=elapsed();
      memcpy(net.p,sample,sizeof(sample));
      net.lattice(cur,mode,mode==4?32:mode==5?2000:64);
      net.solve(cur,start+4);
      fprintf(stderr,"op %d %.8f %.6f\\n",mode,100*(exp(BEST_F)-exp(f1))/U,elapsed()-start);
     }
    }'''.replace('State entry=cur;', ''))
 s=s.replace('if(mode==1||mode==2){','if(mode==1||mode==2||mode==5){')
else:
 s=s.replace(k,'''    if(net.n){
     net.solve(cur,min(TL*.91,tm+TL*.042));
     net.lattice(cur,atoi(envs("MODE","0")),64);
     net.solve(cur,min(TL*.965,elapsed()+TL*.055));
    }''')
