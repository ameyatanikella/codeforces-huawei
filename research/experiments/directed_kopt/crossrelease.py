from matched import compare as show_paired
from doublefreeze import *
from balanced_clock import test
def picked():
 # The four-cut discount alone already overlaps Spoonbill. Pair that
 # correction with the newly successful deepening rule for the first arm.
 return {'pathlk29':releaseFour(2,extend(4)), 'pathlk30':releaseFour(12), 'pathlk31':releaseFour(15)}
def issueFour():
 x=picked()
 if not all((g/q).exists()for q in x):publish(x,goal=66290)
 for name,code in x.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 return list(x)
def holdFour(labels,number):
 names=issueFour()
 tag='lkcross_'+str(number)
 test(tag,'balance'+str(number),0,names+['judge403035776','pathlk23','pathlk15','pathlk26'],3.6,634158+number)
 labels.append(tag);show_paired(names+['pathlk26'],labels)
if __name__=='__main__':
 sets=[]
 for i in [13,14]:
  tag='lkcross_'+str(i)
  if (f/(tag+'.csv')).exists():
   assert len(read([tag]))==25
   sets.append(tag)
   show_paired(list(picked())+['pathlk26'],sets)
  else:holdFour(sets,i)
