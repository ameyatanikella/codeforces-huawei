from make import D,base,substitute as sub
from pathlib import Path
pilot=(D/'contrast.cpp').read_text()
cc=pilot[pilot.index('struct Critic {'):pilot.index('static void rerank(')]
cc=cc.replace(' int option=atoi(envs("CONTRAST","0"));','').replace('double rival=atof(envs("RIVAL",".35"));','static constexpr double rival=.35;').replace('double coef=atof(envs("LEARN",".55")),pop=atof(envs("PERSIST","0"));','static constexpr double coef=.55;')
cc=cc.replace('double alternative','bool alternate').replace('alternative>-1e10&&option==1?alternative*scale:','').replace('option==1?archive[count-32+j]:','').replace('if(option!=1)','').replace('option==2&&alternative>-1e10','alternate').replace('+pop*h/32.','')
cc='''// Learn from actual accepted snapshots in batches of 32. When the
// trellis also receives a provisional order, reduce the priority of
// its differing successors and favor the corresponding accepted links.
'''+cc
s=(D/'strata36.cpp').read_text()
s=sub(s,'static void rerank(',cc+'static void rerank(')
s=sub(s,'  int k=count++;\n  while(k&&key[k-1]<value)', '''  if(critic.stamp-critic.last[u][v]<=4)value+=critic.reward[u][v];
  int k=count++;
  while(k&&key[k-1]<value)''')
s=sub(s,'    rejected.best=-1e30;', '''    critic.teach(s,win,net.n,net.p,scal,(net.n&1)&&rejected.best>-1e29);
    rejected.best=-1e30;''')
assert 'option==' not in s and 'alternative>' not in s
assert base[base.index('struct Trellis{'):base.index('static Trellis net;')] in s
(D/'contrast36.cpp').write_text(s)
Path('research/sources/former_names/solver_contrast36.cpp').write_text(s)
