"""A compiled, local choice for each type of repair estimator."""
from kagu import *
from rail import formula
from ripple_fit import read
import json
families=['tiny','woodlark','reedling','goldeneye']
tiny={0,1,2,3,4,7,8,12,17,37}
core=tiny|{48,51,54,55,58,63}
motion=core|{9,14,16,18,38,40,43,56,57}
debt=core|{52,53,59,61,62,28,29,30,13}
sets=[tiny,core,motion,debt]
def runmodels(dummy=False):
 if dummy:return [({k:.07686 for k in sets[i//3]},.12375)for i in range(12)],list(range(1,12,3))
 x,y=[read(t)for t in 'WM']
 def value(g):
  _,win,pos,amount,change,legal,clean=g
  return .19*win+.70*amount+.11*change
 opt=[]
 for k in range(4):
  c=max(range(3*k,3*k+3),key=lambda j:min(value(x[1][j]),value(y[1][j])))
  opt.append(c)
 results=[]
 for j in range(12):
  a,b=x[0][j],y[0][j]
  assert set(a)==set(b)==sets[j//3]
  results.append(({k:(a[k]+b[k])*.5 for k in a},.5*(x[1][j][0]+y[1][j][0])))
 return results,opt
def revise(z,model):
 vals,cut=model
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 def val(x):return format(x,'.7g')
 features={**formula(),17:'mx',18:'min({p0,p1,p2})',
  48:'clamp(rb,-1.,1.)',51:'clamp(amt+h,-.4,.4)',54:'clamp(mx-g,-.4,.4)',55:'clamp(amt+h+.5*g,-.3,.3)',
  58:'clamp(q-.74*coin/scal,-1.3,1.)',63:'clamp(amt+h-bill*.32,-.28,.28)',
  56:'clamp(m.dEi*2.e-6/scal,-1.,1.)',57:'clamp(m.dGi*.001*s.invQG/scal,-1.,1.)',
  52:'clamp(q+kept,-.4,.4)',53:'clamp(kept,-.5,1.3)',59:'min(1.,relief.strength*relief.limit/scal)',
  61:'clamp(q-bump/scal+kept,-.4,.4)',62:'clamp(amt+h+mx-g,-.4,.4)',28:'clamp(wp,-1.,1.)',
  29:'min(1.,.2*ds)',30:'double(w.total!=0)',13:'clamp(q-wp+h,-.20,.20)'}
 assert not (set(vals)-set(features)),set(vals)-set(features)
 p=z.index('struct Filter{');i=z.index('  double key=',p);j=z.index('  bool accept=key>=boundary;',i)
 decl='''  double p0=loss(a-1,a),p1=loss(b-1,b),p2=loss(c-1,c),mx=max({p0,p1,p2});
  double amt=q-rb,bill=m.dC*INV_B*price/scal;
'''
 if 53 in vals:
  decl+='''  int u=d0==h?a-1:d1==h?b-1:c-1,v=d0==h?b:d1==h?c:a;
  double kept=h-(relief.strength&&u>=0&&v<N?relief.rebate[s.p[u]][s.p[v]]/scal:0.);
  int old=w.before(m),ds=w.distance(s.p[a],a+c-b)+w.distance(s.p[b],a);
  int diff=w.delta(s,m,old,[](int){return false;});
  if(diff==w.forbidden)return false;
  double wp=pressure*diff/scal;
'''
 expr='+'.join('('+val(vals[h])+')*('+features[h]+')'for h in sorted(vals)if vals[h])
 z=z[:i]+decl+'  double key='+expr+'-('+val(cut+.9926)+');\n'+z[j:]
 sub('double bump,bool paid,const WindowPenalty&w,double pressure){','double bump,bool paid,const WindowPenalty&w,double pressure,double rb){')
 sub('d+=relief.add(s,m);','double saved=relief.add(s,m);d+=saved;')
 sub('price,bump,d+grant>bump,win,pressure)','price,bump,d+grant>bump,win,pressure,saved/scal)')
 return z
if __name__=='__main__':
 models,picks=runmodels('inspect'in os.environ)
 for name in sys.argv[1:]:
  i=picks[families.index(name)];z=revise(kagu(),models[i])
  assert z.count('{')==z.count('}')and 'envs("MODE"'not in z and 'quill'not in z
  print(name,len(z),i,flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
