"""Use the reference only to label a generated case. Do not include
the reference in the primary comparison. Include it as a sensitivity
check. Threshold was defined before this grouping."""
from predict import *
def measure(tags,start,end,ref):
 o=order0()
 keys=list(o)[start:end];assert len(keys)==end-start
 block=defaultdict(dict)
 ages=defaultdict(int)
 for t in tags:
  data=panel(t,keys+[ref]);assert len(data)==25
  for c,row in data.items():
   assert all(k in row for k in keys+[ref])
   ages[t]+=-row[ref][1]>=.995
   block[t,c]=row
 print(start+1,end,ref,'input counts spending at least .995 of budget',dict(ages))
 for all0 in [0,1]:
  ks=[k for k in keys if all0 or k!=ref];y=[o[k]for k in ks]
  for g in ['all','binding','slack']:
   cells={k:row for k,row in block.items() if g=='all'or(-row[ref][1]>=.995)==(g=='binding')}
   if len(cells)<2:continue
   raw0=raw(cells,ks)
   def stats(name):
    x=raw0[name];a,b=concord(x,y)
    return '%+.3f %4d/%4d'%(corr(x,y),a,b)
   print('%7s %2d versions %3d inputs'%(g,len(ks),len(cells)),*[stats(n)for n in ['score','rank','lower bill']])
if __name__=='__main__':
 print('score r pairs, rank r pairs, lower bill r pairs')
 p='bondC bondL resinA resinH quarryW quarryA'.split()
 for a,h in [(22,63),(22,51),(51,63)]:measure(p,a,h,'dunlin')
 measure(['orchardC','orchardT'],51,75,'kagu')
 if 'cove'in sys.argv:
  measure(['coveB','coveS'],51,75,'kagu')
  measure(['coveB','coveS'],75,99,'kagu')
