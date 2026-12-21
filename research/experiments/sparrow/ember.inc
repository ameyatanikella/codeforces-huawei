// Development data. Record early occupancy in accepted-move time,
// distinguishing recurrence from short bursts or survival in one run.
// No labels from external evaluations enter the search.
struct Ember{
 struct Stat{
  int time=0,first=0,live=0,last=0,peak=0,run=0,count=0;
  int seen[6]={};
 };
 Stat data[505][505];short next[505];int steps=0;
 int n=0;
 void remove(int i,int v){
  if(v<0||v>=N)return;
  auto &q=data[i][v];q.last=steps;
  int len=steps-q.live;
  q.time+=len;q.live=0;q.peak=max(q.peak,len);
 }
 void mark(const State&s,double t){
  if(t>.207)return;
  if(!steps)fill_n(next,N,-1);
  steps++;
  int epoch=t<.015?0:t<.041?1:t<.075?2:t<.116?3:t<.16?4:5;
  for(int j=0;j<N;j++){
   int a=s.p[j],v=s.at(j+1);
   if(next[a]==v)continue;
   remove(a,next[a]);next[a]=v;
   if(v<0)continue;
   auto &q=data[a][v];
   if(!q.first)q.first=steps,++n;
   q.count++;q.live=steps;q.seen[epoch]++;
  }
 }
 void finish(const State&s){
  if(!steps||s.p.empty())return;
  ++steps;for(int i=0;i<N;i++)remove(i,next[i]);
  auto path=getenv("TRIAL_FILE");if(!path)return;
  FILE*f=fopen(path,"wb");if(!f)abort();
  int z[]={N,steps,n};
  fwrite(z,sizeof(int),3,f);
  // Save the first normal orientation, regardless of later reversals.
  int top1=0,covered=0;
  for(int i=0;i<N;i++){
   int u=s.p[i],v=s.at(mirrored?i-1:i+1);
   if(v<0)continue;
   covered+=data[u][v].count>0;
   bool win=true;
   for(int t=0;t<N;t++)if(data[u][t].time>data[u][v].time)win=false;
   top1+=win;
  }
  for(int i=0;i<N;i++)for(int v=0;v<N;v++){
   auto &q=data[i][v];if(!q.count)continue;
   int row[14]={i,v,q.first,q.last,q.time,q.peak,q.count,q.live};
   copy_n(q.seen,6,row+8);
   fwrite(row,sizeof(int),14,f);
  }
  fprintf(stderr,"ember %d %d %d %d %d\n",N,steps,n,covered,top1);
  fclose(f);
 }
} ember;
