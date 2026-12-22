from common import *
s=Path('versions/compact/spoonbill.cpp').read_text().strip()
def fp(s):
 v=w=0
 for c in s.encode():v=((v*16777619)^c)&4294967295;w=(w*65599+c)&4294967295
 return len(s),v,w
t=s.replace('I kv=x8 Y','I kv=x8==1?1:((i==g?zo[R[j]]:zr[R[i-1]])>1?(i==g?zo[R[j]]:zr[R[i-1]]):2)Y')
assert fp(t)==(64398,3091713499,1766426423)
def source5776():
 r=Path('research/sources/former_names/solver_spoonbill.cpp').read_text()
 a='int gap=len;'
 assert r.count(a)==1
 return r.replace(a,'int gap=len==1?1:((i==g?coalFwd[s.p[j]]:coalBwd[s.p[i-1]])>1?(i==g?coalFwd[s.p[j]]:coalBwd[s.p[i-1]]):2);')
if __name__=='__main__':
 write('judge403035776',t+'\n')
 write('source403035776',source5776())
 print('Matched',fp(t))
