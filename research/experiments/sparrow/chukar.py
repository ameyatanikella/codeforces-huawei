from fulmar import *
def context(formula):
 z=razorbill()
 a=z.index(' struct Choice{int v,visits;')
 e=z.index('} wake;',a)
 z=z[:a]+(d/'woodlark.inc').read_text().replace('MERIT',formula)+z[e:]
 z=z.replace('wake.pick(u,s.at(x+1),r,false)','wake.choose(s,u,x,r)').replace('wake.pick(u,s.at(i),a,true)','wake.choose(s,u,i-1,a)')
 assert z.count('wake.choose(')==2 and 'wake.pick('not in z
 return z
def chukar():return context('double(q.returns)*(1.+1.7*support)')
def treepie():return context('double(q.returns)/(1.+12.*dist)')
def towhee():return context('double(q.span+2*q.returns)*(1.+.72*support)/(1.+4.5*dist)')
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
