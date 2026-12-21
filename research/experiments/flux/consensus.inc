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
