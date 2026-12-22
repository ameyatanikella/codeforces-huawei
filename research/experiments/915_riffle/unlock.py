from build import *
s=(d/'recall.cpp').read_text()
def locked(expression,policy):
 a=s.replace('static int dormant[505],ndormant=0;', 'static uint8_t frozen[505];static int dormant[505],ndormant=0;').replace('  ndormant=0;', '  ndormant=0;fill_n(frozen,N,0);').replace('dormant[ndormant++]=u;', 'frozen[u]=1,dormant[ndormant++]=u;')
 return a.replace('  if(z<low)g=k,low=z;', '''  if(frozen[x])z+=AMOUNT*scal;
  if(z<low)g=k,low=z;'''.replace('AMOUNT',expression)).replace('  tc=reply.entries(s,g,options,tc);', '''  tc=reply.entries(s,g,options,tc);
  RULE'''.replace('RULE',policy))
v={'shatter':locked('-.25','if(frozen[u]&&span==10)trials=48;'),
   'shield':locked('.19','if(!frozen[u]&&tc>=3&&span==10)trials=18;'),
   'widen':s.replace('  int u=tails[r.range(n)],i=s.pos[u]+1,j;', '  int u=ndormant&&r.range(3)==0?dormant[r.range(ndormant)]:tails[r.range(n)],i=s.pos[u]+1,j;')}
compile_cases(v,sys.argv[1:])
