from beacon import *
def specialize(z,m):
 if not m&1024:z=section(z,'  if(lamp(1024)&&count==16){','  for(int i=0;i<N;++i)next[s.p[i]][slot]', '')
 if not m&192:
  z=section(z,' short loc[505][16];',' int next[505][16];'if ' int next[505][16];'in z else ' int16_t next[505][16];',' int focus=0;\n')
  for x in ['   if(!(iters&4095))recent.focus=(recent.focus+1)%max(1,recent.count);\n' if not m&256 else '',',loc[s.p[i]][slot]=i',',recent.loc[u][t]=N-1-recent.loc[u][t]',' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4)\n  side=recent.side(s,u,x+1,y,id,side);\n',' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4&&(r&32))\n  gap=recent.length(s,u,x+1,y,id,side,gap);\n',' side=recent.side(s,u,i,j,ref,side);\n',' if(ref>=0&&(a&32))gap=recent.length(s,u,i,j,ref,side,gap);\n']:
   if x:z=replace(z,x,'')
 if not m&32:z=section(z,'  if(lamp(32)&&(v<0||s.at(i)==v)){','  if(v<0)return false;', '')
 if not m&256:z=replace(z,'lamp(256)&&(a&8)?recent.focus:','');z=replace(z,'lamp(256)&&(r&8)?recent.focus:','')
 return z
def polarize(z,level):
 if level&1:z=replace(z,'fade=.058;', 'fade=.086;')
 if level&2:z=replace(z,' double reflect=.385;',' double reflect=.281;');z=replace(z,'    reflect+=.25;', '    reflect+=.186;')
 if level&4:z=replace(z,'limitR=.34;', 'limitR=.384;')
 if level&8:z=replace(z,'initprice=.35,pEnd=0.747;', 'initprice=.226,pEnd=0.747;')
 return z
def program(name):
 n,m,levels={
 'mr76':(0,5,1),'mr77':(1,5,3),'mr78':(0,245,1),'mr79':(1,245,1),
 'mr80':(0,5,15),'mr81':(0,5,0),'mr82':(0,197,3),'mr83':(0,309,1)
 }[name]
 z=specialize(beacon(route(n),m),m)
 z=polarize(z,levels)
 if n:z=strip_unused(lean(z))
 return trim(z)
if __name__=='__main__':
 for x in sys.argv[1:]:
  a=program(x)
  print(x,len(a))
  if os.getenv('DRY'):continue
  export(x,a,not os.getenv('DRYRUN'))
  if os.getenv('CPU'):
   from cpu import published,cpumany
   cpumany(published([x]))
