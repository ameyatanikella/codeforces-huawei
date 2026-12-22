"""Produce a compact solver from one locked original-v38 source."""
import sys,re,hashlib
from pathlib import Path
from front import root,base,change
from fusion import fast,geometry
from soft import transform
from chain import transform as detach
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'v36'))
from packseq import solve
dest=root/'bin/v42_study'
assert hashlib.sha256(base.encode()).hexdigest()=='30079fa28fd5a097f52b5d568264dc2f1328be4afb95aa302052d83a534f0079'
assert hashlib.sha256((root/'versions/compact/v38_original.cpp').read_bytes()).hexdigest()=='6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5'
plans={
 'fresh':dict(step=.027,depth=320,mix=.5,heat=.27,prior=1),
 'tight':dict(when=.48,step=.05,depth=780,press=1.5,warp=.8,early=.22),
 'walk':dict(warp=1.1,early=.22),
 'short':dict(step=.033,depth=320,mix=.5,heat=.15,prior=1,warp=.65,early=.22),
 'plain':dict(),
}
def build(plan):
    if plan=='detach':return detach(base,radius=5,span=60,every=8192)
    s=fast(geometry(base))
    if plan=='walk':
        s=change(s,'double frac=(t-start)*invDur;fraction=frac;','''double frac=(t-start)*invDur;
   if(shortlist)frac+=1.1*frac*(1-frac)*(1-frac);
   fraction=frac;''')
        return change(s,'origin=.34;','origin=.22;')
    conf=plans[plan]
    s=transform(s,conf)
    s=change(s,'static long snaps,changes42,legs;\n','')
    s=change(s,'  ++changes42;\n  for(int u=0;u<N;u++)legs+=s.at(s.pos[u]+1)!=t.at(t.pos[u]+1);\n','')
    s=change(s,'++snaps;nextSoft+=a_step;','nextSoft+=a_step;')
    s=re.sub(r' fprintf\(stderr,"stats .*?\n','',s)
    if not conf.get('heat'):
        s=change(s,',double noise=0.,unsigned seed=0','')
        s=change(s,'+\n   (noise?noise*shock[((seed^unsigned(a*509+b))*0x9e3779b9u)>>16]:0.)','')
        s=change(s,',a_heat/invT,unsigned(rng.s)','')
        s=change(s,'static constexpr double a_heat=0.0;\n','')
    if plan=='tight':
        s=change(s,'static constexpr double a_mix=0.0;\n','')
        s=change(s,'static constexpr int a_prior=0;\n','')
        s=change(s,'(!a_prior||frac>.89)&&','')
        s=change(s,'price+(1-price)*a_mix','price')
        for k,v in [('a_early','deepStart'),('a_goal','rateFactor'),('a_warp','frontLoad'),('a_press','windowWeight'),('a_depth','recentRows'),('a_step','mergeInterval'),('a_when','liveStart'),('rent42','windowCharge'),('bill42','costRate')]:
            s=s.replace(k,v)
        s=change(s,'   if(shortlist)frac+=frontLoad','   // Spend less time at high temperature, preserving both endpoints.\n   if(shortlist)frac+=frontLoad')
        s=change(s,'   if(soft&&frac>=nextSoft','   // Merge recent prefixes into the working order while shifts are allowed.\n   if(soft&&frac>=nextSoft')
    return s
def pack(name,plan):
    src=build(plan).replace('Routing v38.', 'Routing v42.')
    # A backward scan writes the retained suffix directly in its final slots.
    src=change(src,'  }else p[a+f++]=x;',"""  }else{
   // The backward scan fills the retained suffix from the right.
   p[right?a+f:c-1-f]=x;
   ++f;
  }""")
    src=change(src,'  reverse(p+a,p+a+f);copy_backward(p+a,p+a+f,p+c);\n','')
    assert 'fprintf(stderr' not in src
    (dest/(name+'_readable.cpp')).write_text(src)
    packed=solve(src,goal=64400)
    # Wrap between blocks instead of splitting a control statement.
    end=packed.index('\n',packed.rindex('\n#define ')+1)+1
    head,tail=packed[:end],' '.join(packed[end:].splitlines())
    lines=[]
    while len(tail)>3400:
        i=tail.rfind('}',0,3400)+1
        while i and tail[i:].lstrip().startswith('else'):
            i=tail.rfind('}',0,i-1)+1
        assert i
        lines.append(tail[:i])
        tail=tail[i:].lstrip()
    packed=head+'\n'.join(lines+[tail])+'\n'
    assert len(packed.encode())+packed.count('\n')<=65536
    (dest/(name+'.cpp')).write_text(packed)
if __name__=='__main__':
    for flag in sys.argv[1:]:
        name,plan=flag.split(':')
        pack(name,plan)
