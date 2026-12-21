from panel import *
def paired(tag,*names):
 data=read(tag)
 def points(g,n):
  return st.mean(float(g[k]['points']) for k in [n,n+':r'] if k in g)
 def report(a,b):
  diff=[25*(points(g,a)-points(g,b))for g in groups if a in g and b in g]
  if len(diff)<2:return
  n=len(diff);se=st.stdev(diff)/math.sqrt(n)
  print(f'{a} - {b} | {n} | {st.mean(diff):+.3f} | {se:.3f} | {st.median(diff):+.3f} | {sum(x>1e-8 for x in diff)}/{sum(x< -1e-8 for x in diff)}')
 groups=list(data.values())
 print('mean SE median W/L')
 for a,b in zip(names[::2],names[1::2]):report(a,b)
if __name__=='__main__':paired(*sys.argv[1:])
