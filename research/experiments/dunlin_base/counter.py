from lab import *
import shadow
if __name__=='__main__':
 sp.check_call(['g++-16','-O3','-march=native','-std=c++23',f/'pairfit.cpp','-o',g/'pairfit'])
 logs=sorted((g/'shadowset').glob('*_shadow.log'))
 assert len(logs)==25
 t=sp.check_output([g/'pairfit',*logs],text=True)
 print(t,flush=True)
 with (f/'pairfit.txt').open('x')as o:o.write(t)
