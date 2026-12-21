"""Change the working price of the token bill on several time scales. Best scores always retain the official price."""
from profile import b,base
from branch import counts
def change(s,cfg=None):
 opts=dict(AMP=.26,TIME=.055,START=.15,STOP=.96,STYLE=0,HEIGHT=1.,LEN=.747,SHIFT=.0,INIT=.71,RESP=.0)
 fields='' if cfg is not None else ''.join('static const '+('int ' if type(d)==int else 'double ')+'T44'+k+'='+('atoi'if type(d)==int else 'atof')+'(envs("A_'+k+'","'+str(d)+'"));\n'for k,d in opts.items())
 def v(k):return 'T44'+k if cfg is None else str(cfg.get(k,opts[k]))
 def sub(x,y):
  nonlocal s
  assert s.count(x)==1,x
  s=s.replace(x,y)
 sub('static void anneal(',fields+'static void anneal(')
 sub('initprice=0.71,pEnd=0.747;', 'initprice='+v('INIT')+',pEnd='+v('LEN')+';')
 sub('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','''    if(mainPass){
     price=1.+initprice*extra*max(0.,1.-frac/pEnd);
     double t=frac-'''+v("START")+''',left='''+v("STOP")+'''-frac;
     if(t>=0&&left>=0){
      double a=min(1.,min(t,left)/.09),r=t/'''+v("TIME")+'''+'''+v("SHIFT")+''';
      int style='''+v('STYLE')+''';
      double f=sin(r*6.283185307179586);
      if(style==1)f=f>0?1.:-1.;
      if(style==2)f=(r-floor(r))*2.-1.;
      if(style==3)f=1.;
      if(style==4)f=clamp((s.cost*INV_B-BEST.cost*INV_B)*N*.55,-1.,1.);
      if(style==5)f=clamp((s.cost*INV_B-BEST.cost*INV_B)*N*.55,-1.,1.)*.5+.5*f;
      price*=exp(a*('''+v('AMP')+'''*f+'''+v('RESP')+'''));
     }
     price=max(.12,price*'''+v('HEIGHT')+''');
    }''')
 return s
if __name__=='__main__':(b/'tariff.cpp').write_text(change(counts(base())))
