static int verifySplit(){
 vector<int> a(N);
 for(int&v:a)v=readInt()-1;
 State s;s.init(a);
 RNG r(440377+N);
 static Exchange z;z.init(s,r);Cover&c=z.c;
 int checked=0,good=0,groups=0,block=0,large=0,first=0;
 for(int it=0;it<450;it++){
  int n=it%2?1:1+2*r.range(13);
  int x[38],y[38],u=r.range(N+1);
  for(int j=0;j<n;j++){
   x[j]=j%3==0?r.range(N+1):u;y[j]=u=r.range(N+1);
   if(!j&&!(it%6))x[j]=0;if(j==1&&it%6==0)y[j]=N;
   c.toggle(x[j],y[j]);
  }
  if(z.label()==2){
   ++groups;
   for(int h=0;;h=c.right[h]){
    c.prepareSplit(h,z.part);
    for(int test=0;test<37;test++){
     int j=test==0?0:test==1?N:r.range(N+1);
     if(c.to[j]!=j||z.group(j)==z.part[h])continue;
     ++checked;large+=c.edges>=10;block+=c.insertBlock;first+=j==0||j==N;
     int code=c.splice(j);ll dc=c.change;
     c.toggle(h,j);int ref=c.evaluate();
     if((!ref)!=(!code)||(!code&&dc!=c.change)||((ref==4)!=(code==4))){
      fprintf(stderr,"Bad split it %d cut %d y %d ref %d actual %d ref cost %lld calc %lld part %d\n",it,h,j,ref,code,c.change,dc,c.insertBlock);abort();
     }
     if(!code){
      ++good;auto p=c.path();
      if(!validOrder(p)||fullCost(p)!=dc+s.cost)abort();
     }
     c.toggle(h,j);
    }
    if(h==N)break;
   }
  }
  while(n--){c.toggle(x[n],y[n]);}
  if(c.edges!=2||c.gain||c.risk)abort();
 }
 printf("%d %d %d %d %d %d\n",groups,checked,good,block,large,first);return 0;
}
