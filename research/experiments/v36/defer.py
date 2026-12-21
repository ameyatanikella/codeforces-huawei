exec(open('trellis.py').read())
cut(' void solve(State&s,double stop){','\n};\n\nstatic Trellis net;',inc('defer'))
rep(' Front line[2][K];\n Arc choice[505][K];','')
rep('   if(getenv("ARCHIVE")&&net.n){','   if(getenv("ARCHIVE")&&net.n){\n    copy_n(cur.p.data(),N,net.p[net.n]);')
