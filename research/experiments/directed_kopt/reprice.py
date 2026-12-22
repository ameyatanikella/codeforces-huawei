from oncerelease import *
if __name__=='__main__':
 x=options()
 for name,code in x.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 confirm(x,'lkcharge',(10,11))
