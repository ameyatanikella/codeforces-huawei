exec(open('fitmatch.py').read())
add('int main(int argc,char**argv){',inc('common_bill'))
cut(' for(double scale:{.053,.089,.16,.29}){',' return 0;\n vector<pair<string,vector<int>>>seeds;',r''' static double before[505][505],extra[505][505];
 double t=elapsed();combineFee.init();
 int hits=0,total=0;
 for(int a=0;a<N;a++)for(int b=0;b<N;b++){
  before[a][b]=weight[a][b];
  if(weight[a][b]<-1.e5)continue;
  auto z=combineFee.taxAt(a,b);
  if(z+1.e-11<tax[a][b])return 29;
  extra[a][b]=z-tax[a][b];++total;hits+=extra[a][b]>1.e-12;
 }
 fprintf(stderr,"BILLS %d %d %.8g\n",hits,total,elapsed()-t);
 for(int kind:{0,1}){
  for(double beta:{0.,.02,.05,.10,.15,.25,.4,-.04}){
   for(int a=0;a<N;a++)for(int b=0;b<N;b++){
    double q=extra[a][b];
    weight[a][b]=q>1.e4&&beta?-1.e8:before[a][b]-beta*q;
   }
   if(evaluate(kind,.089,kind?.6:0.,1,kind?.86:0.,kind?.68:0.,.72))return 8;
  }
 }
''')
