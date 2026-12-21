 void constrain(const State&s,int l,int r,bool rev){
  int L=r-l;
  fill_n(seats,L,Mask{});
  for(int i=0;i<units;i++){
   Job&b=job[i];
   int lo0=max(0,b.early),hi0=min(L-b.len,b.late);
   int left=pi[i],right=pi[i];
   auto test=[&](int u,int x){
    if(net.bySlot[x][u]>=threshold)return true;
    for(int k=1;k<=around;k++){
     if(x>=k&&net.bySlot[x-k][u]>=threshold)return true;
     if(x+k<N&&net.bySlot[x+k][u]>=threshold)return true;
    }
    return false;
   };
   for(int t=lo0;t<=hi0;t++){
    bool keep=abs(t-pi[i])<=stay;
    if(!keep){
     int base=rev?r-1-t:l+t;
     keep=test(b.from,base);
     if(keep&&(policy&16)&&b.len>1)keep=test(b.last,base+(rev?-1:1)*(b.len-1));
     if(keep&&(policy&32))for(int j=1;j+1<b.len&&keep;j++)keep=test(s.p[rev?b.to-1-j:b.at+j],base+(rev?-j:j));
    }
    if(keep){seats[t].mark(i);left=min(left,t);right=max(right,t);}
   }
   if(policy&8)b.early=left,b.late=right;
  }
 }
