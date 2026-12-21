"""Compare the three omissions selected in the initial two groups
with the rest. Avoid using the same reference observation in each group."""
from meridian_results import *
choose=('credit','rescue','relief')
def se(a):return '%+.4f (%.4f)'%(st.mean(a),st.stdev(a)/len(a)**.5)
def assess_group(tags):
 r=load(tags)
 assert len(r)==25*len(tags)
 weights=[1. if n in choose else 0. for n in axes]
 assert sum(weights)==3
 def get(g,j):return 25*st.mean(x[0]for x in g['meridian:'+str(j)])
 a=[];b=[];f=[]
 for (panel,k),g in r.items():
  early=st.mean(get(g,i)for i,w in enumerate(weights,1)if w)
  other=st.mean(get(g,i)for i,w in enumerate(weights,1)if not w)
  full=get(g,0)
  a.append(early-other);b.append(early-full);f.append(other-full)
 print(' '.join(tags),'n',len(r),'three minus rest',se(a),'vs full',se(b),'rest vs full',se(f),sum(x>0 for x in a),sum(x<0 for x in a))
if __name__=='__main__':
 assess_group(['meridianI','meridianF'])
 assess_group(['meridianS','meridianM'])
 if 'extra'in sys.argv:assess_group(['saffronK','saffronO','saffronR','saffronB'])
