 void inspect(Reference&e){
  e.extra[0]+=missing0<=1;e.extra[1]+=missing0<=2;e.extra[2]+=missing0<=4;e.extra[3]+=missing0<=8;
  bool contiguous=true,binary=true,small=true,near=true,weak=true,both=true;
  int diff[506]={},id=-1;
  for(int k:e.need)if(k>left0&&k<right0&&!brk[k-1]){
   int a=starts0[k],b=ends0[k];near&=min(k-a,b-k)==1;
   weak&=k==suggest0[k];both&=min(k-a,b-k)==1||k==suggest0[k];
   if(a==id){binary=false;continue;}id=a;
   int lo=N,hi=-1;
   for(int j=a;j<b;j++)lo=min(lo,e.back[j]),hi=max(hi,e.back[j]);
   contiguous&=hi-lo+1==b-a;
   small&=(hi-lo+1==b-a&&b-a<=4);
   ++diff[lo];--diff[hi];
  }
  e.extra[4]+=contiguous;e.extra[5]+=small;e.extra[6]+=binary;
  e.extra[7]+=near;e.extra[8]+=weak;e.extra[9]+=both;
  int pending=0,h=0;for(int k=left0;k<right0;k++)pending=max(pending,h+=diff[k]);
  for(int z=0;z<4;z++)e.extra[10+z]+=pending<=z+1;
  e.extra[14]+=missing0;
 }
 int starts0[505],ends0[505],suggest0[505],missing0,left0,right0;
 void newBoundaries(const State&s,int l,int r){
  left0=l;right0=r;
  for(int a=l;a<r;){
   int b=a+1;while(b<r&&!brk[b-1])b++;
   int weak=-1;double f=1.e9;
   for(int k=a+1;k<b;k++){
    int x=s.p[k-1],y=s.p[k];
    double z=net.byArc[x][y];
    if(f>z)f=z,weak=k;
   }
   for(int k=a;k<b;k++)starts0[k]=a,ends0[k]=b,suggest0[k]=weak;
   a=b;
  }
 }
