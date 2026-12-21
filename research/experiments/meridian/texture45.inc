// Estimate the spacing of good alternatives and the magnitude of
// reordering charges before the walk. Normalize all costs in log units.
struct Texture{
 double width=0,pressure=0,gain=0,error=0,mix=0,head=0,scant=0;
 double flux=0,slack=0,crush=0,demand=0,sparse=0,light=0;
 void measure(){
  double scale=.001+38./QG_EST;
  double po=0,pp=0,num=0,nw=0,amount=0,rankGap=0,load=0;
  for(int i=0;i<N;i++)po+=O[i],pp+=PIN[i];
  pressure=(anchorCost+.5*po*pp)*INV_B;
  slack=anchorCost*INV_B;
  for(int i=0;i<N;i++){
   double r=0,g=0,g2=0,r2=0,s=0,s2=0;
   auto &row=preferred[i];
   int n=row.size();
   double charge=0,peak=-1e7,highest=peak;
   if(n>4){
    for(int v:row){
     double a=sv(i,v)/QG_EST/scale,b=.002*rv(i,v)/scale;
     g+=a;g2+=a*a;r+=b;r2+=b*b;s+=a-b;s2+=(a-b)*(a-b);
     peak=max(peak,a-b);highest=max(highest,(weight[i][v]-alpha*bid[v])/scale);
     charge+=min(1.,tax[i][v]/scale);
    }
    gain+=sqrt(max(0.,g2/n-(g/n)*(g/n)));
    error+=sqrt(max(0.,r2/n-(r/n)*(r/n)));
    mix+=sqrt(max(0.,s2/n-(s/n)*(s/n)));
    head+=peak-s/n;
    int k=min(n-1,9);
    double tail=(weight[i][row[k]]-alpha*bid[row[k]])/scale;
    rankGap+=highest-tail;
    load+=charge/n;
    ++nw;
   }
   width+=hi[i]-lo[i];
   if(hi[i]-lo[i]<N/8)scant++;
   demand+=succ[i].size();
   for(int v:succ[i])crush+=max(0.,double(O[i])*PIN[v]-double(O[v])*PIN[i])*INV_B;
   for(int v=0;v<i;v++)if(!isAnc(i,v)&&!isAnc(v,i)){
    double d=abs(O[i]*PIN[v]-O[v]*PIN[i])*INV_B;
    amount+=d;num+=1;
   }
  }
  sparse=num/(.5*N*(N-1));
  width/=N*double(N);scant/=N;demand/=N;
  nw=max(1.,nw);
  gain/=nw;error/=nw;mix/=nw;head/=nw;
  flux=amount;light=load/nw;
  gap=rankGap/nw;
 }
 double gap=0;
} texture;
