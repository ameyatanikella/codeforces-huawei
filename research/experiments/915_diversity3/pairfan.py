from build import *
s=(d/'splice.cpp').read_text()
def pair(s,rule,gate,when):
 t=s.replace('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;''')
 t=t.replace('  if(t==2){\n   int g=-1;', '  if(t==WHEN&&GATE){\n   int g=-1;'.replace('WHEN',str(when)).replace('GATE',gate))
 return t.replace('int z=recent.next[y][(a>>22)&15];if(z>=0)g=s.pos[z];',rule)
own='int z=recent.next[y][a>>60];if(z>=0)g=s.pos[z];'
alt='int h=a>>60;int z=recent.next[y][h];if(z==v)z=recent.next[y][recent.alternative(y,h,(a>>22)&255)];if(z>=0)g=s.pos[z];'
# Choose one saved route for both joins when possible, avoiding repeated offers of the current link.
v={'bond':pair(s,own,'true',2),'both':pair(s,alt,'true',2),'coupled':pair(s,own,'e==v',1),'unite':pair((d/'crowd.cpp').read_text().replace('  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;',s[s.index('  if(t==2){\n   int g=-1;'):s.index('  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;')]+'  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;'),own,'true',2)}
compile_cases(v,sys.argv[1:])
