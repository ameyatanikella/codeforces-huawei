from common import *
import pairreplay
import inspect
def create():
 z=pairreplay.create()
 start=z.index('struct PrefixPair{');end=z.index(' bool draw(State&s',start)
 return z[:start]+source('onepass').replace('   ++audit;', '   ++audit;'+source('ribbonproof'))+z[end:]
def run():
 src=inspect.getsource(pairreplay.main)
 src=src.replace('def main():','def play():').replace("n='lkpairreplay'","n='lkribbonreplay'").replace("'pairreplay.csv'","'ribbonreplay.csv'")
 from tinyroute import small
 src=src.replace('write(n,create());cc(n)','write(n,create());cc(n);small(g/n)')
 ns=vars(pairreplay).copy();ns.update(create=create,small=small);exec(src,ns);ns['play']()
if __name__=='__main__':run()
