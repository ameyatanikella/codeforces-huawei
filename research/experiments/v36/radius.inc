 // For each target prefix track distance to any one observed prefix of
 // equal size, the first containing recorded prefix, and the last subset.
 void radius(const State&s){
  load(s);
  copy_n(s.p.data(),N,net.p[net.n]);
  int together[505][505]={},common[505][505]={};
  for(int i=0;i<net.n;i++)for(int j=0;j<N;j++){
   int y=net.p[i][j];common[j][y]++;
   if(j)together[net.p[i][j-1]][y]++;
  }
  for(auto&e:ref){
   int target[505],at[505],dist[505],refdist[505],larger[505],smaller[505],shell[505],runs[505],baseRuns[505],early[505],delay[505],incoming[505],occupied[505];
   for(int k=0;k<N;k++){
    int u=target[k]=s.p[e.p[k]];
    at[u]=k;
    smaller[k]=larger[k]=dist[k]=shell[k]=runs[k]=early[k]=delay[k]=N;
    incoming[k]=k?together[target[k-1]][u]:net.n;
    occupied[k]=common[k][u];
   }
   for(int i=0;i<=net.n;i++){
    auto row=net.p[i];
    int slot[507],where[505],last=0,pieces=0,slack=0,extra=0;
    slot[0]=slot[N+1]=N;
    for(int j=0;j<N;j++)slot[j+1]=at[row[j]],where[row[j]]=j;
    for(int j=0;j<e.r;j++){
     int u=target[j],z=where[u];
     if(z>j)extra++;
     if(slot[j+1]<j)extra--;
     slack=max(slack,z+1);
     while(last<N&&slot[last+1]<=j)last++;
     pieces+=1-int(slot[z]<j)-int(slot[z+2]<j);
     if(j+1<e.l)continue;
     if(extra<0||last>j+1||slack<=j||pieces<=0)abort();
     dist[j]=min(dist[j],extra);
     smaller[j]=min(smaller[j],j+1-last);
     larger[j]=min(larger[j],slack-j-1);
     shell[j]=min(shell[j],slack-last);
     runs[j]=min(runs[j],pieces-int(slot[1]<=j));
     early[j]=min(early[j],z-last+1);
     if(z<last)early[j]=0;
     delay[j]=min(delay[j],abs(j-z));
     if(i==net.n)refdist[j]=extra,baseRuns[j]=pieces-int(slot[1]<=j);
    }
   }
   for(int j=e.l;j<e.r;j++)printf("%d %d %d %.12f %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",e.occurrences,e.l,e.r,e.gain,j,dist[j],refdist[j],smaller[j],larger[j],shell[j],runs[j],baseRuns[j],early[j],delay[j],incoming[j],occupied[j],e.p[j]-j,net.n);
   puts("END");
  }
 }
