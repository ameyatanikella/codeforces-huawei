from common import *
from collections import defaultdict
def paired(panel,t):
 d=g/panel;meta=json.loads((d/'info.json').read_text())
 if t+'~' not in meta['tags']:return []
 assert meta['exes'][t]==meta['exes'][t+'~']
 pts={(x['id'],x['tag']):float(x['points'])for x in csv.DictReader((f/(panel+'.csv')).open())}
 pairs=[]
 for id in meta['inputs']:
  if (id,t) not in pts or (id,t+'~') not in pts:continue
  a,b=[d/(id+'_'+tag)for tag in (t,t+'~')]
  ta,tb=[p.with_suffix('.runtime').read_text().splitlines()[-1].split() for p in (a,b)]
  if ta[0]!=tb[0]:continue
  u,v=[p.with_suffix('.out').read_bytes() for p in (a,b)]
  pairs.append((id,ta[0],float(ta[1])-float(tb[1]),pts[id,t]-pts[id,t+'~'],u==v,meta['seed']))
 return pairs
if __name__=='__main__':
 for t in ['pathlk65','pathlk47','dunlin','v38']:
  a=sum([paired(panel,t)for panel in sys.argv[1:]],[])
  if not a:continue
  print(t,len(a),'fixed seed',sorted(set(x[-1]for x in a)),'identical',sum(x[4]for x in a),'same pts',sum(x[3]==0 for x in a),'net %.5f mae %.5f rms (25 cases) %.4f'%(sum(x[3]for x in a),st.mean(abs(x[3])for x in a),5*st.stdev(x[3]for x in a)))
  print('biggest diff',max(a,key=lambda x:abs(x[3])))
