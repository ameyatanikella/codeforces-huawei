from workshop import *
from firelight import choices
def test():
 sp.check_call([sys.executable,d/'conifer_cases.py'])
 tags=[]
 for i,(group,key)in enumerate(zip(['ascent','arroyo','crater','clearing'],[7643024,4208592,3108572,1016473])):
  tag='firelight'+str(i)
  trial(tag,group,1,[a+'_min'for a in choices]+['fireline:'+str(m)for m in [0,1,3,5,9,17,33,65,129,257,513,1025]],2.19,key)
  tags.append(tag)
  summary(tags)
  sp.check_call([sys.executable,d/'firestudy.py',*tags])
if __name__=='__main__':test()
