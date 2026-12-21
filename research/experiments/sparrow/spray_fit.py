"""Fit ordinal scores proportional to expected utility per microsecond.
Each training group is one input and time quarter. Logistic positive
mass is proportional to reward and negative mass to time. Train and
measure on disjoint generated families in both directions."""
import subprocess as sp,sys
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
def source():
 z=(b/'quill_fit.cpp').read_text()
 def sub(a,s):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,s)
 sub('double g=logistic(raw),t=y-g,h=g*(1.-g)+1.e-8;', '''double g=logistic(raw),t=(y-g)*p.miss,h=p.miss*g*(1.-g)+1.e-8;''')
 sub('vector<Point> training;', '''vector<Point> training;
 vector<pair<int,int>> trainingRanges;''')
 sub('int base=groups.size();if(!learn)groups.resize(base+4);','int base=groups.size();groups.resize(base+4);')
 sub('  if(learn)training.push_back(p);\n  else groups','  groups')
 sub(' fclose(fp);',''' if(learn){
  for(int i=base;i<base+4;i++)if(!groups[i].empty()){
   int left=training.size();
   training.insert(training.end(),groups[i].begin(),groups[i].end());
   trainingRanges.push_back({left,(int)training.size()});
  }
  groups.resize(base);
 }
 fclose(fp);''')
 a=z.index(' vector<int> fast=')
 end=z.index('  printf("fit %d"',a)
 z=z[:a]+''' vector<int> point=tiny;point.push_back(17);
 vector<int> joins=point;for(int j:{9,14,16,18,40,42,45})joins.push_back(j);
 vector<int> motion=joins;for(int j:{29,30,31,33,41,43,47})motion.push_back(j);
 vector<int> debt=motion;for(int j:{5,6,13,28})debt.push_back(j);
 vector<int> broad=debt;for(int j:{20,21,24,25,26})broad.push_back(j);
 int id=0;
 for(auto cols:{tiny,point,joins,motion,debt,broad})for(int kind=0;kind<4;kind++){
  for(auto [l,r]:trainingRanges){
   double cost=0,reward=0;
   for(int j=l;j<r;j++){
    auto&p=training[j];
    double work=kind==0?1.:.11+clamp(double(p.spent),.05,25.);
    double gain=clamp(p.delta*4.2,0.,1.),promote=min(10.f,p.links)/10.;
    double u=kind==2?.046*p.win+.954*gain:kind==3?.55*p.win+.45*promote:.19*p.win+.11*promote+.7*gain;
    cost+=p.miss=work;reward+=p.keep=u;
   }
   // Cap the influence of tiny groups or a single lucky outcome.
   double normalizer=(r-l)/(2.*max(7.,reward)),weight=.5*(r-l)/cost;
   for(int j=l;j<r;j++){
    auto&p=training[j];
    double pos=p.keep*normalizer,neg=p.miss*weight;
    p.keep=pos/(pos+neg);
    p.miss=pos+neg;
   }
  }
  Linear fit;fit.fit(training,cols,max(.8,training.size()*.00018),[](const Point&p){return double(p.keep);});
'''+z[end:]
 sub('  double threshold=0,used=0;', '  double threshold=0,used=0,qtr[4]={},total[4]={};int ord=-1;')
 sub('  for(auto &g:groups){\n   Measure ref;', '  for(auto &g:groups){\n   ++ord;Measure ref;')
 sub('   diff.push_back(choice.value-prev-ref.value);','''   diff.push_back(choice.value-prev-ref.value);
   qtr[ord%4]+=choice.value-prev;total[ord%4]+=ref.value;''')
 sub('  ++id;', '''  printf("quarter %d",id);for(int k=0;k<4;k++)printf(" %.4f",rate(qtr[k],total[k]));printf("\\n");
  ++id;''')
 (b/'spray_fit.cpp').write_text(z)
def run():
 for g in 'CL':
  def files(k):
   w=sorted((b/('quill'+k)).glob('*_quill.samples'))
   assert len(w)==25
   return w
  with (d/('spray'+g+'.dat')).open('x') as des:
   sp.run([b/'spray_fit',*files(g),'--',*files('L'if g=='C'else'C')],stdout=des,check=True)
if __name__=='__main__':
 if 'collect'in sys.argv:run()
 else:source()
