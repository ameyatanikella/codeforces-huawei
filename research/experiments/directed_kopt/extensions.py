from oncerelease import *
def extend(mode,parent=None,keep_prior=False):
 z=parent or base()
 assert mode in [4,1024]
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;','static int extraSteps;\nstatic bool retried;')
 sub('if(depth==prevDepth)retried=false;', 'if(depth==prevDepth)retried=false,extraSteps='+str(8 if mode==4 else 1)+';')
 sub('    reply.write(reply.record(s,h,g));\n    turn(s,w,h,p);return true;', '''    // Complete the exchange first. Re-open the weakest surviving edge
    // only for an improving continuation. The original Metropolis draw
    // is spent. The window charge of this move is already accounted for.
    auto trial=reply.record(s,h,g);
    if(depth&&extraSteps'''+('&&relief.add(s,h)>0.' if mode==1024 else '')+'''){
     --extraSteps;
     if(chainStep(s,w,h,p*pressure,price,pressure,depth-1)){
      reply.write(trial);return true;
     }
    }
    reply.write(trial);turn(s,w,h,p);return true;''')
 if keep_prior:z=cut(z,'    if(!net.n&&frac>=net.next){','    net.save(s,frac);')
 return z
def versions():
 return {'pathlk26':extend(4),'pathlk27':extend(1024),'pathlk28':extend(4,marginal(65),True)}
def issue():
 x=versions()
 if not all((g/q).exists()for q in x):publish(x,goal=66290)
 for name,code in x.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 return list(x)
def test(tags,family,budget,sib=1):
 names=issue()
 tag='lknext_'+str(family)
 trial(tag,'balance'+str(family),sib,names+['judge403035776','pathlk23','pathlk15'],budget,623416+family)
 tags.append(tag);report(tags,names);data(tags,names)
if __name__=='__main__':
 tests=[];test(tests,11,3.33)
