};
vector<Row> load(string name){
 FILE*f=fopen(name.c_str(),"rb");assert(f);
 vector<Row> out;Row x;
 while(fread(&x,sizeof(x),1,f)==1){
  for(auto a:x)assert(isfinite(a));
  out.push_back(x);
 }
 fclose(f);return out;
}
void evaluate(const vector<Row>&d,Fit&model,int method){
 double aver=0,head=0,tail=0,auc=0,sq=0;
 int n=0;
 for(int i=0;i<int(d.size());){
  int j=i;vector<pair<double,double>> vals;
  double y=0;int m=0;
  do{
   auto&r=d[j];
   double h=method==-3?r[13]:method==-2?r[0]:method==-1?r[5]:model.logit(r);
   double x=r[36];y+=x;
   vals.emplace_back(h,x);m++;
   j++;
  }while(j<int(d.size())&&d[j][39]!=1);
  i=j;
  if(m<30||y<.1||y+.1>m)continue;
  sort(vals.begin(),vals.end());
  double up=0,low=0,success=0,neg=0;
  for(int a=0;a<m;){
   int b=a;double pos=0;
   while(b<m&&vals[b].first==vals[a].first)pos+=vals[b++].second;
   success+=pos*(neg+.5*(b-a-pos));
   neg+=b-a-pos;
   up+=max(0,b-max(m-m/10,a))*pos/(b-a);
   low+=max(0,min(m/10,b)-a)*pos/(b-a);
   a=b;
  }
  n++;head+=up/(m/10);tail+=low/(m/10);aver+=y/m;
  double area=success/(y*(m-y));
  auc+=area;sq+=area*area;
 }
 printf("test %d %d avg %.4f lower10 %.4f upper10 %.4f auc %.5f sd %.4f\n",method,n,aver/n,tail/n,head/n,auc/n,sqrt(max(0.,sq/n-auc*auc/n/n)));
}
int main(int argc,char**argv){
 auto tr=load(argv[1]),va=load(argv[2]);
 bool self=atoi(argv[3]);
 if(self){
  for(auto&x:tr)x[36]=x[38];
  for(auto&x:va)x[36]=x[38];
 }
 vector<vector<int>> subsets{
 {0,1,2,3,4,5,14,23,24,28,31,32,33,35},
 {0,1,2,3,4,5,6,8,9,10,11,13,14,19,21,22,23,24,26,28,31,32,33,35},
 {0,1,2,3,4,5,6,8,9,10,11,13,14,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35},
 {0,1,2,3,4,5,6,7,8,9,10,11,13,14,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35}
 };
 for(int m=-3;m<int(subsets.size());m++){
  Fit f;
  if(m>=0)f.train(tr,subsets[m],false);
  evaluate(va,f,m);
  if(m>=0){
   printf("weights %d",m);
   for(int j=0;j<F;j++)if(f.coef[j])printf(" %d=%.4g",j,f.coef[j]);
   puts("");
  }
  fflush(stdout);
 }
}
