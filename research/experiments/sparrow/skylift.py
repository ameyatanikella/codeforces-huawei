from meridian import kagu,gallinule,b,d,os,sys,squeeze,medium_gate
def save(name,z):
 p=b/(name+'.cpp')
 if 'inspect' in os.environ:return
 if p.exists():assert p.read_text()==z
 else:p.open('x').write(z)
def body(methods='',declarations='',tracing=True):
 h=(d/'skylift.inc').read_text()
 return h.replace('METHODS',methods).replace('COUNTERS',declarations).replace('TRACE','if(m||p)abort();'if tracing else '')
def audit():
 z=kagu()
 return z[:z.index('int main(){')]+body()+'\n'+(d/'skylift_audit.inc').read_text()
if __name__=='__main__'and 'audit'in sys.argv:save('skylift_audit',audit())
def blend(z,flag=None):
 live=flag is None
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 methods=(d/'skylift_moves.inc').read_text()
 if live:
  decl='int mode=0,it=0,win=0;double gain=0.;'
  methods=methods.replace('CHECK','''++it;
   if(!validOrder(route))abort();
   ll gi,ei;fullGEi(route,gi,ei);
   if((gi-s.Gi)*.001*s.invQG-(ei-s.Ei)*.000002-(fullCost(route)-s.cost)*INV_B*price< -1e-8)abort();''')
  methods=methods.replace('GAIN','++win;gain+=100.*(exp(scoreF(route))-exp(s.F()))/U;')
  run='''    auto&h=skylift;
    h.mode=atoi(envs("MODE","0"));
    double begin=elapsed(),end=TL*.98,mid=begin+max(0.,end-begin)*(h.mode&256?.24:.50);
    double startF=BEST_F,used=0;
    if(!h.mode)w.apply(cur,rng,end);
    else{
     bool reverse=h.mode&1024;
     if((h.mode&512)==0&&reverse)w.apply(cur,rng,end-(mid-begin));
     double now=elapsed();
     h.apply(cur,rng,(h.mode&512)||reverse?end:mid);
     used=elapsed()-now;
     if((h.mode&512)==0&&!reverse)w.apply(cur,rng,end);
    }
    fprintf(stderr,"skylift %d %d %.9f %.9f %.9f\\n",h.it,h.win,h.gain,100.*(exp(BEST_F)-exp(startF))/U,used);'''
 else:
  decl=f'static constexpr int mode={flag};'
  methods=methods.replace('CHECK','').replace('GAIN','')
  run='    skylift.apply(cur,rng,TL*.98);'
  assert flag&512
  x=z.index('LX\nstruct Band{')
  y=z.index('static void polish(State&',x)
  z=z[:x]+z[y:]
  sub('    static Band w;\n','')
 sub('    w.apply(cur,rng,TL*.98);',run)
 sub('static void polish(State&','HX\n'+body(methods,decl,live)+'\nLX\nstatic void polish(State&')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__' and 'pilot'in sys.argv:
 z=blend(gallinule());print(len(z));save('skylift',z)
 for m in [512,513,579]:print(m,len(blend(gallinule(),m)))
