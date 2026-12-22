 RNG rr{6283107};
 int marks[505]={},generation=0;
 void pick(const State&s,int count,int style){
  ++generation;
  int n=0;
  auto insert=[&](int k){
   if(k<0||k>N||marks[k]==generation||n>count)return false;
   marks[k]=generation;b[n++]=k;return true;
  };
  auto loss=[&](int k){
   if(!k||k==N)return 0.;
   int x=s.p[k-1],y=s.p[k];
   return res[x]+bid[y]-sv(x,y)*s.invQG+.002*rv(x,y);
  };
  auto weak=[&](int x,int y,int trials){
   int v=x+rr.range(y-x+1);double w=loss(v);
   for(int k=1;k<trials;k++){
    int p=x+rr.range(y-x+1);
    if(loss(p)>w)v=p,w=loss(v);
   }
   return v;
  };
  int root=weak(1,N-1,(style&4)?1:9);
  insert(root);
  int r=style&32?24:style&64?N:N/5+1;
  int left=max(0,root-r),right=min(N,root+r);
  if(style&16){
   int k=clamp(root-count/2,0,N-count);
   for(int i=k;i<=k+count;i++)insert(i);
  }
  for(int j=0;n<=count&&j<45;j++){
   int t=b[rr.range(n)],k=-1;
   if((style&1)&&n<=(count+2)/2)k=weak(left,right,4);
   else if((style&2)&&n>=(count+1)/2){
    int h=rr.range(2)?1:-1;
    k=t+h*(1+rr.range(1+rr.range(6)));
   }else if(rr.range(2)&&t>0&&PREFN[s.p[t-1]]){
    int u=s.p[t-1];k=s.pos[PREF[24*u+rr.range(min(PREFN[u],6))]&65535];
   }else if(t<N&&nr[s.p[t]]){
    int v=s.p[t];k=s.pos[invQ[v][rr.range(min(nr[v],6))]]+1;
   }
   if(k<left||k>right)k=weak(left,right,style&4?1:4);
   if(!insert(k)||n>count)continue;
   if(style&8){
    int off=rr.range(2)?1:-1;
    insert(k+off*(1+rr.range(3)));
   }
  }
  if(n<=count){
   int a=rr.range(N+1);
   for(int i=0;n<=count&&i<=N;i++)insert((a+i)%(N+1));
  }
  m=n-1;
  sort(b,b+n);
 }
