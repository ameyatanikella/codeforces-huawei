from release import *
from chronicle import chron
import hashlib
def diet(s):
 s=s[:s.index('static void exactBitmaskDP')]+s[s.index('static bool smallSearch'):]
 s=s.replace('if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP','exactWindowDP')
 s=s.replace('if(N<=15||elapsed()>=deadline)return;', 'if(N<=10||elapsed()>=deadline)return;')
 return s
def safe(s):
 return s.replace('const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;', 'const vector<int>&out=(!BEST.p.empty()&&validOrder(BEST.p)&&fullCost(BEST.p)<=B)?BEST.p:cur.p;')
def dense(z):
 z=z[:z.index('static void mergeChains')]+z[z.index('static void frontierSearch'):]
 z=re.sub('   for\\(int pass=0;pass<8&&cur.cost>B.*','',z)
 return z
def ship(name,z,shrink=220):
 if Path('versions/compact',name+'.cpp').exists():raise ValueError('Already released: '+name)
 raw=b/(name+'.cpp')
 raw.write_text(safe(z))
 os.environ['SHRINK']=str(shrink)
 pack(raw,b/(name+'_min.cpp'))
def chronrelease(z,arm):
 z=chron(z,arm)
 if arm&4:
  start=z.index('   if(opt&4)h=')
  z=z[:start]+z[start:z.index('\n',start)].replace('if(opt&4)','')+z[z.index('\n   send(i,j,k);send',start):]
 if arm==5:
  z=z.replace('int each=opt&8?4:2;','constexpr int each=2;').replace('int t){\n   int a=s.p[i-1],b=s.p[j];','int t){\n   int a=s.p[i-1],b=s.p[j];')
  z=z.replace('  if((scene&2)&&tc)trials=max(8,trials-2*tc);','')
  z=z.replace('scene&16?32767:scene&32?524287:131071','131071').replace('scene&64?6:4','4').replace('scene&1?chronicle.moves(s,g,options,scene):0','chronicle.moves(s,g,options,scene)')
 return z
if __name__=='__main__':
 name=sys.argv[1]
 if name=='jackdaw':
  z=chronrelease(diet(s),5)
  z=z.replace("int parent[505][16],slot=0;","int parent[505][16],slot=0;bool active=false;")
  z=z.replace("if(recent.count<4)return 0;","if(!active||recent.count<4)return 0;")
  z=z.replace("   double cutoff=N>=150", "   chronicle.active=mobility>.32*N*N&&M<3*N;\n   double cutoff=N>=150")
  ship(name,z,210)
 if name=='snowcap':ship(name,chronrelease(build(),5),370)
