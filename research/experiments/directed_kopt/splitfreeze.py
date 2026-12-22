from extensions import *
from split import form
def freeze(plan,parent=None,extra=False):
 z=form(parent)
 z=cut(z,' int mode=0,allow=0;', ' struct Step{',f' static constexpr int mode={plan};int allow=0;double frac=0;\n')
 z=cut(z,'  void verify(const State&s,const WindowPenalty&w)const{',' };\n Step choice[24];')
 z=cut(z,'     if(mode&65536){','     double gain=trial.score=')
 z=cut(z,'auto&d=splitPair;\n fprintf(stderr,',' purse.reset();closeWindows();')
 z=z.replace('  splitPair.mode=atoi(envs("STUDY","0"));','')
 z=z.replace('  if(mode&65536){++checked;q.verify(s,w);}','')
 for t in ['++tried;','++legal;','++sp.picked;','++sp.direct;','++sp.further;']:
  assert z.count(t)==1,(t,z.count(t))
  z=z.replace(t,'')
 if extra:
  old='    reply.write(reply.record(s,h,g));\n    turn(s,w,h,p);return true;'
  assert z.count(old)==1
  q=section(extend(4),'    // Complete the exchange first.', '   }\n   // Treat one transition as provisional.')
  z=z.replace(old,q)
  z=z.replace('static bool retried;', 'static int extraSteps;\nstatic bool retried;')
  z=z.replace('  splitPair.allow=', '  extraSteps=8;\n  splitPair.allow=')
 assert not any(w in z for w in ['STUDY','abort();','fprintf(stderr','++sp.','65536){++checked'])
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for p,extra in [(2,False),(74,True)]:
  z=freeze(p,extra=extra)
  print(p,len(z),flush=True)
  checksize('measurepads'+str(p),z)
