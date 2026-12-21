"""Proposal focus on newly changed adjacencies and the jobs competing for them."""
from profile import b,base
from branch import counts
def change(s,cfg=None):
 def sub(x,y):
  nonlocal s
  assert s.count(x)==1,x
  s=s.replace(x,y)
 opts=dict(USE=5,BACK=48,MODE=0,BEGIN=.21,END=.94,FULL=1)
 fields='' if cfg is not None else ''.join('static const '+('int ' if type(d)==int else 'double ')+'H'+k+'='+('atoi'if type(d)==int else 'atof')+'(envs("Y_'+k+'","'+str(d)+'"));\n'for k,d in opts.items())
 def v(k):return 'H'+k if cfg is None else str(cfg.get(k,opts[k]))
 pre='''
struct Events{
 int tail[2048]={},head[2048]={};
 unsigned count=0;
 bool on=false;
 void mark(const State&s,int i){
  if(i>0&&i<N){
   int k=count++&2047;
   tail[k]=s.p[i-1];head[k]=s.p[i];
  }
 }
 void put(const State&s,const Move&m){
  if(!on)return;
  mark(s,m.a);mark(s,m.c+1);
  if(!m.type)mark(s,m.a+m.c+1-m.b);
 }
 bool step(unsigned long long r,int&u)const;
} changed;
'''
 sub('static int oldP=2,',fields+pre+'static int oldP=2,')
 impl='''
bool Events::step(unsigned long long r,int&u)const{
 if(!on||!count||int((r>>21)&15)>='''+v('USE')+''')return false;
 unsigned i=(count-1-((unsigned((r>>5)&65535)*min(count,unsigned('''+v('BACK')+''')))>>16))&2047;
 int a=tail[i],b=head[i];
 int mode='''+v('MODE')+''';
 if(mode==4)mode=(r>>27)&3;
 if(mode==0)u=a;
 else if(mode==1)u=b;
 else if(mode==2)u=nr[b]?invQ[b][((r>>24&255)*min(4,nr[b]))>>8]:a;
 else u=(r>>30&1)?a:b;
 return true;
}
'''
 sub('// Each recursion level applies',impl+'// Each recursion level applies')
 sub(' if(int(r>>56&15)<activeP&&na)',' if(changed.step(r,u)){}\n else if(int(r>>56&15)<activeP&&na)')
 sub(' if(int(a>>56&15)<activeP&&na)',' if(changed.step(a,u)){}\n else if(int(a>>56&15)<activeP&&na)')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;\n   changed.on=soft&&frac>='+v('BEGIN')+'&&frac<'+v('END')+';')
 sub('    turn(s,w,h,p);return true;','    turn(s,w,h,p);if('+v('FULL')+')changed.put(s,h);return true;')
 sub('   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}', '''   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}
   changed.put(s,m);''')
 return s
if __name__=='__main__':(b/'ripple.cpp').write_text(change(counts(base())))
