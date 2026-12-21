#define main fit_teacher_main
#include "fit.cpp"
#undef main
using Batch=vector<Point>;
using Groups=vector<Batch>;
double value(const Point&p,int mode){
 if(!p.success)return -.002*min(p.micros,10.f);
 if(mode==0)return 1.;
 if(mode==1)return 1.+.6*p.kept+min(7.f,p.length)*.12;
 if(mode==2)return .75+min(1.5f,p.gain/max(.04f,p.x[2]));
 return 1./(.7+.30*p.micros);
}
void train(const Groups&g,Linear&m,const vector<int>&cols,int kind){
 vector<Point>pairs;
 for(auto&v:g){
  // One comparison with a successful candidate for each unsuccessful
  // top choice. Keep the converse in the design so the offset cancels.
  auto e=max_element(v.begin(),v.end(),[&](auto&a,auto&b){return value(a,kind)<value(b,kind);});
  if(!e->success)continue;
  int used=0;
  for(auto&p:v){
   if(&p==&*e)continue;
   if(value(*e,kind)<=value(p,kind)+.035)continue;
   Point d{};d.x[0]=1.;
   for(int j=1;j<38;j++)d.x[j]=e->x[j]-p.x[j];
   d.success=1.;
   pairs.push_back(d);
   for(int j=1;j<38;j++)d.x[j]=-d.x[j];
   d.success=0;
   pairs.push_back(d);
   if(++used==2)break;
  }
 }
 if(pairs.empty())abort();
 m.fit(pairs,cols,1.25,[](const Point&p){return p.success;});
}
void report(const Groups&g,const Linear*m){
 double win=0,won2=0,gain=0,size=0,eff=0,cost=0,k=0,x=0,ch=0;
 for(auto&v:g){
  vector<int>ix(v.size());iota(ix.begin(),ix.end(),0);
  if(m)stable_sort(ix.begin(),ix.end(),[&](int a,int b){return m->prob(v[a])>m->prob(v[b]);});
  auto&p=v[ix[0]];double best=0;
  for(auto&t:v)best=max(best,double(t.success));
  win+=p.success;won2+=max(p.success,v[ix[1]].success);
  ch+=ix[0]!=0;x+=best;gain+=p.gain;cost+=p.micros;
  size+=p.success*p.length;eff+=p.success*p.kept;k+=1.;
 }
 printf("groups %d first %.5f two %.5f oracle %.5f change %.4f gain %.5f cost %.4f links %.5f kept %.5f\n",int(k),win/k,won2/k,x/k,ch/k,gain/k,cost/k,size/k,eff/k);
}
int main(int argc,char**argv){
 bool test=false;
 Groups trainSet,testSet;
 for(int i=1;i<argc;i++){
  if(string(argv[i])=="--"){test=true;continue;}
  FILE*f=fopen(argv[i],"rb");if(!f)abort();
  Point p;
  while(fread(&p,sizeof p,1,f)==1){
   int n=int(p.finalOK);if(n<2||n>7||!p.valid)abort();
   Batch v(n);v[0]=p;
   if(fread(&v[1],sizeof p,n-1,f)!=size_t(n-1))abort();
   for(int j=0;j<n;j++){
    if(v[j].base!=p.base||v[j].undone!=float(j))abort();
    for(float x:v[j].x)if(!isfinite(x))abort();
   }
   (test?testSet:trainSet).push_back(move(v));
  }
  fclose(f);
 }
 printf("train %zu test %zu\n",trainSet.size(),testSet.size());
 if(trainSet.empty()||testSet.empty())return 1;
 report(testSet,nullptr);
 vector<int>full{0,4,5,6,7,8,10,11,12,13,14,15,18,19,20,21,22,23,24,25,26,27,28,29,30,32,33,34,36,37};
 vector<int>basic{0,4,5,6,7,8,10,11,12,13,14,15,18,28,29,30,32,33,36,37};
 vector<int>shortlist{0,4,5,6,7,10,11,12,14,18,29,32};
 vector<int>quick{0,4,5,6,7,8,10,12,18,32};
 int id=0;
 for(auto&cols:{full,basic,shortlist,quick})for(int m=0;m<4;m++){
  Linear q;
  train(trainSet,q,cols,m);
  printf("fit %d ",id++);
  q.show("coefficients");
  report(testSet,&q);
  fflush(stdout);
 }
 return 0;
}
