from build import *
def pulse(z,mode=None):
 decl='static int invK,invQ[505][12],nr[505];'
 z=replace(z,decl,'')
 z=replace(z,'static inline bool quick(const State&',decl+'\n'+(D/'pulse.inc').read_text()+'static inline bool quick(const State&')
 z=replace(z,' int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];', ''' int to=pulse.pick(s,u,r);
 int id=0,x=s.pos[u],e=to>=0?to:tableQ[u][(r>>35)&31];''')
 z=replace(z,' if(int((r>>47)&7)<oldP', ' if(to<0&&int((r>>47)&7)<oldP')
 z=replace(z,' if(!(e>>16)&&oldP>int(r>>47&7)', ' if(to<0&&!(e>>16)&&oldP>int(r>>47&7)')
 z=replace(z,' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;', ''' int to=pulse.pick(s,u,a);
 int i=s.pos[u]+1,e=to>=0?to:tableQ[u][a>>35&31],v=e&65535;''')
 z=replace(z,' if(int(a>>46&7)<oldP',' if(to<0&&int(a>>46&7)<oldP')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n pulse.init('+(str(mode) if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'   tide.record(s);\n  }\n  else{','   tide.record(s);pulse.record(s,m);\n  }\n  else{')
 z=replace(z,'    turn(s,w,h,p);return true;','''    turn(s,w,h,p);
    pulse.record(s,h);
    for(int d=depth;d<=prevDepth;d++)for(int j=0;j<3;++j){
     int x=tails[d][j];
     if(x>=0&&s.at(s.pos[x]+1)==heads[d][j])pulse.edge(s,s.pos[x]+1);
    }
    return true;''')
 z=replace(z,' mirrored=!mirrored;',' pulse.size=0;mirrored=!mirrored;')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':
 from crossing import audit
 from focus import focus
 from cpu import cpumany
 f=focus(kagu());g=pulse(kagu())
 def check(z):return audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:
  cpumany({'focus':f,'pulse':g})
  many({'focusAud':check(f),'pulseAud':check(g)})
 else:print(len(f),len(g),len(check(f)),len(check(g)))
