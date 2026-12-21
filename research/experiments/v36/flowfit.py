exec(open('fitmatch.py').read())
add('int main(int argc,char**argv){',inc('flowcells'))
cut(' for(double scale:{.053,.089,.16,.29}){',' return 0;\n vector<pair<string,vector<int>>>seeds;',r''' matching.scale=.089;matching.bias=.6;matching.rule=1;matching.calc(1./QG_EST);
 auto check=[&](double mix){
  return evaluate(2,.089,.6,1,.86,.68,.72,mix);
 };
 if(check(0))return 10;
 for(int n:{1,4,8,16})for(double bill:{0.,.16})for(double w:{0.,.25}){
  if(n==1&&(bill||w))continue;
  double t=elapsed();
  cells.start(n,bill);
  for(int k=0;k<=12;++k){
   if(k==3||k==12){
    cells.pass(true,w);
    fprintf(stderr,"T %d %d %.3f %.2f %d %zu %.8g %.8g %.7g\n",step,n,bill,w,k,cells.x.size(),cells.residual/N,cells.capacity/N,elapsed()-t);
    double u=elapsed();
    if(check(.75)||check(.35))return 11;
    t+=elapsed()-u;
   }
   if(k<12)cells.pass(false,w);
  }
 }
''')
rep('double price,double link,double inverse){','double price,double link,double inverse,double mix){')
rep('if(kind){\n   matching.scale=scale;','if(kind==1){\n   matching.scale=scale;')
rep('link*near0[u][v];z=max(z,val[j]);','link*near0[u][v]+mix*cells.amount[u][v];z=max(z,val[j]);')
