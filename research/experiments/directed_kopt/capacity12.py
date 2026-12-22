from common import *
import capacity
def make():
 z=Path('versions/compact/pathlk12.cpp').read_text().strip()
 names={'kw':'vf','he':'O','jq':'je','m6':'ta','vv':'vq','zv':'zs','xz':'xg','qi':'qj','M':'he'}
 cfg=re.sub(r'\b\w+\b',lambda t:names.get(t[0],t[0]),capacity.gen)
 z=z[:z.index('b7();N=')]+cfg+z[z.index('h0=vf+100.'):]
 z=z.replace('pl.f7();km();qn(s);','printf("steps %ld accepted %ld ",zd,xe);pl.f7();km();qn(s);')
 z=z[:z.index('gd(kt,qv,TL*')]+'''printf("init %.4f %.6f ",elapsed(),100*exp(xq)/h0);gd(kt,qv,TL*pj,.7);printf("end %.4f score %.8f valid %d",elapsed(),100*exp(xq)/h0,int(q0(xp.p)&&zt(xp.p)<=B));}}return 0;}'''
 return z
if __name__=='__main__':
 z=make()
 v=w=0
 for c in z.encode():v=((v*16777619)^c)&4294967295;w=(w*65599+c)&4294967295
 print(len(z),v,w)
 write('lkspeed12',z)
