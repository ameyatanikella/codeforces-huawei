from common import *
if __name__=='__main__':
 from rematch import proof
 proof()
 import consensus,tandem
 for n,v in [('lkconsensus',consensus.develop()),('lktandem',tandem.generate())]:
  write(n,v)
  sp.run(['g++-16','-std=c++23','-march=native','-fsyntax-only',k/(n+'.cpp')],check=True)
