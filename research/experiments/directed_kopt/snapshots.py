from common import *
def measure(t):
 rec=read([t]);d=[]
 def edges(p):return dict(zip([0]+p,p+[0]))
 for (a,b),r in rec.items():
  h=(g/t/(b+'_startlk.log')).read_text().splitlines()
  end=list(map(int,(g/t/(b+'_startlk.out')).read_text().split()))
  nxt=edges(end);inv={w:u for u,w in nxt.items()}
  scores=float(r['startlk']['points']);rows=[]
  for line in h:
   epoch,score,*v=line.split()
   y=edges(list(map(int,v)))
   diff=[u for u,w in y.items()if w!=nxt[u]]
   seen=set();count=[]
   for u in diff:
    if u not in seen:
     n=0
     while u not in seen:n+=1;seen.add(u);u=inv[y[u]]
     count.append(n)
   assert len(seen)==len(diff)
   rows.append((scores-float(score),len(diff),len(count),max(count or [0]),len(end)))
  d.append(rows)
 return d
if __name__=='__main__':
 w=sum([measure(t)for t in sys.argv[1:]],[])
 print('epoch gap25 median gap median changes avg changes average percent # cycles median max size, mean max')
 for e in [0,8,12,16,18,20,22,24,26,28,30,32,34,36,38,40]:
  y=[v[e]for v in w];d,a,b,c,n=zip(*y)
  print(e,' '.join('%.4f'%z for z in (25*st.mean(d),st.median(d),st.median(a),st.mean(a),100*st.mean(x/l for x,l in zip(a,n)),st.mean(b),st.median(c),st.mean(c))))
