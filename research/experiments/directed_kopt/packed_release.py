from compact_clock import *
def trim_numbers(z):
 sys.path.insert(0,str(k.parent/'v36'))
 from packseq import lex
 def fix(m):
  t=m.group(0)
  if re.fullmatch(r'0\.\d+',t):return t[1:]
  if re.fullmatch(r'[1-9]\d*\.0',t):return t[:-1]
  return t
 return lex.sub(fix,z)
def candidate(mode):
 return trim_numbers(shorten(price(mode)))
def fixed4():
 x={}
 for i,m in [(57,65),(58,4),(59,2049)]:
  z=candidate(m);n='pathlk'+str(i)
  name='measurecompact'+n
  dest=root/'bin/sparrow'/(name+'_min.cpp')
  if not dest.exists():checksize(name,z)
  if not dest.exists():continue
  a=dest.read_bytes()
  print(n,'compact cost',len(a)+a.count(b'\n'))
  if len(a)+a.count(b'\n')<=65536:
   x[n]=z
 return x
if __name__=='__main__':
 x=fixed4()
 if x:check(x);print(commit(x))
