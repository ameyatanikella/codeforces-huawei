from inputs import *
def extra(name,seed):
 if not(g/name).exists():
  generate(panel(seed),seed+13,2,str(g/name),6)
  print(name,'ok',flush=True)
if __name__=='__main__':
 for name,seed in [('five',81028813),('six',67872314),('seven',22716813),('eight',92271365)]:
  extra(name,seed)
