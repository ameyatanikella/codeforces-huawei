from agreement import *
def study(tag):
 ref=read([tag]);out=[]
 for (_,c),r in ref.items():
  keep=['dunlin','dunlin~','spoonbill']
  def edges(row):
   return list(zip([0]+row,row+[0]))
  points=[float(r[t]['points'])for t in keep]
  if max(points)-min(points)<1e-5:continue
  lists=[edges(list(map(int,(g/tag/(c+'_'+t+'.out')).read_text().split())))for t in keep]
  logs=(g/tag/(c+'_startlk.log')).read_text().splitlines()
  target=edges(list(map(int,(g/tag/(c+'_startlk.out')).read_text().split())))
  records=[edges(list(map(int,line.split()[2:])))for line in logs]
  allarc=Counter(w for row in lists for w in row)
  exposure=Counter()
  step=[]
  for epoch,row in enumerate(records):
   if epoch>=3:exposure.update(row)
   item=Counter(row)
   def score(cover):
    v=[sum(cover[x]for x in p)for p in lists]
    gain=25*(st.mean(p for x,p in zip(v,points)if x==max(v))-st.mean(points))
    return [paired(points,v),gain]
   overlap=st.mean(allarc[x]/len(lists)for x in row)
   unseen=[x for x in row if x not in target];new=[x for x in target if x not in row]
   both=[x for x in row if x in target]
   def support(sub):return st.mean(allarc[x]/len(lists)for x in sub)if sub else 0
   step.append([overlap,support(unseen),support(new),support(both),*score(item),*score(exposure)])
  out.append(step)
 return out
if __name__=='__main__':
 a=study('starts1')+study('starts2')
 print('N',len(a), 'epoch, agreement, removed, later new, persist, single witness r and best, running r and best')
 for i in (0,4,8,12,16,20,22,24,26,28,32,36,40):
  print(i,*[round(st.mean(x),4)for x in zip(*(q[i]for q in a))])
