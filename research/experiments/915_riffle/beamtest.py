from build import *
def body(z):
 i=z.index('struct Band{');j=z.index('static void polish(',i)
 return z[i:j]
def make(arm):
 s=(d/(arm+'_cpu.cpp')).read_text()
 z=body((d/'crowd.cpp').read_text()).replace('Band','Control')
 s=s.replace('struct Band{',z+'\nstruct Band{')
 l=s.index('    static Band w;')
 r=s.index('   }\n  }\n  State s=BEST',l)
 s=s[:l]+'''    static Control control; static Band w;
    State start=BEST;RNG rr=rng;
    double a=BEST_F;cur=start;
    control.apply(cur,rr,elapsed()+.155);
    double b=BEST_F;BEST=start;cur=start;BEST_F=a;
    w.apply(cur,rng,elapsed()+.155);
    fprintf(stderr,"pair %.12g %.12g %.12g\\n",a,b,BEST_F);
'''+s[r:]
 src=d/(arm+'_replay.cpp');src.write_text(s)
 sp.run(['g++-16','-march=native','-std=c++23','-O3',src,'-o',d/(arm+'_replay')],check=True)
with ThreadPoolExecutor(2) as pool:list(pool.map(make,sys.argv[1:]))
