// Flexibly refresh the 24 nominated candidate edges from all legal neighbors.
// Softly account for the cost of either endpoint moving to the other.
static void ballot(const State&s,int u,double mul,double reach,int morph){
 static pair<double,int> t[505];
 int i=s.pos[u],n=0;
 double unit=.001+38*s.invQG;
 for(int v=0;v<N;v++){
  if(weight[u][v]<-1e5)continue;
  int j=s.pos[v],x=WindowPenalty::distance(v,i+(i<j)),y=WindowPenalty::distance(u,j-(i<j));
  ll p=s.PP[j]-s.PP[i+1],o=s.PO[j]-s.PO[i+1];
  if(j<i)p+=PIN[v]+PIN[u],o+=O[v]+O[u];
  ll a=PIN[u]*o-O[u]*p,b=O[v]*p-PIN[v]*o;
  if(j<i)a+=ll(PIN[u])*O[v]-ll(O[u])*PIN[v],b+=ll(PIN[u])*O[v]-ll(O[u])*PIN[v];
  double v1=a*INV_B+unit*min(y*.08,.65),v2=b*INV_B+unit*min(x*.08,.65);
  double price=clamp(min(v1,v2),-.28*unit,unit);
  if(morph==1)price=max(price,0.);
  if(morph==2)price=min(unit,unit*.07*min(x,y));
  double value=weight[u][v]-alpha*bid[v]-mul*price-reach*unit*abs(i-j)/N;
  t[n++]={-value,v};
 }
 int e=min(24,n);
 if(e){
  nth_element(t,t+e-1,t+n);iter_swap(t,min_element(t,t+e));
  for(int k=0;k<e;k++)preferred[u][k]=t[k].second;
 }
}
