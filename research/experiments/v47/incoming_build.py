from incoming import *
def build(label,pricing='0',pinned=2,cost='.84',gap='.08',period=65536):
 s=moving(batch(base()),int(pricing))
 i=s.index(' int mix=atoi(envs("REV"')
 j=s.index(' void init(){',i)
 s=s[:i]+' static constexpr int mix='+str(pinned)+',period='+str(period)+';\n static constexpr double cost='+cost+',gap='+gap+';\n'+s[j:]
 s=s.replace('Routing v38.','Routing v47.')
 (d/(label+'.diff')).write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='solver_v38_original.cpp',tofile='solver_v47.cpp')))
 release(label,s,extra='Reverse47 index47 chargeX chargeY pinned lanes zeros market46 frequency'.split())
 write(label+'_stats',counts(s))
if __name__=='__main__':build(*sys.argv[1:])
