// Keep the deferred continuations along a descent ranked together.
// When a branch loses, unwind only as far as the first selected
// alternative. Values to the left of that point no longer apply.
struct BranchQueue{
 int mode=0,left=0,choice=0;
 double values[24],high,phase=0;
 void start(int depth){
  left=mode&1?1:mode&2?4:2;
  if((mode&4)&&phase<.40)left=1;
  choice=0;high=-1.e50;
  fill_n(values,depth+1,-1.e50);
 }
 void save(int d,double rank,double best,double margin,const Move&b,const Move&a){
  values[d]=-1.e50;
  if(!b.b||!left)return;
  double x=rank;
  if(mode&8)x+=.48*(margin-rank);
  if(mode&16)x+=.56*(rank-best);
  if(mode&32)x+=scal*.008*d;
  if(mode&64)x-=scal*.013*d;
  if(mode&128)x-=scal*.046*((a.a==b.a)+(a.b==b.b)+(a.c==b.c));
  if(mode&256)x+=scal*.15*(a.a!=b.a&&a.c!=b.c);
  if((mode&512)&&x<-extension*.51-.058*scal)return;
  values[d]=x;
  if(x>high)choice=d,high=x;
 }
 bool take(int d){
  if(left<=0||choice!=d)return false;
  --left;
  high=-1.e50;choice=0;
  values[d]=-1.e50;
  if(left>0){
   for(int i=prevDepth;i>d;i--)if(values[i]>high)choice=i,high=values[i];
  }
  return true;
 }
} pending;
