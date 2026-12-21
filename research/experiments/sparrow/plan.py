"""Build matched benchmark blocks from modes. Each pair shares the
seed for initial randomness but uses distinct distributions and cases."""
from pathlib import Path
d=Path(__file__).parent
def block(name,modes,seed,tl,br=0,mix=1,common='$base',tag=None):
 tag=tag or name
 assert len(modes)==len(set(modes)),name
 a='arms="'+common+' '+' '.join(name+':'+str(z) for z in modes)+'"\n'
 return a+''.join(f'SEED={seed} python3 "$D"/bench.py {tag}{s} @"$B"/{p} {k} {tl} $arms\n'for s,p,k in [('B','broad',br),('X','mixed',mix)])
def create(t,compile,body):
 p=d/('b'+t+'.sh')
 assert not p.exists()
 a=(d/'b19b.sh').read_text().splitlines(True)
 p.write_text(''.join(a[:3])+'{ bash "$D"/compile.sh '+compile+'; } || exit 1\ntrue\n'+a[5].strip().removesuffix("'")+" aim:7 aimH:7'\n"+body)
if __name__=='__main__':
 a=block('tollgate',[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,524288,1048576,2097152,4194304,132,136,384,392,520,1032,2052,8328,32776,73730],883015,1.77,0,3)
 a+=block('facet',[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,524288,1048576,2097152,6,34,66,130,516,520,2056,2097160,1048584,1048578,1048580],615080,1.65,2,0)
 a+=block('zone',[0]+[2**j for j in range(23)]+[65,72,80,144,160,160+8192,8192+64,8192+16,1024+2048,1024+4096,16384+64,16384+8192,65536+128,131072+64,262144+128,2097152+16384,4194304+8192],218837,1.59,0,2)
 create('21b','tollgate facet zone',a)
