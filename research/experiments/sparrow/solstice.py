from workshop import *
from foreshore import audit,run,evaluate,build
import timetable
import statistics as st
# Hundredths of a normal one-eighth share to add across the walk.
profiles=[
 [0]*8,
 [0,0,0,24,24,0,-12,-36],
 [0,0,0,12,12,0,-6,-18],
 [0,0,5,30,30,0,-18,-47],
 [0,0,0,-24,-24,0,12,36],
 [0,0,0,18,18,0,0,-36],
 [0,0,0,0,0,0,0,0]]
def make(z,m=None):
 live=m is None
 z=timetable.make(z,None if live else m)
 assert all(sum(q)==0 for q in profiles)
 s='duration[i]=(mode>>i&1)?1.72:.28;'
 if live:
  a='{'+','.join('{'+','.join(map(str,q))+'}'for q in profiles)+'}'
  h='constexpr int bump[][8]='+a+';duration[i]=1.+.01*bump[mode][i];'
 else:h='constexpr int bump[8]={'+','.join(map(str,profiles[m]))+'};duration[i]=1.+.01*bump[i];'
 assert z.count(s)==1
 return z.replace(s,h)
trials=['solstice:'+str(i) for i in range(len(profiles))]
base=['foresp','falcon_min','loon_min','gallinule_min','tody_min','redwing_min','pratincole_min']
def prep():
 src=Path('versions/compact/spinnaker.cpp')
 save('foresp',src.read_text())
 for k in base[1:]:assert (b/(k+'.cpp')).read_bytes()==Path('versions/compact',k[:-4]+'.cpp').read_bytes()
 assert (b/'foresp.cpp').read_bytes()==src.read_bytes()
 save('solstice',safe(make(dunlin())))
 sp.run(['bash',d/'compile.sh','solstice','foresp'],check=True)
def results(tags):
 data,clu=audit(tags)
 def score(v,ref,k):
  ls=[[25*(float(r['solstice:'+str(v)]['points'])-st.mean(float(r[t]['points'])for t in ref))for i,r in data.items()if clu[i]==q]for q in sorted(set(clu.values()))]
  t=list(map(st.mean,ls))
  print(v,'vs',k,'%+.4f %.4f'%(st.mean(t),st.stdev(t)/5),'families positive',sum(x>1e-8 for x in t),'by panel',' '.join('%+.3f'%st.mean(z)for z in zip(*ls)))
 for i in range(1,6):score(i,[trials[0],trials[6]],'control')
 score(1,[trials[4]],'opposite')
 score(6,[trials[0]],'identity')
 evaluate(tags,trials+base)
if __name__=='__main__':
 if 'prep'in sys.argv:prep()
 if 'test'in sys.argv:
  run('solsticeF',0,trials+base);results(['solsticeF0'])
 if 'reserve'in sys.argv:
  for i in range(1,5):run('solsticeF',i,trials+base)
  results(['solsticeF'+str(i)for i in range(1,5)])
