from build import *
s=(d/'crowd.cpp').read_text()
def make(condition,rule):
 a=s.replace('  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  // Rotate through both directions and lengths on later visits.
  static unsigned char visit[65536];
  int num=visit[(unsigned(u*509+v)*2654435761u)>>16]++;
  int first=0;
  if(span==10&&CONDITION){
   RULE
  }'''.replace('CONDITION',condition).replace('RULE',rule))
 return a.replace('   int z=limit==n?', '''   if(t==0){z0=first%span;len=1+first/span;}
   int z=limit==n?''').replace('  if(span==10&&','  if(span==10&&')
v={'rotatecuts':make('true','first=(num%5)*2;trials=12;'),
   'takehalf':make('tc||depth!=prevDepth','first=(num%3)*4;trials=14;'),
   'earlyexit':make('tc>=2','first=2*(num%5);trials=8;').replace('   if(t==0){','   if(t==0&&more.b&&tc>=3&&second>-extension*.5)break;\n   if(t==0){')}
compile_cases(v,sys.argv[1:])
