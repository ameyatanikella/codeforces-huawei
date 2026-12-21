from compare import *
def report(tag,names,ref):
 rows=[]
 for c,g in read(tag).items():
  if not all(k in g for k in [*names,*ref]):continue
  def each(k):return [g[a]for a in (k,k+':r',k+'@3.60') if a in g]
  def get(keys,fn):
   return st.mean(st.mean(fn(x)for x in each(k))for k in keys)
  def calc(k):
   x=get(k,lambda w:float(w['points']))
   scale=25*get(ref,lambda w:float(w['points']))
   return [x*25,-scale*get(k,lambda w:float(w['cost'])/float(w['budget'])),-scale*.002*get(k,lambda w:float(w['risk']))]
  d=calc(ref);a=calc(names);dy,m,r=[x-y for x,y in zip(a,d)];f=fingerprint(c,g[ref[0]])
  z=[(k,calc([k])[0]-d[0])for k in g if not k.startswith('v')and ':r'not in k]
  s=st.stdev(x for k,x in z)
  rows.append((dy,m,r,dy-m-r,s,c,*[f[k]for k in ('width','density','bill','quality','risk')],len([p for _,p in z if p<dy-.0001]),len(z)))
 print('delta bill risk quality sigma label width density C/B G/n E/n betterThan count')
 for y,m,r,q,d,c,*a in sorted(rows):
  print(' '.join('%+.3f'%x for x in (y,m,r,q,d)),c,*('%.3g'%x for x in a))
if __name__=='__main__':report(sys.argv[1],sys.argv[2].split(','),sys.argv[3].split(','))
