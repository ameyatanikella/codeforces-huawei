from common import *
def contrast(tags):
 rows=read(tags)
 names=['dunlin','spoonbill','judge403035776','pathlk04','pathlk05']
 def raw(d,k):return float(d[k]['points'])
 def est(d,k):
  a=raw(d,k)
  return .5*(a+raw(d,k+'~'))if k+'~'in d else a
 for n,m in [(names[2],names[0]),(names[2],names[1]),(names[3],names[2]),(names[4],names[2]),(names[3],names[0]),(names[4],names[0])]:
  y=[25*(est(v,n)-est(v,m))for v in rows.values()]
  u=sorted(y)
  print(n,m,'n',len(y),'%+.4f SE %.4f drop2 %+.4f trimmed %+.4f'%(st.mean(y),st.stdev(y)/len(y)**.5,st.mean(u[:-2]),st.mean(u[2:-2])),sum(x>1e-8 for x in y),sum(x<-1e-8 for x in y))
 for n in names[:3]:
  t=[25*(raw(v,n)-raw(v,n+'~'))for v in rows.values()]
  print(n,'repeat scatter %.4f'%(st.stdev(t)/5))
if __name__=='__main__':contrast(sys.argv[1:]or['lkmatch','lkmatchb'])
