// How valuable is the best remaining child after seeing a failure?
// For a real retry there is no other retry left. These labels are a
// diagnostic using the same replay allowance for all candidates.
struct Contingency {
 Fit model;
 vector<int> selected;
 void train(const vector<Group>&dev,int fold,int kind){
  model.cols={4,5,6,10,12,13,16,17,28,31,34};
  if(kind>=3)for(int j:{0,8,37})model.cols.push_back(j);
  for(auto&g:dev)for(auto&r:g.rows){
   int favorite=-1;
   for(int j=0;j<(int)r.size();j++)if(r[j].choice==2)favorite=j;
   assert(favorite>=0);
   if(r[favorite].x[3]||r[favorite].won||r.size()<=2)continue;
   Row options;
   for(auto&p:r)if(p.choice!=2)options.push_back(p);
   model.add(options,kind%3,1./(500.+g.rows.size()));
  }
  model.solve(fold,12+kind);
 }
 void test(const vector<Group>&v,int id,int q){
  Stats a,b,c;int missing=0,nostep=0;
  array<Stats,6> tab{};
  for(auto&g:v)for(auto&r:g.rows){
   int fi=-1,se=-1;
   for(int j=0;j<(int)r.size();j++){
    if(r[j].choice==2)fi=j;
    if(r[j].choice==1)se=j;
   }
   if(r[fi].won||r[fi].x[3])continue;
   if(se<0){missing++;continue;}
   if(r.size()<3){nostep++;continue;}
   int k=-1,t=-1;
   for(int j=0;j<(int)r.size();j++)if(j!=fi){
    if(k==-1||model.predict(r[j])>model.predict(r[k]))k=j;
    if(t==-1||r[j].quality()>r[t].quality())t=j;
    int overlap=int(r[j].x[37])*2+int(r[j].x[0]>0);
    if(overlap<0||overlap>5)abort();
    tab[overlap]+=r[j];
   }
   a+=r[se];b+=r[k];c+=r[t];
  }
  if(!q){
   printf("failed %d %.0f raw %.0f oracle %.0f missing %d two %d\n",id,a.n,a.win,c.win,missing,nostep);
   for(int j=0;j<6;j++){
    auto&w=tab[j];
    printf("overlap %d %d %.0f %.5f %.5f\n",id,j,w.n,w.win/max(1.,w.n),w.quality/max(1.,w.n));
   }
  }
  printf("reserve %d %d",id,q);b.print(a);puts("");
 }
};
