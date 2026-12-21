"""Fit decisions in both directions across the new 25-case samples.
Keep work per route and quarter equal to the real policy in replay."""
from pathlib import Path
import re,sys,statistics as st,math,subprocess as sp
d=Path(__file__).parent
b=Path('bin/sparrow')
def source():
 f=(d/'fit.cpp').read_text()
 z=f[:f.index('struct Point{')]+'''struct Point{
  float keep,win,legal,miss,spent,levels,delta,rawF,links,output;
  float x[64];
 };
static_assert(sizeof(Point)==296);
'''+f[f.index('double dot('):f.index('vector<Point>training,testing;')]+(d/'quill_fit_body.inc').read_text()
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('double g=logistic(raw),t=y-g,h=g*(1.-g)+1.e-8;', 'double g=logistic(raw),t=(y-g)*p.miss,h=p.miss*g*(1.-g)+1.e-8;')
 sub('vector<Point> training;', 'vector<Point> training; vector<pair<int,int>> runs;')
 sub('int base=groups.size();if(!learn)groups.resize(base+4);','int base=groups.size();groups.resize(base+4);')
 sub('  if(learn)training.push_back(p);\n  else groups','  groups')
 sub(' fclose(fp);',''' if(learn){
  for(int i=base;i<base+4;i++)if(!groups[i].empty()){
   int l=training.size();training.insert(training.end(),groups[i].begin(),groups[i].end());
   runs.push_back({l,int(training.size())});
  }
  groups.resize(base);
 }
 fclose(fp);''')
 sub('kept.show("Vireo")','kept.show("Kagu")')
 a=z.index(' vector<int> tiny=');c=z.index('  printf("fit %d"',a)
 z=z[:a]+''' vector<int> tiny={0,1,2,3,4,7,8,12,17,37};
 vector<int> core=tiny;for(int k:{48,51,54,55,58,63})core.push_back(k);
 vector<int> motion=core;for(int k:{9,14,16,18,38,40,43,56,57})motion.push_back(k);
 vector<int> held=core;for(int k:{52,53,59,61,62,28,29,30,13})held.push_back(k);
 int id=0;
 for(auto cols:{tiny,core,motion,held})for(int kind=0;kind<3;kind++){
  for(auto [l,r]:runs){
   double used=0,won=0;
   for(int j=l;j<r;j++){
    auto&p=training[j];
    double a=clamp(p.delta*4.2,0.,1.),b=clamp(p.rawF*4.2,0.,1.),steps=min(10.f,p.links)/10.;
    double u=kind==0?.19*p.win+.11*steps+.70*a:
       kind==1?.075*p.win+.10*steps+.45*a+.375*b:
       .26*p.win+.24*steps+.24*a+.26*b;
    double work=.11+clamp(double(p.spent),.05,25.);
    if(kind==2)work=.7*work+.3*(.4+1.7*p.levels);
    p.miss=work;p.keep=u;used+=work;won+=u;
   }
   double norm=.5*(r-l)/max(7.,won),fee=.5*(r-l)/used;
   for(int j=l;j<r;j++){
    auto&p=training[j];double y=p.keep*norm,n=p.miss*fee;
    p.keep=y/(y+n);p.miss=y+n;
   }
  }
  Linear fit;fit.fit(training,cols,max(.8,training.size()*.00021),[](const Point&p){return double(p.keep);});
'''+z[c:]
 sub('  double threshold=0,used=0;','  double threshold=0,used=0,qv[4]={},qb[4]={};int group=-1;')
 sub('  for(auto &g:groups){\n   Measure ref;', '  for(auto &g:groups){\n   ++group;Measure ref;')
 sub('   diff.push_back(choice.value-prev-ref.value);','   diff.push_back(choice.value-prev-ref.value);qv[group%4]+=choice.value-prev; qb[group%4]+=ref.value;')
 sub('  ++id;', '''  printf("quarters %d",id);for(int p=0;p<4;p++)printf(" %.4f",rate(qv[p],qb[p]));printf("\\n");
  ++id;''')
 p=b/'ripple_fit.cpp'
 if p.exists():assert p.read_text()==z
 else:p.open('x').write(z)
 print('generated',len(z))
def read(tag):
 fits={};info={};quarters={}
 for row in (d/('ripple'+tag+'.dat')).read_text().splitlines():
  a=row.split()
  if a[0]=='fit':fits[int(a[1])]={int(k):float(v)for k,v in re.findall(r'(\d+)=([+\-.0-9e]+)',row)}
  if a[0]=='eval':info[int(a[1])]=[float(a[2])]+[float(a[a.index(k)+1])for k in ['win','positive','value','change','legal','clean']]
  if a[0]=='quarters':quarters[int(a[1])]=list(map(float,a[2:]))
 assert len(fits)==len(info)==len(quarters)==12
 return fits,info,quarters
def run():
 for g,h in [('W','M'),('M','W')]:
  X=[sorted((b/('ripple'+k)).glob('*_ripple.samples'))for k in [g,h]]
  assert len(X[0])==len(X[1])==25
  dest=d/('ripple'+g+'.dat')
  with dest.open('x')as out:sp.run([b/'ripple_fit',*X[0],'--',*X[1]],stdout=out,check=True)
 print('model win / positive / amount / changed / legal / clean  in both directions')
 x,y=[read(t)for t in 'WM']
 for i in range(12):
  print(i,*[' '.join('%.3f'%v for v in z[1][i][1:])for z in [x,y]],flush=True)
if __name__=='__main__':
 if 'fit'in sys.argv:run()
 else:source()
