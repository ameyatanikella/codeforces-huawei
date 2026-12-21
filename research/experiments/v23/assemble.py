from pathlib import Path
import sys,re
which=sys.argv[1]
assert which in ['trial','lift','heat','dual','dual2']
pack=Path('pack.py').read_text()
code=pack.split("# Macro aliases")[0]
exec(code)
Path('trial.cpp').write_text(s)
if which!='trial':
 code=Path({'lift':'build15.py','heat':'build16.py','dual':'build17.py','dual2':'build17.py'}[which]).read_text()
 exec(code)
 params={'GT':'1.18','GR':'256','LIMIT':'4','GROW':'6'} if which=='dual2' else {}
 s=re.sub(r'at(?:oi|of)\(envs\("([A-Z0-9]+)","([\d.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
 s=re.sub(r'^ *if\(getenv\("LOG"\).*?\n','',s,flags=re.M)
 if 'static bool lift' in s:
  s=s[:s.index('   if(early&&!m.type')]+s[s.index('   if(d+coin+pressure*old<=0)continue;'):]
  s=s.replace(',early=0;', ';').replace('triesC,shiftsC,','').replace(' triesC++;','').replace('shiftsC++;','')
  s=s.replace(',exploreC;', ';').replace('exploreC=0;', '').replace(',extra=exploreC&&r.range(16)<exploreC;', ';')
  s=s.replace(' int first=extra?r.range(h-l):-1;','').replace('(d==first||(spread&&k==prev))','spread&&k==prev')
  if which!='dual2':
   s=s.replace(',extendC;', ';').replace('extendC=0;', '')
   s=s.replace(' bool spread=extendC&&r.range(16)<extendC;', '').replace(' int prev=-1;', '')
   s=s.replace('  if(!force&&spread&&k==prev){\n   force=true;add(x);\n  }','')
   s=s.replace('   if(spread&&((right?coalFwd[x]:coalBwd[x])>1))prev=k+(right?1:-1);','')
 if 'static bool heatBath' in s:
  s=s.replace('noise=1;', 'noise=1;').replace(',toss;', ';').replace('toss=0;', '').replace('toss?coins[r.next()&4095]/invT:', '')
  s=s.replace(',noise=1;', ';').replace('noise?-log(-log(u)):-log(u)', '-log(-log(u))')
 s='\n'.join(l.rstrip() for l in s.splitlines())+'\n'
Path('release.cpp').write_text(s)
code=pack[pack.index('# Macro aliases'):].replace("Path('compact.cpp')","Path('ready.cpp')")
exec(code)
