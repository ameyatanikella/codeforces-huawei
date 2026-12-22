from build import *
s=(d/'takehalf.cpp').read_text().replace('span==10&&tc||depth!=prevDepth','span==10&&(tc||depth!=prevDepth)')
v={'even':s,'wide':s.replace('first=(num%3)*4;trials=14;', 'first=(num%5)*3;trials=12;').replace('   int gap=len;','''   int gap=len;
   if(t>=0&&len==2&&num%4==0)gap=i==g?coalFwd[s.p[j]]:coalBwd[s.p[i-1]];'''),
   'staged':s.replace('first=(num%3)*4;trials=14;', '''first=(num%4)*3;trials=tc?10:16;
   if(!(num%6))first=0,trials=30;''').replace('   if(t==0){','   if(t==0&&tc>1&&more.b&&second>0.)break;\n   if(t==0){')}
compile_cases(v,sys.argv[1:])
