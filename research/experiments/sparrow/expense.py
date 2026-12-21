from loon import *
def savings(z,setting=None):
 dyn=setting is None
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 src=(d/'expense.inc').read_text()
 if not dyn:
  mode=int(setting)
  src=src[:src.index(' int mode')]+f' static constexpr int mode={mode};\n double ratio=0,unit=0,phase=0;\n'+src[src.index(' double estimate('):]
  src=src[:src.index('  if((mode&65536)')]+src[src.index('  return double(best)'):]
  src=src.replace('  mass+=sum;dispute+=dis;','')
  assert 'abort()'not in src
 sub('static int BADA[505]',src+'\nstatic int BADA[505]')
 sub('v-max(v,BESTV[a])-gammaX*bid[b],a','v-max(v,BESTV[a])-gammaX*bid[b]-expense.bias(a),a')
 sub('    refreshBad(s);','    if(soft)expense.recalc(s,frac);\n    refreshBad(s);')
 if dyn:
  sub(' const double curve=0.11,',' expense.init();\n const double curve=0.11,')
  sub('purse.reset();closeWindows();','expense.show(iters,accepted);purse.reset();closeWindows();')
 base='    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);'
 if dyn or setting&(8192|16384|32768|131072):
  sub(base,'''    if(mainPass){
     int h=expense.mode;
     double init=h&8192?.68:h&131072?.06:initprice;
     double fade=max(0.,1.-frac/(h&32768?.9:pEnd));
     double amp=init*extra+(h&16384?.31*clamp(expense.ratio-.24,0.,1.):0.);
     price=1.+amp*fade;
    }''')
 return z
if __name__=='__main__':
 for k in [None,0,1024,8192,16384,24576,32768]:
  z=savings(dunlin(),k)
  assert z.count('{')==z.count('}')
  print(k,len(z))
  if k is None:(b/'expense.cpp').write_text(z)
