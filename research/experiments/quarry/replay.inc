 static constexpr int frames=15360;
 short pool[frames][505];
 double merit[frames],stamp[frames],first=.283;
 int debt[frames],count=0;
 State base;
 void filmstrip(const State&s,const WindowPenalty&w,double f){
  if(f<first||count>=frames)return;
  stamp[count]=f;
  merit[count]=s.F()/scal;
  debt[count]=w.total;
  copy_n(s.p.data(),N,pool[count++]);
  first+=(.985-.283)/frames;
 }
 void choose(int rule){
  net.n=0;
  int start=0;
  if(rule==4)start=max(0,count-3840);
  if(rule==5)start=count/2;
  int use=min(3840,count-start);
  for(int i=0;i<use;i++){
   int a=start+(count-start)*i/use,b=start+(count-start)*(i+1)/use;
   int best=a;double high=-1e100;
   for(int j=a;j<b;j++){
    double v=merit[j]-.10*debt[j];
    if(rule==1)v=merit[j]-.75*debt[j];
    if(rule==2||rule==3){
     int diff=0;uint64_t h=0,g=0;
     auto p=i?net.p[i-1]:pool[0];
     auto q=pool[min(count-1,b)];
     for(int k=0;k<N;k++){
      h^=net.key[pool[j][k]]^net.key[p[k]];
      g^=net.key[pool[j][k]]^net.key[q[k]];
      diff+=h&&g;
     }
     v+=(rule==2?.20:.014)*diff;
    }
    if(rule==6)v=merit[j]-.018*debt[j];
    if(rule==0||rule==7)v=-j;
    if(v>high){best=j;high=v;}
   }
   copy_n(pool[best],N,net.p[net.n++]);
   if(rule==7){fix(net.p[i],i&1);fix(net.p[i],!(i&1));}
  }
 }
 void replay(){
  if(count<700||base.p.empty())return;
  for(int rule=-1;rule<8;rule++){
   State t=base;
   double begin=elapsed();
   if(rule>=0)choose(rule);
   double mid=elapsed();
   net.solve(t,mid+2.);
   fprintf(stderr,"same %d %d %.8f %.6f %.6f %.5f\n",rule,count,100.*(exp(t.F())-exp(base.F()))/max(1.,U),mid-begin,elapsed()-mid,stamp[count-1]);
  }
 }
