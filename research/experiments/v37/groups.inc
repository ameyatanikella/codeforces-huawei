// A class shares one feature. The determinant bonus for r members
// is proportional to log(1+strength*r), with decreasing increments.
// For a given class keep its best r bins. Compare the next marginal
// across classes by visiting all labels in descending unadjusted order.
struct Groups{
 int kind=atoi(envs("FEATURE","2")),depth=atoi(envs("HISTORY","5"));
 double amplitude=atof(envs("REWARD",".073")),strength=atof(envs("SHARE","4"));
 int next[W*(K+8)],cls[W*(K+8)],bonus[W+1];
 void init(double scale){
  for(int i=0;i<=W;i++)bonus[i]=clamp(int(.5+scale*amplitude*log1p(strength/(1+i*strength))),0,155);
 }
 void modify(int*cut,int n,int*count){
  int heads[256],used[W]={};
  fill_n(heads,256,-1);
  for(int a=n-1;a>=0;--a){
   int c=cut[a];next[a]=heads[c];heads[c]=a;
  }
  fill_n(count,256,0);
  for(int c=255;c>=0;--c)for(int a=heads[c];a>=0;a=next[a]){
   int ix=used[cls[a]]++;
   cut[a]+=bonus[min(ix,W)];
   ++count[cut[a]];
  }
 }
} groups;
int category(Line*x,int k,int a){
 auto &e=pool[a];int j=e.src;
 if(groups.kind==1)return j;
 if(groups.kind==2)return e.job;
 if(groups.kind==3)return e.code>>(32-10);
 if(groups.kind==4||groups.kind==5){
  Mask rest=groups.kind==4?x[j].rem:x[j].due;
  rest.del(groups.kind==4?int(e.job):job[e.job].deadline);
  return rest?rest.first():M;
 }
 if(groups.kind==6){
  for(int b=k-1;b>=max(0,k-groups.depth);--b)j=route[b][j].father;
  return j;
 }
 // A sham grouping that depends on creation index alone.
 return a&(W-1);
}
