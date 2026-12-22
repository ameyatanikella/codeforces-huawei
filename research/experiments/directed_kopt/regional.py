from common import *
from matched import compare
from collections import defaultdict
def evaluate(tag,choices):
 data=read([tag])
 meta=json.load((g/tag/'info.json').open())
 desc={r['id']:r for r in json.load((g/meta['group']/'manifest.json').open())['cases']}
 print('condition                        N  ' + ' '.join(choices))
 groups=defaultdict(list)
 for (_,key),r in data.items():
  p=desc[key]
  get=lambda name:float(r[name]['points'])
  control=st.mean(map(get,['dunlin','dunlin~','spoonbill','judge403035776']))
  v=[25*(get(n)-control)for n in choices]
  for q in ['all','few edges'if p['arcs']<p['n'] else 'many edges', 'large' if p['n']>=400 else 'smaller','narrow'if p['mean_span']<.38*p['n']else 'wide']:
   groups[q].append(v)
 for l,vs in groups.items():
  print('%17s'%l,len(vs),*['%+.3f'%st.mean(y)for y in zip(*vs)])
if __name__=='__main__':evaluate(sys.argv[1],sys.argv[2:])
