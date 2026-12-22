from transfer import *
if __name__=='__main__':
 names=['dunlin04','dunlin05','spoonbill~','judge403035776','pathlk01','pathlk04','pathlk07','pathlk12','pathlk15']
 runs=[]
 for tag,family,seed,tl in [('lkctl_a','balance2',78061257,3.16),('lkctl_b','balance3',18732492,3.67)]:
  trial(tag,family,0,names,tl,seed)
  runs.append(tag)
  measure(runs)
