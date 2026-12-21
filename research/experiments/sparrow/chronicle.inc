struct Chronicle{
 int parent[505][16],slot=0;
 void index(){
  for(int u=0;u<N;u++)fill_n(parent[u],16,-1);
  for(int u=0;u<N;u++)for(int t=0;t<recent.count;t++){
   int v=recent.next[u][t];if(v>=0)parent[v][t]=u;
  }
 }
 struct Trio{int i,j,k;};
 int moves(const State&s,int g,Trio *dest,int opt){
  if(recent.count<4)return 0;
  const int u=s.p[g-1],v=s.p[g];
  int m=0,l=0,r=0,old[4],out[4],t=slot;
  auto send=[&](int i,int j,int k){
   if(i<j?(k<i||k>j):(k>j&&k<i))dest[m++]={i,j,k};
  };
  if(++slot>=recent.count)slot=0;
  auto add=[&](int i,int j,int t){
   int a=s.p[i-1],b=s.p[j];
   int h=i-1,k=j+1;
   if(opt&4)h=max(0,i-coalBwd[a]),k=min(N,j+coalFwd[b]);
   else{
    while(h&&recent.next[s.p[h-1]][t]==s.p[h]&&i-h<16)h--;
    while(k<N&&recent.next[s.p[k-1]][t]==s.p[k]&&k-j<16)k++;
   }
   send(i,j,k);send(i,j,h);
  };
  int each=opt&8?4:2;
  for(int z=0;z<recent.count;z++){
   t=(t+1==recent.count?0:t+1);
   int a=parent[v][t],b=recent.next[u][t];
   if(a==u||b==v)continue;
   int i=a==-1?-1:s.pos[a]+1,j=b==-1?-1:s.pos[b];
   if(i==-1&&j==-1)continue;
   bool p=l<each&&a!=-1&&i!=g+1,q=r<each&&b!=-1&&j+1!=g;
   for(int x=0;x<l;x++)if(old[x]==a)p=false;
   for(int x=0;x<r;x++)if(out[x]==b)q=false;
   if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)send(g,j,i);
   if(p){old[l++]=a;add(i,g,t);}
   if(q){out[r++]=b;add(g,j,t);}
   if(l>=each&&r>=each)break;
  }
  return m;
 }
} chronicle;
