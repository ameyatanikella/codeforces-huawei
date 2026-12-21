using ll=long long;
struct Measure {
 double n=0,win=0,work=0,better=0,value=0,change=0,record=0,legal=0,levels=0,clean=0;
 void add(const Point&p,double w=1){
  n+=w;
  double v=max(0.,double(p.delta));
  win+=p.win*w;work+=w*(.11+clamp(double(p.spent),.05,25.));
  better+=w*(p.delta>1.e-6);
  value+=w*min(.45,v);
  change+=min(10.f,p.links)*w;
  record+=w*(p.legal>0&&p.output>1.e-7);legal+=p.legal*w;
  levels+=p.levels*w;
  clean+=w*min(.45,max(0.,double(p.rawF)))*p.legal;
 }
 void show(const char*s){
  printf("%-9s %.0f roots %.0f wins %.0f positive %.2f gain %.0f links %.0f legal %.0f records %.2f us/root %.2f nodes/root\n",s,n,win,better,value,change,legal,record,work/max(1.,n),levels/max(1.,n));
 }
};
using Row=vector<Point>;
vector<Row> groups;
vector<Point> training;
void read(const char*path,bool learn){
 FILE*fp=fopen(path,"rb");if(!fp){perror(path);exit(1);}
 int base=groups.size();if(!learn)groups.resize(base+4);
 Point p;
 while(fread(&p,sizeof(p),1,fp)){
  if(!isfinite(p.spent)||p.win>1||p.keep>1||p.delta!=p.delta||p.levels>100||p.x[0]!=1)abort();
  if(p.miss)continue;
  if(learn)training.push_back(p);
  else groups[base+clamp(int(p.x[1]*4),0,3)].push_back(p);
 }
 fclose(fp);
}
int main(int argc,char**argv){
 bool learn=true;
 for(int i=1;i<argc;i++){
  if(string(argv[i])=="--")learn=false;
  else read(argv[i],learn);
 }
 Measure all,kept,skipped;
 for(auto &g:groups)for(auto&p:g){
  all.add(p);(p.keep?kept:skipped).add(p);
 }
 printf("train %zu test %.0f groups %zu\n",training.size(),all.n,groups.size());
 if(training.empty()||kept.win<1)abort();
 kept.show("Vireo");skipped.show("skipped");
 vector<int> tiny={0,1,2,3,4,7,8,12,37};
 vector<int> fast={0,1,2,3,4,7,8,9,12,14,16,37,38,40,41,42,43,45};
 vector<int> wide=fast;for(int j:{17,18,19,29,30,31,33,34,35,46,47})wide.push_back(j);
 vector<int> full=wide;for(int j:{5,6,13,20,21,24,25,26,28})full.push_back(j);
 int id=0;
 for(auto cols:{tiny,fast,wide,full})for(int kind=0;kind<4;kind++){
  auto target=[&](const Point&p)->double{
   if(!kind)return p.win;
   if(kind==1)return p.win*clamp(.5+2.1*p.delta,.08,1.);
   if(kind==2)return min(1.,max(0.,(.013*p.win+p.delta)*4.35));
   return p.win*clamp((.38+min(10.f,p.links)*.064)+1.7*p.delta,.05,1.);
  };
  Linear fit;fit.fit(training,cols,max(.7,training.size()*.000052),target);
  printf("fit %d",id);fit.show("");
  Measure choice;vector<double>diff;
  double threshold=0,used=0;
  for(auto &g:groups){
   Measure ref;vector<pair<double,int>> rank;
   for(int i=0;i<(int)g.size();i++){
    auto&p=g[i];if(p.keep)ref.add(p);
    rank.push_back({dot(p,fit.beta,cols),i});
   }
   if(ref.work<1.e-9)continue;
   sort(rank.rbegin(),rank.rend());
   double prev=choice.value;
   double budget=ref.work;
   for(auto [key,k]:rank){
    auto&p=g[k];Measure unit;unit.add(p);
    double w=min(1.,budget/unit.work);choice.add(p,w);budget-=w*unit.work;
    if(budget<1.e-9){threshold+=key;++used;break;}
   }
   diff.push_back(choice.value-prev-ref.value);
  }
  auto rate=[](double a,double b){return a/max(1.e-9,b);};
  printf("eval %d %.5f win %.4f positive %.4f value %.4f change %.4f legal %.4f records %.4f clean %.4f higher %d/%zu\n",id,threshold/max(1.,used),
   rate(choice.win,kept.win),rate(choice.better,kept.better),rate(choice.value,kept.value),
   rate(choice.change,kept.change),rate(choice.legal,kept.legal),rate(choice.record,kept.record),rate(choice.clean,kept.clean),
   int(count_if(diff.begin(),diff.end(),[](double d){return d>1.e-6;})),diff.size());
  ++id;
 }
}
