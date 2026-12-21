from build import *
for name in ['eddy','strait','channel']:
 f=Path('bin/stride',name+'.cpp').read_text()
 origin='static inline bool fan('
 f=replace(f,origin,'static long nfan,listed,blocked,acceptedFan,recordsFan;\n'+origin)
 f=replace(f,' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;',' ++nfan;\n int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;')
 f=replace(f,' k=kept;\n m.a=min({i,j,k});',' ++listed;k=kept;\n m.a=min({i,j,k});')
 f=replace(f,'   if(diff==WindowPenalty::forbidden||reject(diff)){','   if(diff==WindowPenalty::forbidden||reject(diff)){\n    if(carry>=0&&iters%GRate&&!m.type)++blocked;')
 f=replace(f,'  accepted++;\n  if(!win.total','  if(carry>=0&&iters%GRate&&!m.type){++acceptedFan;if(!win.total&&s.F()>BEST_F)++recordsFan;}\n  accepted++;\n  if(!win.total')
 f=replace(f,' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%ld %ld %ld %ld %ld\n",nfan,listed,blocked,acceptedFan,recordsFan);
 fputs(buf.c_str(),stdout);''')
 save(name+'trace',f)
