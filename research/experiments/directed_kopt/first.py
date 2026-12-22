from compact import *
from decide import order
from shipping import publish
from baseline import contrast
from evidence import compare
def options():
 # Keep the best exploratory schedule, test the same schedule with the final
 # beam (hybrid), and include a schedule that explicitly composes donor cycles.
 r=order('coupled_a','lkcoupled')
 for x in r[:4]:print(x,flush=True)
 m=next(x['id']for x in r if x['id']!=4097)
 with (k/'shape1.json').open('x')as a:json.dump(dict(mode=m,reference=4097),a)
 return dict(pathlk01=shrink(m,'tail'),pathlk02=shrink(m,'hybrid'),pathlk03=shrink(4097,'tail'))
def test(batch):
 assert all('struct Cover{'in z and 'struct Near{'in z and 'struct Exchange{'in z for z in batch.values())
 publish(batch,goal=66290)
 tags=[]
 for name,group in [('lkhold1','nine'),('lkhold2','ten')]:
  trial(name,group,0,list(batch),3.4);tags.append(name)
  compare(tags,list(batch));contrast(tags,list(batch))
if __name__=='__main__':test(options())
