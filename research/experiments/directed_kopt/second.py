from pack2 import *
from baseline import contrast
from evidence import compare
from decide import order
def batch():
 a=restored();b=order('lkoscreen','lkorbit')[0]
 print(b,flush=True)
 assert 'cycleCoverPath' in a and 'struct Band{'in a and 'struct Exchange{'in a
 x={'pathlk04':a}
 if b['mean']>-.05:
  x['pathlk05']=fixed(orbitfixed(b['id']),'mp')
 return x
def hold(x):
 for name,group,sib,tl in [('lkreturn1','eleven',0,2.4),('lkreturn2','twelve',0,3.4)]:
  trial(name,group,sib,list(x),tl)
  tags=['lkreturn1']if name=='lkreturn1'else['lkreturn1','lkreturn2']
  compare(tags,list(x));contrast(tags,list(x))
if __name__=='__main__':
 x=batch()
 publish(x,goal=66290)
 hold(x)
