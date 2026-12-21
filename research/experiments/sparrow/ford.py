from build import *
def write():
 code=(d/'ford.inc').read_text()
 z=probe(s,code+'\n'+(d/'fordtest.inc').read_text(),'static Ford ex;ex.run(cur,rng,elapsed()+TL);')
 (b/'ford.cpp').write_text(z.replace('int main(){','int main(){if(getenv("FORDTEST"))return checkFord();'))
if __name__=='__main__':write()
