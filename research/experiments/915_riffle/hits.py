from build import *
import os
def go(name):
 s=(d/(name+'_cpu.cpp')).read_text().replace('static bool joinDP(', 'static int hits[6];static bool joinDP(').replace(' constexpr int K=', ' ++hits[0];constexpr int K=',1) if False else (d/(name+'_cpu.cpp')).read_text()
 s=s.replace('static bool joinDP(', 'static int hits[6];static bool joinDP(').replace(' int cut[K+1],id[505]', ' ++hits[0];int cut[K+1],id[505]').replace(' if(!changed)return false;\n auto path=s.p;', ' if(!changed)return false;\n ++hits[1];auto path=s.p;').replace(' State q;q.init(path);',' if(!w.total&&!validOrder(path))abort();++hits[2];State q;q.init(path);').replace(' s=std::move(q);w.init(s);',' ++hits[3];if(q.F()>BEST_F)++hits[4];s=std::move(q);w.init(s);')
 s=s.replace(' fputs(buf.c_str(),stdout);',' for(int v:hits)fprintf(stderr,"%d ",v);fputs(buf.c_str(),stdout);')
 src=d/(name+'_count.cpp');src.write_text(s)
 exe=d/(name+'_count')
 sp.run(['g++-16','-march=native','-std=c++23','-O3',src,'-o',exe],check=True)
 for f in sorted(Path('bin/cf_local/cases/riffle2915').glob('*_s01*.in')):
  v=sp.run([exe],input=f.read_bytes(),capture_output=True,check=True,env=dict(os.environ,ROUTE_TL='1.55'))
  print(f.stem,v.stderr.decode().splitlines()[-1],flush=True)
go(sys.argv[1])
