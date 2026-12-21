// Weighted-completion relaxation. For a mandatory arc a -> b the
// multiplier increases a's weight and reduces b's. The missing constant
// has no effect on the difference between a contraction and a free list.
struct Contraction {
 int mode=0;
 double o[505],p[505],so[506],sp[506],pivot[505];
 int order[505];
 double left(double a,double b){
  int l=0,r=N;
  while(l<r){
   int k=(l+r)>>1,i=order[k];
   if(p[i]*a>o[i]*b)l=k+1;else r=k;
  }
  return so[l]*b-sp[l]*a;
 }
 void compute(bool flip,double w){
  auto &arcs=flip?pred:succ;
  vector<double> tolls;
  for(int i=0;i<N;i++){
   o[i]=flip?PIN[i]:O[i];p[i]=flip?O[i]:PIN[i];
   // Positive job sizes are needed for the projection metric.
   o[i]=max(o[i],.001);order[i]=i;
   tolls.resize(tolls.size()+arcs[i].size());
  }
  // Dual coordinate ascent for weighted isotonic projection.
  if(!(mode&1))for(int iter=0;iter<24;iter++){
   int k=0;double moved=0;
   for(int i=0;i<N;i++)for(int j:arcs[i]){
    double step=(o[i]*p[j]-o[j]*p[i])/(o[i]+o[j]);
    double d=max(-tolls[k],step);
    tolls[k++]+=d;p[i]+=d;p[j]-=d;moved+=abs(d);
   }
   if(moved<1e-7)break;
  }
  if(mode&2)for(int i=0;i<N;i++)p[i]=.58*p[i]+.42*(flip?O[i]:PIN[i]);
  sort(order,order+N,[&](int i,int j){return p[i]/o[i]>p[j]/o[j];});
  for(int k=0;k<N;k++){
   int i=order[k];so[k+1]=so[k]+o[i];sp[k+1]=sp[k]+p[i];
   pivot[i]=so[k]*p[i]-sp[k]*o[i];
  }
  for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){
   // Both left() and the two pivots include the same internal
   // contribution -abs(cross), so it cancels by subtraction.
   double cross=o[i]*p[j]-o[j]*p[i];
   double v=max(0.,left(o[i]+o[j],p[i]+p[j])-pivot[i]-pivot[j]);
   if(flip)cross=-cross;
   tax[i][j]+=w*(v+max(0.,cross));
   tax[j][i]+=w*(v+max(0.,-cross));
  }
 }
 void run(){
  double f=(mode&4)?1.:(mode&8)?.32:.68;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(tax[i][j]<100)tax[i][j]*=1-f;
  double w=INV_B*f*(mode&16?.42:mode&32?1.87:1.);
  if(!(mode&128))compute(false,mode&64?w:.5*w);
  if(!(mode&64))compute(true,mode&128?w:.5*w);
 }
} contractCost;
