// Learn from the end of the whole chain. A reply from the first step
// alone may be a provisional bridge that later steps tear down.
struct Witness {
 struct Entry{short target,end;};
 struct Ring{
  Entry r[6];int n=0;
  void save(int k,int h){
   if(n&&r[0].target==k){r[0].end=h;return;}
   int j=1;while(j<n&&r[j].target!=k)++j;
   if(j>=n&&n<6)j=n++;
   if(j>5)j=5;
   for(;j;j--)r[j]=r[j-1];
   r[0]={short(k),short(h)};
  }
 } links[2][505];
 int mode=0,width=2;
 double until=.95,begin=.1;
 int active=0;
 void write(const State&s,int a,int b){
  if(a<0||b<0)return;
  int y=s.at(s.pos[a]+1),x=s.at(s.pos[b]-1);
  if(y==b)return;
  if(mode&1){
   links[mirrored][a].save(y,x);
   links[!mirrored][b].save(x,y);
  }
  if(mode&2){
   links[mirrored][a].save(b,-2);
   links[!mirrored][b].save(a,-2);
  }
 }
 inline void store(const State&s,int depth,const int *a,const int *b){
  if(!active)return;
  write(s,a[0],b[0]);write(s,a[1],b[1]);write(s,a[2],b[2]);
  for(int l=depth;l<=prevDepth;l++){
   auto x=tails[l];auto y=heads[l];
   write(s,x[0],y[1]);write(s,x[1],y[2]);write(s,x[2],y[0]);
   if(!(mode&16))continue;
   for(int k=0;k<3;k++)write(s,x[k],y[k]);
  }
 }
 int options(const State&s,int g,Chronicle::Trio*list,int n)const{
  if(!active)return n;
  auto add=[&](int i,int j,int k){
   if(k<0||k>N||i==j||i==j+1||k==i||k==j||n>=62)return;
   if(i<j?(i<k&&k<j):(k<j||k>i))return;
   list[n++]={i,j,k};
  };
  for(int side=0;side<2;side++){
   int ix=side?s.p[g]:s.p[g-1];
   const Ring&row=links[side^mirrored][ix];
   for(int t=0,kept=0;t<row.n&&kept<width;t++){
    auto f=row.r[t];
    if(f.target<0)continue;
    int i=side?s.pos[f.target]+1:g,j=side?g:s.pos[f.target];
    if(i==j||i==j+1)continue;
    kept++;
    if(f.end!=-2){
     int k=side?(f.end<0?N:s.pos[f.end]):(f.end<0?0:s.pos[f.end]+1);
     add(i,j,k);
    }
    if(mode&4){add(i,j,i-1);add(i,j,j+1);}
    if(mode&8){add(i,j,i-coalBwd[s.p[i-1]]);add(i,j,j+coalFwd[s.p[j]]);}
   }
  }
  return n;
 }
} witness;
