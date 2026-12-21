sub('static bool chainStep(','''// Visit counts for complete states. Cost and both edge sums are
// compared before a return is treated as a repeat.
struct Visits{
 struct Hist{ll cost;int g,e,last,num;};
 static constexpr int K=1<<17;
 Hist table[K]={};
 int step=0,hits=0,near=0,miss=0,count=0,age=256,mode=0,cutoff=16;
 double tax=0,charge=0;
 Hist &get(ll c,int g,int e){
  auto x=(uint64_t(c)+uint64_t(g)*19997+uint64_t(e)*938741ULL)*0x9e3779b97f4a7c15ULL;
  return table[x>>(64-17)];
 }
 double rent(const State&s,const Move&m){
  ll c=s.cost+m.dC;int g=s.Gi+m.dGi,e=s.Ei+m.dEi;
  Hist &h=get(c,g,e);
  if(h.cost!=c||h.g!=g||h.e!=e||!h.num||step-h.last>age)return 0;
  ++count;
  return tax*(mode==1?1.:mode==2?min(3.,.25*h.num):age/(age+4.*(step-h.last)));
 }
 void record(const State&s){
  Hist &h=get(s.cost,s.Gi,s.Ei);
  int n=0;
  if(h.num&&h.cost==s.cost&&h.g==s.Gi&&h.e==s.Ei){
   ++hits;if(step-h.last<cutoff)++near;
   if(step-h.last<age)n=h.num;
  }
  h={s.cost,int(s.Gi),int(s.Ei),++step,n+1};
 }
} visit0;
static bool chainStep(''')
sub(' if(gain>0){\n    if(!precedenceBlock(s,h))continue;', ''' if(gain>0){
    if(gain<=visit0.rent(s,h))continue;
    if(!precedenceBlock(s,h))continue;''')
sub(' double nextMerge=.625;', ''' double nextMerge=.625;
 visit0.charge=atof(envs("RENT","1.5"));visit0.age=atoi(envs("LIFE","256"));visit0.mode=atoi(envs("MODE","0"));
 double onset=atof(envs("ONSET",".17")),end0=atof(envs("FIN",".965"));
 int lastA=0;''')
sub('  extension=recovery/invT;', '''  if(lastA!=accepted){
   visit0.record(s);lastA=accepted;
  }
  extension=recovery/invT;
  visit0.tax=(fraction>onset&&fraction<end0)?visit0.charge/invT:0;''')
sub('   if(!(m.type==2?fourPrec', '''   if(d+coin-pressure*diff<=visit0.rent(s,m)){
    rescue(0);continue;
   }
   if(!(m.type==2?fourPrec''')
sub(' BADN=0;\n}', ''' fprintf(stderr,"cycles %d %d %d %d %ld\\n",visit0.step,visit0.hits,visit0.near,visit0.count,iters);
 BADN=0;
}''')
