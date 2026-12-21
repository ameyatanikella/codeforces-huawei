from pathlib import Path
import sys,csv,math,statistics as st
from collections import defaultdict
def comparison(fname):
 groups=defaultdict(dict)
 for x in csv.DictReader(open(fname)):
  assert int(x['valid'])==1
  arm=x['arm']
  if arm.startswith('lab:FD=.07:STRENGTH=.55:COST=.55:ST=0'):arm='dual'
  groups[x['family'],x['file']][arm]=float(x['points'])
 for tag in (['proxy','other','shift','all'] if fname.startswith('second') else ['all']):
  h=[g for (f,_),g in groups.items()if (tag=='all' or f.startswith(tag))and 'dual'in g and 'v22'in g]
  if len(h)<2:continue
  pts=lambda a,b:[d[a]-d[b] for d in h]
  D=pts('dual','v22')
  print(fname,tag,len(h),'25 equivalent dual vs v20, v21, frozen v22',*[round(25*st.mean(pts('dual',a)),4) for a in ['v20','v21','v22']],'SE vs v22',round(25*st.stdev(D)/math.sqrt(len(D)),4),'WLT',sum(v>1e-8 for v in D),sum(v< -1e-8 for v in D),sum(abs(v)<=1e-8 for v in D))
for f in sys.argv[1:]:comparison(f)
