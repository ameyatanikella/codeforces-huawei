import sys,re,subprocess as sp
from pathlib import Path
name=sys.argv[1]
s=Path('versions/compact/undertow.cpp').read_text()
raw=Path('research/sources/former_names/solver_undertow.cpp').read_text()
if name.startswith('twin'):
 n=int(name[-1])
 target='anneal(Jh,Vb,TL*(N<50?.962:cutoff),.7);'
 prefix='if(N>=50&&cur.cost<=B){int laps='+str(n)+';double a=elapsed(),end=TL*.935;for(int lap=0;lap<laps&&elapsed()<end;lap++){if(lap){cur=BEST;net.n=0;net.next=net.start;flow={};drift={};memory0={};}anneal(cur,rng,a+(end-a)*(lap+1)/laps,.7);if(net.n&&elapsed()<end){cur=BEST;net.solve(cur,min(end,elapsed()+TL*.012));}}}else '
 s=s.replace(target,prefix+target)
 raw=raw.replace('anneal(cur,rng,TL*(N<50?.962:cutoff),.7);',prefix+'anneal(cur,rng,TL*(N<50?.962:cutoff),.7);')
elif name.startswith('sonar'):
 n=int(name[-1])
 q=['','.35','-.33','.65','.19'][n]
 extra='if(Vc>.23&&Vc<.94){double targetNov=.19*pow(1.-Vc,2)+.002;double signedErr=clamp(log((flow.nov+.006)/(targetNov+.006)),-1.,1.);ratio*=exp('+q+'*signedErr);}'
 s=s.replace('ratio*=Kw.response;', 'ratio*=Kw.response;'+extra)
 raw=raw.replace('ratio*=flow.response;', 'ratio*=flow.response;\n     '+extra.replace('Vc','frac'))
 if n>=3:
  extra='if(Xp>=Tb){if(flow.nov<.03){layers=16;Lh*=1.8;}else layers=7;}'
  s=s.replace('Lh=recovery/Uv;', 'Lh=recovery/Uv;'+extra)
  raw=raw.replace('extension=recovery/invT;', 'extension=recovery/invT;\n  '+extra.replace('Xp','fraction').replace('Tb','origin').replace('Lh','extension'))
else:raise ValueError
p=Path('versions/compact/'+name+'.cpp')
assert 64498<len(s) and len(s)+s.count('\n')<=65536
p.write_text(s)
r=Path('research/sources/former_names/solver_'+name+'.cpp')
r.write_text(raw)
def fingerprint(s):
 x=0
 for c in ''.join(s.split()):x=(31*x+ord(c))%2**32
 return x
print(name,len(s)+s.count('\n'),fingerprint(s),flush=True)
def expand(p):
 return b''.join(sp.check_output(['g++-16','-std=c++23','-E','-P',p]).split())
assert expand(p)==expand(r)
sp.run(['g++-16','-O3','-march=native','-std=c++23',p,'-o','bin/crest914/'+name],check=True)
