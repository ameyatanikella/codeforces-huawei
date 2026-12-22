from build import *
import os
name=sys.argv[1]
s=(d/(name+'_cpu.cpp')).read_text().replace('static bool weave(', 'static int hits[8];static bool weave(').replace(' constexpr int C=3,L=18;', ' ++hits[0];constexpr int C=3,L=18;')
s=s.replace(' if(path==s.p)return false;', ''' if(path==s.p)return false;
 ++hits[1];
 int dif=0;
 for(int i=l;i<=h;i++)if(i&&s.at(s.pos[path[i-1]]+1)!=(i<N?path[i]:-1))dif++;
 if(dif>=4)hits[2]++;
 if(dif>=6)hits[3]++;''').replace(' s=std::move(q);w.init(s);',''' ++hits[4];if(dif>=4)hits[5]++;if(dif>=6)hits[6]++;
 if(!w.total&&!diff){if(!validOrder(path))abort();if(q.F()>BEST_F)hits[7]++;}
 s=std::move(q);w.init(s);''')
s=s.replace(' fputs(buf.c_str(),stdout);',' for(int v:hits)fprintf(stderr,"%d ",v);fputs(buf.c_str(),stdout);')
src=d/(name+'_count.cpp');src.write_text(s)
exe=d/(name+'_count')
sp.run(['g++-16','-march=native','-std=c++23','-O3',src,'-o',exe],check=True)
for f in sorted(Path('bin/cf_local/cases/riffle5915').glob('*_s00*.in')):
 v=sp.run([exe],input=f.read_bytes(),capture_output=True,check=True,env=dict(os.environ,ROUTE_TL='1.55'))
 print(f.stem,v.stderr.decode().splitlines()[-1],flush=True)
