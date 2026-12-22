from build import *
import os
def go(name):
 s=(d/(name+'_cpu.cpp')).read_text()
 s=s.replace('struct Band{','static int hit[6];\nstruct Band{').replace('  if(cut>=0){','  if(cut>=0){++hit[1];').replace('if(f.id>=0&&sig==f.sig){','if(f.id>=0&&sig==f.sig){++hit[0];').replace('{s.init(p);offerBest(s);return;}','{++hit[2];s.init(p);offerBest(s);return;}').replace('   bool rev=rng.range(2);double keep=s.F();','   ++hit[3];bool rev=rng.range(2);double keep=s.F();')
 s=s.replace(' fputs(buf.c_str(),stdout);',' for(int v:hit)fprintf(stderr,"%d ",v);fputs(buf.c_str(),stdout);')
 src=d/(name+'_count.cpp');src.write_text(s)
 exe=d/(name+'_count')
 sp.run(['g++-16','-march=native','-std=c++23','-O3',src,'-o',exe],check=True)
 for f in sorted(Path('bin/cf_local/cases/riffle1915').glob('*_s03*.in')):
  v=sp.run([exe],input=f.read_bytes(),capture_output=True,check=True,env=dict(os.environ,ROUTE_TL='1.35'))
  print(f.stem,v.stderr.decode().splitlines()[-1],flush=True)
go(sys.argv[1])
