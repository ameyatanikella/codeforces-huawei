from dual import *
from candidate import scarce,freeze
def market(s,rate='.64',focus='.56'):
 s=change(s)
 i=s.index(' int frequency=');j=s.index(' void run(const State&s,double scale)',i)
 s=s[:i]+''' // A message to y uses the best alternative other than y.
 // The runner-up is sufficient for every exclusion in a row or column.
 static constexpr int frequency=131072,iters=3;
 static constexpr double blend='''+rate+',use='+focus+',toll=.09;\n'+s[j:]
 return s
def price(s):
 s=sub(s,'  if(z<low)g=k,low=z;','  z-=.72*(res[x]+bid[y]);\n  if(z<low)g=k,low=z;')
 return s
if __name__=='__main__':
 for label in sys.argv[1:]:
  s=batch(base())
  if 'cap' in label:s=scarce(s)
  if 'plain' in label:s=price(s)
  elif 'light' in label:s=market(s,'.3','1.')
  else:s=market(s)
  freeze(label,s)
