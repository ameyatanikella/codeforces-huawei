from build import *
from bands import donor
s=(d/'crowd.cpp').read_text()
def grouped(s,mode):
 # Compare by displacement after bringing archived positions into the live orientation.
 s=s.replace(' double quality[16]{};', ' short coord[505][16];double quality[16]{};').replace('  quality[slot]=qualityNow;', '''  for(int k=0;k<N;k++)coord[s.p[k]][slot]=mirrored?N-1-k:k;
  quality[slot]=qualityNow;''')
 s=s.replace('hit[j]+=row[j]==s.p[k+1];', 'hit[j]+=MEASURE;'.replace('MEASURE',mode))
 return s
v={'locality':grouped(s,'abs(int(coord[s.p[k]][j])-(mirrored?N-1-k:k))<=4'),'territory':grouped(s,'abs(int(coord[s.p[k]][j])-(mirrored?N-1-k:k))<=max(4,N/22)'),'joint':donor(s,0)}
compile_cases(v,sys.argv[1:])
