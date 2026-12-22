from pathlib import Path
s=Path('o4_fx.cpp').read_text()
def R(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a);s=s.replace(a,b)
R('struct RNG{','static long CN[16];\nstruct RNG{')
R('   const int q=t+__builtin_ctz(f),i=ci[q]','   CN[0]++;CN[1]+=score[t+__builtin_ctz(f)]>0;CN[2]+=score[t+__builtin_ctz(f)]>0&&!depth;const int q=t+__builtin_ctz(f),i=ci[q]')
R('   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});','   CN[3]++;int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});')
R('   if(p==w.forbidden||rem<=pressure*p+bound)continue;','   if(p==w.forbidden||rem<=pressure*p+bound)continue;CN[4]++;')
R('   if(gain>0){\n','   if(gain>0){CN[5]++;\n')
R('    if(gain<=(branch?second:best))continue;\n','    if(gain<=(branch?second:best))continue;CN[6]++;\n')
R('    if(gain>best){\n','    CN[7]++;if(gain>best){\n')
R(' unsigned hs=0;',' printf("surv %ld pos %ld pos@leaf %ld charge %ld pass %ld closures %ld beatbest %ld taken %ld\\n",CN[0],CN[1],CN[2],CN[3],CN[4],CN[5],CN[6],CN[7]);unsigned hs=0;')
Path('o4_cn.cpp').write_text(s)
