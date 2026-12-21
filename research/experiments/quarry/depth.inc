 short original[3840][505],extra[3840][505];
 bool available[3840];int newSamples=0;
 State before;
 void remember(int i){
  copy_n(net.p[i],N,original[i]);
  available[i]=failed.depth>=0;
  if(available[i]){
   copy_n(failed.order,N,extra[i]);++newSamples;
   if(!(i&1))copy_n(extra[i],N,net.p[i]);
  }
  failed.depth=-1;failed.best=-1e30;
 }
 void recount(){
  if(!net.n||before.p.empty())return;
  for(int k=0;k<=8;k++){
   int slots=0;
   for(int i=0;i<net.n;i++){
    bool use=available[i]&&
      (k==1?!(i&1):k==2?!(i&3):k==3?(i&3)!=3:k==4?true:k==5?i>net.n*.6&&!(i&1):
       k==6?i<net.n*.6&&!(i&1):k>=7&&i>0&&i<net.n-1);
    if(use&&k>=7){
     int lost=0,added=0;
     uint64_t a=0,b=0,x=0,y=0;
     for(int j=0;j<N;j++){
      uint64_t l=net.key[net.p[i-1][j]],r=net.key[original[i+1][j]];
      a^=net.key[original[i][j]];b^=net.key[extra[i][j]];x^=l;y^=r;
      if(a!=b){lost+=a!=x&&a!=y;added+=b!=x&&b!=y;}
     }
     use=k==7?(!lost&&added):added>=lost*2+1;
    }
    copy_n(use?extra[i]:original[i],N,net.p[i]);slots+=use;
   }
   State q=before;double t=elapsed();
   net.solve(q,t+2.);
   fprintf(stderr,"test %d %d %d %.9f %.6f\n",k,newSamples,slots,100*(exp(q.F())-exp(before.F()))/max(U,1.),elapsed()-t);
  }
 }
