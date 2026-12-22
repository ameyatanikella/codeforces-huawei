from pathlib import Path

folder = Path(__file__).parent
base = Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()

def replace(s,a,b):
    assert s.count(a)==1,a
    return s.replace(a,b)

def reuse(s):
    i=s.index('static bool chainStep(')
    j=s.index('// Track connections',i)
    f=s[i:j]
    f=replace(f,'double pressure,int depth){','double pressure,int depth,int checked=WindowPenalty::forbidden){')
    f=replace(f,' int old=w.before(m);\n','')
    f=replace(f,' int v=w.delta(s,m,old,no);',' int v=checked==w.forbidden?w.delta(s,m,w.before(m),no):checked;')
    f=replace(f,'Move more,backup;int arg1=N,arg2=N;','Move more,backup;int arg1=N,arg2=N,window=0,windowBackup=0;')
    f=replace(f,'pressure,depth-1)){\n      reply.write','pressure,depth-1,p)){\n      reply.write')
    f=replace(f,'backup=more,second=best,credit=remain;','backup=more,second=best,credit=remain,windowBackup=window;')
    f=replace(f,'more=h;remain=val;','more=h;remain=val;window=p;')
    f=replace(f,'backup=h;second=gain;credit=val;','backup=h;second=gain;credit=val;windowBackup=p;')
    f=replace(f,'more,remain,price,pressure,depth-1)','more,remain,price,pressure,depth-1,window)')
    f=replace(f,'backup,credit,price,pressure,depth-1)','backup,credit,price,pressure,depth-1,windowBackup)')
    s=s[:i]+f+s[j:]
    s=replace(s,'chainStep(s,w,m,room,price,pressure,prevDepth)','chainStep(s,w,m,room,price,pressure,prevDepth,d)')
    return replace(s,'chainStep(s,win,m,pressure*diff,price,pressure,prevDepth)','chainStep(s,win,m,pressure*diff,price,pressure,prevDepth,diff)')

def prune(s, mode):
    i=s.index('static bool chainStep(')
    j=s.index('// Track connections',i)
    f=s[i:j]
    f=replace(f,'    if(k==a||k==b)continue;', '    if(k==a||k==b||(side&&k==k0))continue;')
    if mode in ('precedence','bound'):
        f=replace(f,'   if(rem+pressure*d<=bound)continue;','''   if(rem+pressure*d<=bound)continue;
   // Precedence is necessary for both the closing and provisional moves.
   // An early scan is cheap for short blocks and for unconstrained routes.
   const bool checkedPrec=min(C-L,D-C)<=3;
   if(checkedPrec&&!precedenceBlock(s,h))continue;''')
        f=replace(f,'tide.avoid(s,h,gain)||!precedenceBlock(s,h)','tide.avoid(s,h,gain)||(!checkedPrec&&!precedenceBlock(s,h))')
        f=replace(f,'gain<=(branch?second:best)||!precedenceBlock(s,h)','gain<=(branch?second:best)||(!checkedPrec&&!precedenceBlock(s,h))')
    if mode=='bound':
        f=replace(f,'   int p=w.delta(s,h,d,', '''   if(!w.freeAll){
    // Charge the first position of each shifted segment as a lower bound.
    int x=max(0,max(int(w.LOK[L])-(D-C),int(w.HIK[L])+(D-C)));
    int y=max(0,max(int(w.LOK[C])+(C-L),int(w.HIK[C])-(C-L)));
    if(rem<=bound+pressure*(x*w.weight[L]+y*w.weight[C]-d))continue;
   }
   int p=w.delta(s,h,d,''')
    return s[:i]+f+s[j:]

def avoid_negative_return(s):
    i=s.index('static bool chainStep(')
    j=s.index('// Track connections',i)
    f=s[i:j]
    f=replace(f,'   if(rem+pressure*d<=bound)continue;', '''   if(rem+pressure*d<=bound)continue;
   if(tide.avoid(s,h,0.))continue;''')
    f=replace(f,'tide.avoid(s,h,gain)||!precedenceBlock(s,h)','!precedenceBlock(s,h)')
    return s[:i]+f+s[j:]

def scalar(s):
    return replace(s,'  if(from>to)return true;\n  int i=from;', '''  if(from>to)return true;
  if(to-from<=2){
   for(int k=from;k<=to;++k){
    int q=max(0,max(LOK[k]-sh,HIK[k]+sh));
    if(q>8)return false;
    diff+=q*weight[k];
   }
   return !reject(diff);
  }
  int i=from;''')

arms={
    'reuse':reuse(base),
    'prune':prune(reuse(base),'precedence'),
    'bound':prune(reuse(base),'bound'),
    'scalar':scalar(reuse(base)),
    'tabu':avoid_negative_return(reuse(base)),
}
for name,s in arms.items():
    (folder/(name+'.cpp')).write_text(s)
    rr=s.replace('static double elapsed(){','static double elapsed(){static unsigned sample=0;return ++sample*.0002;')
    (folder/(name+'_fixed.cpp')).write_text(rr)
    cpu=s.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
    (folder/(name+'_cpu.cpp')).write_text(cpu)
