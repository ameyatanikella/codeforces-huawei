from regime_profile import *
import regime_profile as rp
def features():
 def fast(name):
  group=json.load((g/name/'info.json').open())['group']
  return {r['id']:r for r in json.load((g/group/'manifest.json').open())['cases']}
 rp.attrs=fast
 data=rp.collect();groups=defaultdict(list)
 for r in data:groups[r['name']].append(r)
 ans=[]
 for group,cells in groups.items():
  d=g/group;meta=json.load((d/'info.json').open())
  candidates=[t for t in meta['tags'] if t.startswith('pathlk')and t[6:].isdigit()and int(t[6:])>=26]+['dunlin','dunlin~','spoonbill','judge403035776']
  pts={(r['id'],r['tag']):float(r['points'])for r in csv.DictReader((f/(group+'.csv')).open())}
  for r in cells:
   id=r['idx']; n=r['n']
   chosen=sorted(candidates,key=lambda a:-pts[id,a])
   def route(t):return [int(v) for v in (d/(id+'_'+t+'.out')).read_bytes().split()]
   def arr(t):
    y=route(t);nxt=[0]*(n+1);at=[0]*(n+1)
    for i,u in enumerate(y):
     at[u]=i;nxt[y[i-1] if i else 0]=u
    return nxt,at
   seq=[arr(t) for t in chosen]
   def pair(i,j):
    a,b=seq[i][0],seq[j][0]
    rev=[0]*(n+1)
    for u,v in enumerate(b):rev[v]=u
    inv=[rev[v]for v in a]
    cnt=0;big=0;long=0;edits=0
    for x in range(n+1):
     if x==inv[x]or inv[x]<0:continue
     size=0
     while inv[x]>=0:
      y=inv[x];inv[x]=-1;x=y;size+=1
     cnt+=1;edits+=size;big=max(big,size);long+=size*(size>=20)
    d=sum(abs(u-v)for u,v in zip(seq[i][1],seq[j][1]))
    return edits,cnt,big,long,d/n
   pairs=[pair(0,t)for t in range(1,len(chosen))]
   mean=lambda v:st.mean(v)
   count=[sum(a[k]==seq[0][0][k]for a,b in seq[1:])for k in range(n+1)]
   a,b,c,h,m=map(mean,zip(*pairs))
   ans.append(dict(**r,peers=len(chosen)-1,moving=a,cycles=b,max_cycle=c,long_mass=h,shift=m,orphan=count.count(0),rare=sum(v<=1 for v in count),common=count.count(len(chosen)-1),p2=pairs[0][0],leader=chosen[0]))
 return ans
def summary(d):
 def row(t,a):
  if not a:return
  x=lambda tag:st.mean(r[tag]for r in a)
  tot=lambda q:sum(r[q]for r in a)
  print('%11s %3d n%3d sd%.3f change%3d /%3d (%.1f%%) cycles %2.1f long %.0f%% biggest%.0f shift%.1f unique %.1f common%.0f'%(t,len(a),x('n'),x('sd'),x('p2'),x('moving'),100*tot('moving')/tot('n'),x('cycles'),100*tot('long_mass')/max(1,tot('moving')),x('max_cycle'),x('shift'),x('orphan'),x('common')))
 row('all',d)
 row('high sd',sorted(d,key=lambda x:-x['sd'])[:len(d)//4])
 row('wide_500',[r for r in d if r['density']<2 and r['n']>410 and r['span']>.40])
 row('dense_500',[r for r in d if r['density']>=3 and r['n']>410])
 row('free',[r for r in d if r['density']==0 and r['span']>.99])
 for i in range(4):
  a=sorted(d,key=lambda r:r['moving']/r['n'])
  row('edits'+str(i),a[i*len(a)//4:(i+1)*len(a)//4])
if __name__=='__main__':
 d=features();summary(d)
 with (k/'structure_profile.csv').open('w')as file:
  w=csv.DictWriter(file,fieldnames=list(d[0]));w.writeheader();w.writerows(d)
