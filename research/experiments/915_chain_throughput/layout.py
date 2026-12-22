from pathlib import Path

d=Path(__file__).parent
s=(d/'reuse.cpp').read_text()
packed=s.replace(' int next[505][16];',' int16_t next[505][16];')
packed=packed.replace(' int parent[505][16],slot=0;',' int16_t parent[505][16];int slot=0;')
packed=packed.replace('struct Way{short a,b;int when;};','using Way=uint32_t;')
packed=packed.replace('  int k=0;\n  while(k<n-1&&(h.way[k].a!=u.x||h.way[k].b!=u.y))k++;','''  Way key=(uint32_t(u.x+2)<<10)|uint32_t(u.y+2);
  int k=0;
  while(k<n-1&&h.way[k]!=key)k++;''')
packed=packed.replace('  h.way[0]={u.x,u.y,tide.at};','  h.way[0]=key;')
packed=packed.replace('   if(!q.when)break;\n   int x=q.a,y=q.b;', '   if(!q)break;\n   int x=int(q>>10)-2,y=int(q&1023)-2;')
joined=packed.replace('static uint32_t junction[505][505];','''struct Adjacency {
 uint32_t arcs;
 float rebate;
 operator uint32_t() const{return arcs;}
 void operator=(uint32_t v){arcs=v;}
};
static Adjacency junction[505][505];''')
joined=joined.replace(' float rebate[505][505];\n','')
import re
joined=re.sub(r'\brebate\[(\w+)\]\[(\w+)\]',lambda m:f'junction[{m[1]}][{m[2]}].rebate',joined)
for name,code in ('packed',packed),('joined',joined):
    (d/(name+'.cpp')).write_text(code)
    fixed=code.replace('static double elapsed(){','static double elapsed(){static unsigned sample=0;return ++sample*.0002;')
    (d/(name+'_fixed.cpp')).write_text(fixed)
