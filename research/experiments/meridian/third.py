from build import *
def survey(z,mode=None):
 z=replace(z,'struct Filter{',(D/'third.inc').read_text()+'\nstruct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n thirdMode='+(str(mode) if mode is not None else 'atoi(envs("TRIAL","0"))')+';')
 z=replace(z,'    if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;', '''    if(soft&&((rng.s>>27&31)<unsigned(thirdMode&16?12:thirdMode&32?28:4))){
     if(!survey(s,win,rng,m,invT,price,pressure,carry))continue;
    }else if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;''')
 z=z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
 return z
if __name__=='__main__':
 z=survey(kagu())
 from crossing import audit
 if len(sys.argv)>1:many({'survey':z,'surveyAud':audit(z.replace('struct Filter{','static int debt=0;\nstruct Filter{'))})
 else:print(len(z))
