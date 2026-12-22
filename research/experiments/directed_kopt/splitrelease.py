from matched import compare as show_paired
from splitfreeze import *
from verifyfan import withfan
from balanced_clock import test
def chosen():
 plans=((1024,False),(1024,True),(1040,True))
 assert plans
 x={'pathlk'+str(32+i):freeze(mode,extra=extra)for i,(mode,extra)in enumerate(plans)}
 x['pathlk35']=withfan(extend(4))
 return x
def issueFive():
 x=chosen()
 for names in (['pathlk35'],['pathlk32','pathlk33','pathlk34']):
  if not all((g/q).exists()for q in names):publish({n:x[n]for n in names},goal=66290)
 for name,code in x.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 return list(x)
def holdFive(tags,number,sib=1):
 names=issueFive()
 tag='lkpair_'+str(number)
 test(tag,'balance'+str(number),sib,names+['judge403035776','pathlk15','pathlk26','pathlk31'],3.6,516657+number)
 tags.append(tag);show_paired(names+['pathlk26','pathlk31'],tags)
if __name__=='__main__':holdFive([],17,0)
