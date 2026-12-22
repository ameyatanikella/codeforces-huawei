from build import *
def replay(name):
 s=(d/(name+'_cpu.cpp')).read_text()
 l=s.index('    static Band w;')
 r=s.index('   }\n  }\n  State s=BEST',l)
 s=s[:l]+'''    static Band w;
    State start=BEST;RNG rr=rng;
    double a=BEST_F;cur=start;
    w.apply(cur,rr,elapsed()+.135);
    double b=BEST_F;BEST=start;cur=start;BEST_F=a;
    pocket(cur,rng,elapsed()+.135);
    fprintf(stderr,"pair %.12g %.12g %.12g\\n",a,b,BEST_F);
'''+s[r:]
 src=d/(name+'_replay.cpp');src.write_text(s)
 sp.run(['g++-16','-march=native','-std=c++23','-O3',src,'-o',d/(name+'_replay')],check=True)
with ThreadPoolExecutor(2) as pool:list(pool.map(replay,sys.argv[1:]))
