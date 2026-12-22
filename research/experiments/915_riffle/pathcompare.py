from build import *
def make(name):
 s=(d/(name+'_cpu.cpp')).read_text().replace('struct Trellis{','struct Trellis{\n bool expand=false;')
 idx=s.index('   if(',s.index('// Reconnect through any archived prefix'))
 j=s.index('){',idx)
 s=s[:idx]+'   if(expand&&('+s[idx+6:j]+')'+s[j:]
 a=s.index('    if(net.n)net.solve(cur,')
 b=s.index('   }\n  }\n  State s=BEST',a)
 s=s[:a]+'''    State start=cur;
    double a=BEST_F;
    net.solve(cur,elapsed()+.19);
    double b=BEST_F;
    BEST=start;BEST_F=a;cur=start;
    net.expand=true;
    net.solve(cur,elapsed()+.19);
    fprintf(stderr,"pair %.12g %.12g %.12g\\n",a,b,BEST_F);
'''+s[b:]
 z=d/(name+'_replay.cpp');z.write_text(s)
 sp.run(['g++-16','-march=native','-std=c++23','-O3',z,'-o',d/(name+'_replay')],check=True)
with ThreadPoolExecutor(2) as pool:list(pool.map(make,sys.argv[1:]))
