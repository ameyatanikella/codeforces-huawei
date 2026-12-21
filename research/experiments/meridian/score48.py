from panel import *
from validate import effect
def detail(tags,n,refs='kagu,dunlin'):
 for k in refs.split(',')+['kagu,dunlin','kagu,dunlin,mr36,mr37,r4raw']:
  print(k,end=' ');effect(tags,n,k.split(','))
if __name__=='__main__':
 for k in sys.argv[2:]:detail(sys.argv[1],k)
