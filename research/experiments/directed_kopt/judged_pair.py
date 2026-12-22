from common import *
def rows(name):return [float(z['points'])for z in csv.DictReader((k/(name+'.csv')).open())]
x=rows('403035776');y=rows('403036636')
for n in ['first','dunlin','spoonbill']:
 a,b=(y,x) if n=='first'else ([.5*(u+v)for u,v in zip(x,y)],[.5*(float(t[n])+float(t[n+'00a' if n=='dunlin' else n+'b'])) for t in csv.DictReader((f/'comparison.csv').open())])
 d=[u-v for u,v in zip(a,b)]
 print(n,sum(z>1e-8 for z in d),sum(z< -1e-8 for z in d),sum(abs(z)<=1e-8 for z in d),'%+.4f SE %.4f excl23 %+.4f test23 %+.5f median %+.4f'%(sum(d),5*st.stdev(d),sum(d)-d[22],d[22],25*st.median(d)))
 print('largest swings',[(i+1,round(d[i],4))for i in sorted(range(25),key=lambda i:-abs(d[i]))[:4]])
