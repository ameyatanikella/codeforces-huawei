"""Omit one changed factor in the complete solver. Estimate its marginal
benefit inside the new combination separately from the deployment builds."""
from release_pairs import *
from meridian import axes
b=Path('bin/sparrow')
def examine(tags):
 rows=load(tags)
 assert len(rows)==25*len(tags)
 signals=defaultdict(list)
 for (t,c),g in rows.items():
  q={}
  for i in [99,*range(9)]:
   key='meridian:'+str(i)
   assert len(g[key])==1
   log=(b/t/(c+'_'+key+'.log')).read_text().splitlines()
   it,ac=map(int,next(h for h in log if h.startswith('meridian ')).split()[1:])
   assert it>ac>0
   q[i]=(g[key],it,ac)
  for m,item in [(99,'combined'),*enumerate(axes,1)]:
   h,a,r=q[0];v,x,y=q[m]
   signals[item].append((t,[*compare_pair(h,v),100*math.log(a/x),100*math.log(r/y)]))
 print('Full minus initial setting or full minus omission. N',len(rows))
 print('term score SE W/L bill risk quality log steps log accepted panels')
 for item,rr in signals.items():
  a,*more=zip(*(v for t,v in rr))
  print('%-13s %+.4f %.4f %2d/%2d'%(item,st.mean(a),st.stdev(a)/len(a)**.5,sum(z>1.e-7 for z in a),sum(z< -1.e-7 for z in a)),
    *['%+.3f'%st.mean(x) for x in more],*['%+.3f'%st.mean(v[0]for t,v in rr if t==tag)for tag in tags])
 assess(tags,['kagu_min','spoonbill_min','dunlin_min','seriema_min','spinnaker','v36d','v38_original','falcon_min','meridian:99','meridian:0','courser_min','sunbird_min','kinglet_min','palmchat_min','gallinule_min','sapsucker_min'])
if __name__=='__main__':examine(sys.argv[1:])
