from build import *
s=(d/'crowd.cpp').read_text()
def pivot(s,mode):
 pos=s.index('static bool chainStep(')
 a=s[pos:s.index('// Track connections',pos)]
 b=a.replace(' int g=-1;double low=1e5;', ''' int g=-1;double low=1e5;
 static int seen[32768];
 auto addr=[](int x,int y){return ((x*509u+y)*2654435761u)>>17;};''')
 b=b.replace('  if(z<low)g=k,low=z;', '''  if(z<low){
   CHECK
   if(z<low)g=k,low=z;
  }'''.replace('CHECK',['if(tide.at-seen[addr(x,y)]<64)z+=.085*scal;','if(tide.at-seen[addr(x,y)]<384)z+=.16*scal;','if(tide.at-seen[addr(x,y)]<24&&depth==prevDepth)z+=.24*scal;','if(depth==prevDepth&&recent.count>=4&&recent.next[x][chronicle.slot]==y)z+=.15*scal;'][mode]))
 if mode!=3:b=b.replace(' Move inv;inv.a=m.a;', ''' if(g>0)seen[addr(s.p[g-1],s.p[g])]=tide.at;
 Move inv;inv.a=m.a;''')
 return s.replace(a,b)
v={k:pivot(s,i) for i,k in enumerate(['defer','revisit','rootcut','protect'])}
compile_cases(v,sys.argv[1:])
