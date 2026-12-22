from lab import *
def summary(tags):
 rows=read(tags)
 ds=[]
 for c,row in rows.items():
  a,b,v,w=map(lambda key:float(row[key]['points']),['dunlin','dunlin~','spoonbill','spoonbill~'])
  ds.append([25*x for x in [(a+b-v-w)*.5,a-b,v-w,a-v,b-w]])
 for n,d in zip(['paired averages D-S','D1-D2','S1-S2','D1-S1','D2-S2'],zip(*ds)):
  s=st.mean(d)
  e=st.stdev(d)/math.sqrt(len(d));u=sum(v>1e-8 for v in d);l=sum(v< -1e-8 for v in d)
  print(n,'n',len(d),'%+.4f SE %.4f 95%% %.4f .. %.4f |mean| %.3f'%(s,e,s-2.01*e,s+2.01*e,st.mean(map(abs,d))),u,l,len(d)-u-l)
if __name__=='__main__':summary(sys.argv[1:]or['matched0','matched1'])
