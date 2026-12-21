// Propose moves on a dynamic partition. Never force a weak internal
// link just because the two jobs were together at an earlier snapshot.
struct Coil{
 int mode,forward[505],backward[505],head[505],tail[505];
 double mark[505];int next[505];
 void scan(const State&s){
  double q[505];
  for(int i=0;i+1<N;i++){
   int a=s.p[i],b=s.p[i+1];unsigned z=junction[a][b];
   double delta=((z&524287)*.001*s.invQG-(z>>19)*2.e-6-res[a]-bid[b])/scal;
   next[a]=b;q[i]=mark[a]=delta+(mode&32?.18:.48)*trust[a]/16.;
  }
  next[s.p.back()]=-1;
  int idx=(N-1)*(mode&8?38:mode&16?74:58)/100;
  nth_element(q,q+idx,q+N-1);
  int start=0;
  for(int i=0;i<N;i++){
   if(i+1==N||mark[s.p[i]]<q[idx]||i-start>=10){
    for(int j=start;j<=i;j++){
     int u=s.p[j];forward[u]=i-j+1;backward[u]=j-start+1;
     head[u]=s.p[start];tail[u]=s.p[i];
    }
    start=i+1;
   }
  }
 }
 int length(const State&s,int i,int j,int gap,int u,int v,bool side)const{
  int h=side?forward[v]:backward[u];
  if(h>1&&(mode&4)){
   if(side?s.pos[tail[v]]!=j+h-1:s.pos[head[u]]!=i-h)h=1;
  }
  if(mode&2)return gap==1?1:h>1?h:2;
  if(mode&128)return gap==1?(h>1?h:1):(h>1?1:2);
  if(gap==1)return h;
  if(side){int b=j+h;return b<N?h+forward[s.p[b]]:h+1;}
  int a=i-h-1;return a>=0?h+backward[s.p[a]]:h+1;
 }
} coil;
