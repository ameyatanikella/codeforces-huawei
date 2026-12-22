from build import *
s=(d/'nearest.cpp').read_text()
decl='static int invK,invQ[505][12],nr[505];';s=s.replace(decl,'').replace('static inline bool fan(',decl+chr(10)+'static inline bool fan(')
def joins(mode):
 return s.replace('  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;', '''  if(TEST){
   int g=-1;
   SOURCE
   if(g>=mn&&g<=mx)w=g;
  }
  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;'''.replace('TEST',['t==3','t==2','t>=2','t==3'][mode]).replace('SOURCE',['''if(y<N&&PREFN[y])g=s.pos[PREF[y*24+(a>>22&3)%PREFN[y]]&65535];''','''if(y<N&&recent.count==16){int z=recent.next[y][(a>>22)&15];if(z>=0)g=s.pos[z];}''','''if(t==2&&x<N&&nr[x])g=s.pos[invQ[x][(a>>23&3)%nr[x]]]+1;
   if(t==3&&y<N&&PREFN[y])g=s.pos[PREF[y*24+(a>>22&3)%PREFN[y]]&65535];''','''if(x<N&&nr[x])g=s.pos[invQ[x][(a>>23&3)%nr[x]]]+1;'''][mode]))
v={k:joins(i) for i,k in enumerate(['forward','splice','dualjoin','backlink'])}
for t in v.values():assert t!=s
compile_cases(v,sys.argv[1:])
