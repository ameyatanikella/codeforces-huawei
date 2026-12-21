from pathlib import Path as P
src=P('solver_v14.cpp').read_text()
where='// ---- main'
key='anneal(cur, rng, TL * 0.865, 0.7);'
def replace(src,before,after):
 assert src.count(before)==1,before
 return src.replace(before,after)
def build(name,inc,call):
 s=replace(src,where,inc+'\n'+where)
 s=replace(s,key,call+'\n            else '+key)
 P(name+'.cpp').write_text(s)
if __name__=='__main__':
 build('rep',P('replica.cpp.inc').read_text(),'''int mode=atoi(envs("ARM","0"));
            if(mode && N>=100 && M<3*N && cur.cost<=B) replicas(cur,rng,TL*.865,mode);''')
