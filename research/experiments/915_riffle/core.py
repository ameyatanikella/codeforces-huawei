from build import *
s=(d/'crowd.cpp').read_text()
s=s.replace('static inline bool quick(','''static int dormant[505],ndormant=0;
static double locked=0.;
static inline bool quick(''').replace(' int id=0,x=s.pos[u],e=tableQ', ''' if(ndormant&&(int(r>>27&15)<RATE))u=dormant[((r>>11&65535)*ndormant)>>16];
 int id=0,x=s.pos[u],e=tableQ''').replace('  int different=0,index=at++%n;', '''  int different=0,index=at++%n;
  ndormant=0;''').replace('   different+=lag[index][u]!=v;', '''   different+=lag[index][u]!=v;
   if(v>=0&&at>n&&lag[index][u]==v&&lag[(index+5)%n][u]==v&&lag[(index+10)%n][u]==v){
    if(TEST)dormant[ndormant++]=u;
   }''').replace('  if(at<=n)return 1.;','''  locked+=.12*(double(ndormant)/N-locked);
  if(at<=n)return 1.;''')
def dormant(rate,cond):
 return s.replace('15)<RATE','15)<'+str(rate)).replace('if(TEST)', 'if('+cond+')')
z='sv(u,v)*s.invQG-.002*rv(u,v)<res[u]+bid[v]+.06*scal'
v={'dormant':dormant(5,z),'unlock':dormant(3,'true'),'recall':dormant(1,z).replace('    if(mainPass&&shortlist){\n     ratio*=flow.response;', '''    if(mainPass&&shortlist){
     if(frac>.33&&frac<.83)ratio*=exp(.6*(.10-locked));
     ratio*=flow.response;''')}
compile_cases(v,sys.argv[1:])
