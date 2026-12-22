from build import *
s=Path('research/sources/former_names/solver_eddy.cpp').read_text()
def borrow(s):
 # A child move's full window difference was computed while ranking it.
 # The parent is unchanged, including after the rollback of a failed first
 # branch. Move.j is unused in a rotation, so store the result there.
 s=replace(s,'double room,double price,double pressure,int depth){','double room,double price,double pressure,int depth,int measured=WindowPenalty::forbidden){')
 s=replace(s,' int v=w.delta(s,m,old,no);',' int v=measured==w.forbidden?w.delta(s,m,old,no):measured;')
 s=replace(s,'    if(gain>best){\n     if(branch)','    h.j=p;\n    if(gain>best){\n     if(branch)')
 s=replace(s,'chainStep(s,w,more,remain,price,pressure,depth-1)','chainStep(s,w,more,remain,price,pressure,depth-1,more.j)')
 s=replace(s,'chainStep(s,w,backup,credit,price,pressure,depth-1)','chainStep(s,w,backup,credit,price,pressure,depth-1,backup.j)')
 return s
def once(s):
 s=replace(s,'   auto rescue=[&](double bump){','   auto rescue=[&](double bump,int measured=WindowPenalty::forbidden){')
 s=replace(s,'chainStep(s,win,m,d+coin,price,pressure,prevDepth)','chainStep(s,win,m,d+coin,price,pressure,prevDepth,measured)')
 s=replace(s,'   int diff=win.delta(s,m,old,reject);','''   int diff=!m.type&&fraction>=pivot?win.delta(s,m,old,[](int){return false;}):win.delta(s,m,old,reject);''')
 s=replace(s,'    if(!m.type&&fraction>=pivot){\n     int z0','    if(diff!=WindowPenalty::forbidden&&!m.type&&fraction>=pivot){\n     int z0')
 s=replace(s,'     rescue(pressure*(pay-old));','     rescue(pressure*(pay-old),diff);')
 return s
def bench(s):
 s=s.replace('if(!CPU_BUDGET)return wall;','if(!CPU_BUDGET){static long step=0;return ++step*.0001;}')
 s=replace(s,' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%.8f\n",double(clock()-CPU_START)/CLOCKS_PER_SEC);
 fputs(buf.c_str(),stdout);''')
 return s
for n,f in [('swash',borrow(s)),('wash',once(borrow(s))),('eddy',s)]:
 if n!='eddy':save(n,f)
 save(n+'fixed',bench(f))
