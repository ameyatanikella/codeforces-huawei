"""Index different saved orders that can supply both partners for a
weak link. Test whether both partners must occur in the same order."""
from kagu import *
def indexed(z,mode=None):
 code=(d/'census.inc').read_text()
 live=mode is None
 if not live:
  code=code.replace(' int mode=0;',f' static constexpr int mode={mode};')
  code=code[:code.index('  extra+=')]+'  return m;\n }\n} chronicle;\n'
  if not mode&64:code=code[:code.index('   if(mode&64){')]+code[code.index('   if(!(mode&128))'):]
  if not mode&1:code=code[:code.index('  if(mode&1){')]+code[code.index('  return m;'):]
  code='\n'.join(l for l in code.splitlines()if not any(t in l for t in ['ll roots=','++roots;','saved+=','int begin=m','mode&32768','if((mode&256)' if not mode&256 else 'never remove']))
 else:
  z=z.replace(' propagateWindows();',' propagateWindows();chronicle.mode=atoi(envs("MODE","0"));')
  z=z.replace('purse.reset();closeWindows();','chronicle.show();purse.reset();closeWindows();')
 i=z.index('struct Chronicle{');j=z.index('} chronicle;',i)+len('} chronicle;')
 z=z[:i]+code+z[j:]
 if live or mode&512:
  c='chronicle.active=mobility>.26*N*N&&M<2*N;'
  assert z.count(c)==1;z=z.replace(c,c[:-1]+'||(chronicle.mode&512);')
 if live or mode&1024:
  c='(chronicle.active?32767:131071)'
  assert z.count(c)==1;z=z.replace(c,'((chronicle.mode&1024)?32767:'+c+')')
 assert z.count('{')==z.count('}') and z.count('} chronicle;')==1
 return z
if __name__=='__main__':
 for m in [None,0,1,3,4,5,37,129,261,517,1029]:
  z=indexed(kagu(),m)
  print('indexed',m,len(z))
  if m is None and 'inspect'not in os.environ:(b/'census.cpp').write_text(z)
