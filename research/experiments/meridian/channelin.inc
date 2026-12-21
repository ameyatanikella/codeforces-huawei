static void inward(const State&s){
 double z=channel.rec,w=INV_B*z;
 prepareIncoming();
 for(int v=0;v<N;v++){
  int j=s.pos[v];double best[12];
  for(int t=0;t<nr[v];t++){
   int u=invQ[v][t],i=s.pos[u],b=s.at(i+1);
   double x=(sv(u,v)*s.invQG-.002*rv(u,v))*z,r=x-z*(res[u]+bid[v]);
   double lost=b<0?0.:(sv(u,b)*s.invQG-.002*rv(u,b)-res[u]-bid[b])*z;
   int dv=WindowPenalty::distance(v,i+(i<j)),du=WindowPenalty::distance(u,j-(i<j));
   double cu=(PIN[u]*(s.PO[j]-s.PO[i])-O[u]*(s.PP[j]-s.PP[i]))*w;
   double cv=(PIN[v]*(s.PO[i+(i<j)]-s.PO[j])-O[v]*(s.PP[i+(i<j)]-s.PP[j]))*w;
   double q=channel.predict(s,u,v,r,x,lost,tax[u][v]*z,du,dv,cu,cv,true);
   double key=(1.-channel.ratio)*(weight[u][v]-alpha*res[u])*z+channel.ratio*.08*q-(b==v?.38:0.);
   int k=t;
   while(k&&best[k-1]<key){best[k]=best[k-1];invQ[v][k]=invQ[v][k-1];--k;}
   best[k]=key;invQ[v][k]=u;
  }
 }
}
