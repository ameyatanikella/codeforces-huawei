"""Learn the observed change in unpenalized objective after reopening a link.
Outcomes are recorded on the way out, after the complete suffix is decided."""
from common import *
sys.path.insert(1,str(d.parent/'v46'))
from batch import batch

def learn(s):
 s=sub(s,'static int nextK,stepK;',r'''static int nextK,stepK;
struct Returns47{
 float residual[505][505]={};
 double use=atof(envs("GAIN47",".6")),focus=atof(envs("AIM47",".3")),eta=atof(envs("RATE47",".135")),bias=atof(envs("B47",".55"));
 int part=atoi(envs("PART47","3"));
 struct Trial{ll g,e,c;double inv;};
 void finish(int u,int v,Trial start,const State&s,bool ok){
  double d=ok?((s.Gi-start.g)*.001*start.inv-(s.Ei-start.e)*.000002-(s.cost-start.c)*INV_B):0.;
  unsigned h=junction[u][v];
  double estimate=res[u]+bid[v]-(h&524287)*.001*start.inv+(h>>19)*.000002;
  float &p=residual[u][v];
  double target=clamp(d,0.,2.*scal)-bias*clamp(estimate,0.,2.*scal);
  p+=float(eta*(target-p));
 }
} returns47;''')
 s=sub(s,'  if(z<low)g=k,low=z;', '''  z-=returns47.focus*returns47.residual[x][y];
  if(z<low)g=k,low=z;''')
 s=sub(s,'  int n=min(invK,nr[v]);','''  int n=min(invK,nr[v]);
  Returns47::Trial before47{s.Gi,s.Ei,s.cost,s.invQG};''')
 s=sub(s,'    turn(s,w,h,p);return true;','    turn(s,w,h,p);returns47.finish(u,v,before47,s,true);return true;')
 s=sub(s,'   if(chainStep(s,w,more,remain,price,pressure,depth-1))return true;', '''   if(chainStep(s,w,more,remain,price,pressure,depth-1)){
    returns47.finish(u,v,before47,s,true);return true;
   }''')
 s=sub(s,'   dead[arg1][arg2]=tick;\n  }\n }','   dead[arg1][arg2]=tick;\n  }\n  returns47.finish(u,v,before47,s,false);\n }')
 s=sub(s,'     double q=res[x]+bid[y];','     double q=res[x]+bid[y]+((returns47.part&1)?returns47.use*returns47.residual[x][y]:0.);')
 s=sub(s,'      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;', '''      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002+((returns47.part&2)?returns47.use*returns47.residual[x][y]:0.);''')
 return s
if __name__=='__main__':write('learn',counts(learn(batch(base()))))
