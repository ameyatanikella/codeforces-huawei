from bench import *
for group in sys.argv[2:] or ['']:
 rows=collections.defaultdict(list)
 for p in (B/sys.argv[1]).glob(group+'*_trajectory.out.log'):
  data={};same={}
  for l in p.read_text().splitlines():
   tok=l.split()
   if tok[0]=='s':data[int(tok[1])]=list(map(float,tok[2:]))
   if tok[0]=='q':same[int(tok[1])]=int(tok[2])
   if tok[0]=='b':n,f,u=map(float,tok[1:])
  for i,(t,it,acc,frac,s,b,th,pr,pres,win,nb,db,ds,ns,nf,dist)in data.items():
   if i not in same:continue
   pts=2500*math.exp(f)/u
   rows[i].append([t,it/1.e6,acc/1000,pts*(1.-math.exp(s-f)),pts*(1-math.exp(b-f)),th,pr,pres,win,nb/n,db/n,ds/n,ns/n,nf/n,same[i]/(n-1),dist/n])
 print(group,len(rows.get(3,[])),'frac t M kAcc gap bestgap Temp price pres win b-vs-s newB newS unB unS final-links dist')
 for i,r in sorted(rows.items()):
  if i%5!=0 and i not in (1,2,3,4,48,49):continue
  print('%.2f'%(i*.02),*['%.3f'%st.mean(t)for t in zip(*r)])
