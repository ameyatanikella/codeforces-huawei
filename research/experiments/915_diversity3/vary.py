from build import *
def exchange(s,mode):
 i=s.index('static bool chainStep(');j=s.index('// Track connections',i)
 f=s[i:j]
 f=f.replace('  int z0=0,len=1;', '''  static unsigned char turnNo[65536];
  unsigned h=(u*509+v)*2654435761u>>16;
  unsigned variant=turnNo[h]++;
  int z0=0,len=1;''')
 f=f.replace('   int gap=len;', '''   int gap=len;
   if(t>=20&&(variant&1)){
    VARIANT
   }'''.replace('VARIANT',mode))
 return s[:i]+f+s[j:]
def reopen(s):
 r='if(cell.when&&cell.key==index&&tide.at-cell.when<1024&&room<=cell.room+.024*scal)return false;'
 s=s.replace(r,'''bool fresh=cell.when&&cell.key==index&&tide.at-cell.when<1024&&room<=cell.room+.024*scal;
 if(fresh&&((tide.at^index)&7))return false;''')
 return s.replace('  int z0=0,len=1;', '  int z0=0,len=fresh?2:1;').replace('   if(t<0)i=options[~t].i,j=options[~t].j,z0=0,len=1;', '   if(t<0)i=options[~t].i,j=options[~t].j,z0=0,len=fresh?2:1;').replace('  tc=reply.entries(s,g,options,tc);','  tc=fresh?0:reply.entries(s,g,options,tc);')
v={'radius':exchange(base,'gap=3+int((variant>>1)&3);'),
 'boundary':exchange(base,'gap=max(2,max(coalBwd[s.p[i-1]],coalFwd[s.p[j]]));'),
 'offlist':exchange(base,'''int d=5+((variant+(t>>1))%5);
    if(z<limit&&d<PREFN[u])j=s.pos[PREF[u*24+d]&65535],gap=1;
    if(z>=limit&&d<nr[v])i=s.pos[invQ[v][d]]+1,gap=1;'''),
 'second':reopen(base)}
compile_cases(v,sys.argv[1:])
