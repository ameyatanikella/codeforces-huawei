s=s.replace('struct LinkHistory{',(d/'conflict.inc').read_text()+'\nstruct LinkHistory{')
s=s.replace(' makeCandidates();',' makeCandidates();market.build();')
s=s.replace('  int k=count++;','  int k=count++;')
s=s.replace('blend*fresh-drop*(i+1==j);','blend*fresh-drop*(i+1==j)+market.prior[u][v];')
if tag=='construct':
 exec((d/'seed.py').read_text())
