from build import *
def gapval(z,mode=None):
 z=replace(z,'static bool retried;', (D/'gapval.inc').read_text()+'\nstatic bool retried;')
 z=replace(z,' if(shortlist)initQ(shortlist);',''' if(shortlist)initQ(shortlist);
 bank.mode=POLICY;
 bank.gain=bank.mode&8?.95:.38;
 bank.back=bank.mode&4?.36:0.;bank.cut=bank.mode&16?.65:0.;'''.replace('POLICY',str(mode) if mode is not None else 'atoi(envs("TRIAL","0"))'))
 z=replace(z,' if(g>0){\n  int u=s.p[g-1]', ''' if(g>0){
  int u=s.p[g-1]''')
 z=replace(z,'  double ceiling=depth?pruneR*scal:0.;', '''  double ceiling=depth?pruneR*scal:0.;
  double priorCost=min(ceiling,-weightR*low);
  auto learned=[&](double value,bool live,bool all){
   if(depth>0)bank.learn(u,v,priorCost,room,value,live,all);
  };''')
 z=replace(z,'    reply.write(reply.record(s,h,g));', '''    learned(gain,true,true);
    reply.write(reply.record(s,h,g));''')
 z=replace(z,'    gain+=min(ceiling,weightR*opt);', '''    double estimate=weightR*opt;
    if(depth){
     int x=xi,y=yj;
     if(weak(x,y)<opt)x=xj,y=yk;
     if(weak(x,y)<opt)x=xk,y=yi;
     if(x!=N&&y!=N)estimate+=bank.get(x,y)-bank.back*relief.rebate[x][y]*(relief.strength>0.);
    }
    gain+=min(ceiling,estimate);''')
 z=replace(z,'  if(more.b){\n   Reply::Trial', '''  learned(best,more.b,false);
  if(more.b){
   Reply::Trial''')
 z=replace(z,'  bool accept=key>=boundary;', '''  if(bank.cut){
   int x=d0==h?a-1:d1==h?b-1:c-1,y=d0==h?b:d1==h?c:a;
   if(x>=0&&y<N)key+=bank.cut*bank.get(s.p[x],s.p[y])/scal;
  }
  bool accept=key>=boundary;''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from crossing import audit
 from vacancy import vacancy
 g=gapval(kagu())
 trials={'gapval':g,'gapAud':audit(replace(g,'struct Filter{','static int debt=0;\nstruct Filter{')),'vacancy':vacancy(kagu()),'vacAud':vacancy(kagu(),None,True)}
 if len(sys.argv)>1:many(trials)
 else:print([len(z)for z in trials.values()])
