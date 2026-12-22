from ninth_bundle import *
sys.path.insert(0,str(k))
import survival,corridorfill
def choices():
 return {81:survival.build(16),82:trim_numbers(shorten(survival.build(128,precise.narrow()))),83:trim_numbers(shorten(corridorfill.build(2,precise.narrow())))}
if __name__=='__main__':
 assert (k/'lksurvival.cpp').read_text()==survival.build()
 assert 'verified 10032' in (j/'survival.log').read_text()
 packgroup(choices(),'pre12')
