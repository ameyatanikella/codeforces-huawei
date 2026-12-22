from pathlib import Path
import sys
name=sys.argv[1]
def get(n):return Path('research/sources/former_names/solver_'+n+'.cpp').read_text()
s=get('atlasx')
def splice(src,start,end,into=None):
 global s
 a=src.index(start);b=src.index(end,a)
 i=s.index(into or start);j=s.index(end,i)
 s=s[:i]+src[a:b]+s[j:]
if name in ['celestial','sextant','horizonx']:
 g=get('gannetx')
 splice(g,'// Project the joint','static void makeCandidates()', 'static void alternatives(')
 s=s.replace('    if(!net.n&&frac>=net.next){','''    static double reprice=.283;
    if(frac>=reprice&&!altered){
     reprice+=.29;''')
if name in ['sextant','azimuthx','octantx','bearingx']:
 x=get(dict(octantx='jetx',azimuthx='streamx',bearingx='foilx',sextant='foilx')[name])
 splice(x,'static bool chainStep','struct Survival')
 splice(x,'    if(d+grant>bump','   if(d+coin+pressure*old<=0)')
 if name=='octantx':s=s.replace('nextK=30;stepK=5','nextK=24;stepK=4')
if name=='horizonx':
 a=s.index('  // Quote a complete')
 b=s.index('  int k=count++;',a)
 s=s[:a]+s[b:]
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
