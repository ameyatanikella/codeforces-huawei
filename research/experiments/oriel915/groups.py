from variants import *
from thin import thin
from concurrent.futures import ThreadPoolExecutor
def group(name):
 return dict(ideas=allideas,thin=lambda:trial(thin()),lean=lambda:trial(lean()),lbe=lambda:trial(exactband(fastband(lean()))),o1=lambda:trial(core()))[name]()
def compile0(name):
 build(name,group(name))
if __name__=='__main__':
 with ThreadPoolExecutor(5)as pool:list(pool.map(compile0,sys.argv[1:]))
