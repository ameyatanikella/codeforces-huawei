from pathlib import Path

d=Path(__file__).parent
src=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
src=src.replace(' alignas(32) int16_t LOK[528]{},HIK[528]{},weight[528]{};', ''' alignas(32) int16_t LOK[528]{},HIK[528]{},weight[528]{};
 uint64_t near[8]={};
 static constexpr int band=4;
 void mark(int k,int l,int h){
  uint64_t bit=1ull<<(k&63);
  auto& word=near[k>>6];
  word=(word&~bit)|(max(l,h)>-band?bit:0);
 }''')
src=src.replace('  D[k]=weight[k]*distance(v,k);','  D[k]=weight[k]*distance(v,k);\n  mark(k,LOK[k],HIK[k]);')
src=src.replace('  if(from>to)return true;\n  int i=from;', '''  if(from>to)return true;
  if(abs(sh)<=band&&to-from>=23){
   // A position whose two slacks are at least four cannot incur
   // a penalty under any shift covered by the bitset.
   int first=from>>6,last=to>>6;
   for(int word=first;word<=last;++word){
    uint64_t bits=near[word];
    if(word==first)bits&=~0ull<<(from&63);
    if(word==last)bits&=~0ull>>(63-(to&63));
    while(bits){
     int k=(word<<6)+__builtin_ctzll(bits);
     bits&=bits-1;
     int q=max(0,max(LOK[k]-sh,HIK[k]+sh));
     if(q>8)return false;
     diff+=q*weight[k];
    }
   }
   return !reject(diff);
  }
  int i=from;''')
src=src.replace('  w.D[k]=b*max(0,max(l,h));','  w.D[k]=b*max(0,max(l,h));\n  w.mark(k,l,h);')
(d/'bits.cpp').write_text(src)
control=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
for name,text in [('base',control),('bits',src)]:
 text=text.replace('static double elapsed(){','static double elapsed(){static unsigned sample=0;return ++sample*.0002;')
 (d/(name+'_fixed.cpp')).write_text(text)
r=Path('research/experiments/915_rotation/check.py').read_text()
r=r.replace("('clean','transplant')","('bits',)").replace("['base','clean','transplant']","['base','bits']")
(d/'check.py').write_text(r)
