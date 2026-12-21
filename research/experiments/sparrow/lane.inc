// Estimate safe movement intervals from the present permutation. Stale
// limits only affect proposals. A move always passes the full check.
struct Lanes{
 int mode=0;
 int left[505],right[505];
 bool on=false;
 void reset(){
  mode=atoi(envs("MODE","0"));
  on=false;for(auto &row:succ)on|=!row.empty();
  if(mode&32768)on=true;
 }
 void sample(const State&s){
  for(int v=0;v<N;v++){
   int a=mode&1?0:lo[v],b=mode&1?N-1:hi[v];
   for(int x:pred[v])a=max(a,s.pos[x]+1);
   for(int x:succ[v])b=min(b,s.pos[x]-1);
   left[v]=a;right[v]=b;
  }
 }
 // If u ends a left block and v starts a right block, the length
 // that can move before it hits a conflict is monotone. For a
 // backward join the gap has to include the interfering agents.
 bool direct(const State&s,int u,int v,int i,int j,bool &side,uint64_t dice)const{
  if(!on||mode&2)return true;
  int c=i<=j?0:mode&4?6:2;
  int a=i<=j?j-1-right[u]:left[u]-j+1-c;
  int b=i<=j?left[v]-i:i-1-right[v]-c;
  if((side?b:a)<=0)return true;
  if(mode&8&&(dice&15)<4)return true;
  if((side?a:b)<=0){side=!side;return true;}
  return (mode&16)||(!(mode&32)&&((dice&3)==0));
 }
 bool fit(const State&s,int i,int j,bool side,int &gap)const{
  if(!on||!(mode&64))return true;
  int avail=min(gap, i<j?(side?N-j:i):i-j-1);
  if(i<j){
   int diff=j-i;
   for(int r=1;r<avail;r++){
    int a=side?j+r:i-1-r;
    if(side?a-diff<left[s.p[a]]:a+diff>right[s.p[a]]){gap=r;break;}
   }
  }else{
   int k=side?j+avail:i-avail;
   int r=side?i-1-right[s.p[j]]:left[s.p[i-1]]-j+1;
   if(r>=avail&&r+1<=min(8,i-j-1))gap=r+1;
   if(mode&128){
    int l=0;
    while(l<min(7,gap)){
     int a=side?j+l:i-1-l;
     int need=side?i+l-right[s.p[a]]:left[s.p[a]]-j+1+l;
     if(need>gap){
      if(need>=i-j||need>9)break;
      gap=need;
     }
     l++;
    }
   }
  }
  return true;
 }
 void rank(const State&s,int u,int v,double &a,double &b,double scale)const{
  if(!on||!(mode&256))return;
  int i=s.pos[u]+1,j=s.pos[v];
  int x=i<=j?j-1-right[u]:left[u]-j;
  int y=i<=j?left[v]-i:i-2-right[v];
  double r=mode&512?.07:mode&1024?.48:.235;
  a+=scale*r*min(2.,max(0.,.83+.01*x)*(x>0));
  b+=scale*r*min(2.,max(0.,.83+.01*y)*(y>0));
 }
} lanes;
