from vaccompact import *
def batch():
 return {'pathlk17':compact(2),'pathlk18':compact(16),'pathlk19':compact(2,True)}
def hold(x):
 tags=[]
 for tag,group,tl,seed in [('lkvac_b','balance4',3.35,217431),('lkvac_c','balance5',3.78,115429)]:
  trial(tag,group,0,list(x)+['judge403035776','pathlk15'],tl,seed)
  tags.append(tag);report(tags,list(x)+['pathlk15']);data(tags,list(x))
if __name__=='__main__':
 x=batch();publish(x,goal=66290);hold(x)
