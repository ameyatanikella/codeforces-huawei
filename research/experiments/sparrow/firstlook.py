"""Use the first two panels by order of availability to choose between
three sibling releases. Score choices with a report only after testing."""
from predict import *
rows="""juniperV juniperM
wakeF wakeD
wakeD bondC
bondC bondL
observeL observeM
resinA resinH
quarryW quarryA
ginkgoC ginkgoP
barrierW barrierA
orchardC orchardT
talusF talusP
censusT censusD
equalL equalM
foundryA foundryW
hemlockW hemlockA
summitT summitD
meridianI meridianF
equalNextL equalNextM
coniferA coniferR
jaybrushR jaybrushS
sawgrassA sawgrassR
saffronK saffronO
roveG roveL
spillbankD spillbankH
tidepoolR tidepoolF
reservoirH reservoirV
brassC brassM
latchP latchM
confluenceA confluenceW
equinoxC equinoxH
oliveI oliveA
basaltH basaltM""".splitlines()
signals=['score','rank','lower bill','lower risk','quality']
def votes(keys,tags):
 cells={(t,c):h for t in tags for c,h in panel(t,keys).items()}
 assert len(cells)==25*len(tags)and all(set(r)==set(keys)for r in cells.values()),(keys,tags,len(cells))
 data=raw(cells,keys)
 sel={}
 for k in signals:
  a=data[k];sel[k]=[i for i,v in enumerate(a)if v==max(a)]
 return data,sel
def report(l,r):
 a=order0();all0=list(a)
 results=defaultdict(list);tot=[]
 for j in range(l,r):
  tags=rows[j].split();keys=all0[51+3*j:54+3*j]
  assert len(keys)==3
  y=[a[k]for k in keys]
  x,y0,both=[votes(keys,t)for t in [[tags[0]],[tags[1]],tags]]
  tot.append(max(y)-st.mean(y))
  print(j+1,*keys,'official',keys[y.index(max(y))], 'score/rank',*['/'.join('+'.join(keys[i]for i in z[k])for k in signals[:2])for _,z in (x,y0,both)])
  for name in signals:
   v,w=concord(x[0][name],y0[0][name])
   for stage,(m,p) in zip(['first','second','both'],[x,y0,both]):
    u=p[name];lift=st.mean(y[i]for i in u)-st.mean(y)
    v1,w1=concord(m[name],y)
    results[name,stage].append([lift,st.mean(y[i]==max(y)for i in u),v1,w1,v,w])
 print('versions',52+3*l,'to',51+3*r,'trios',len(tot),'best possible lift %.4f'%st.mean(tot))
 print('measure      set      lift  SE   hit actual pairs local repeat')
 for (name,stage),group in results.items():
  h,w,u,v,pa,pb=map(list,zip(*group))
  print('%-11s %-6s %+.4f %.4f %4.1f %3d/%d %3d/%d'%(name,stage,st.mean(h),st.stdev(h)/len(h)**.5 if len(h)>1 else 0,sum(w),sum(u),sum(v),sum(pa),sum(pb)))
if __name__=='__main__':report(*map(int,sys.argv[1:]))
