exec(open('base.py').read())
def param(name,old,var,t='f'):
 global s
 pat=name+'='+old
 rep(pat,name+'='+('atoi' if t=='i' else 'atof')+'(envs("'+var+'","'+old+'"))')
for n,t,v in [('factor','1.25','FAC'),('initprice','.58','PR'),('cooldown','1','COOL'),('CH','.12','CH'),('live','.62','LIVE'),('lambda','.05','LAMBDA'),('ramp','2','RAMP'),('pivot','.15','PIV'),('lose','2.8','X')]:param(n,t,v)
pre(' const int liftR=5;', ''' const double turn=atof(envs("TURN","1")),biasD=atof(envs("BIAS","0")),base=atof(envs("START",".38")),endD=atof(envs("END",".055"));''')
rep('mainPass?0.38:0.135','mainPass?base:0.135')
rep('adapt?scale*0.055','adapt?scale*endD')
rep('pow(decay,frac*cooldown);','pow(decay,pow(frac,turn)*cooldown);')
rep('price=1.0+initprice*extra*max(0.0,1.0-1.4*frac);','price=1.0+initprice*extra*max(0.0,1.0-1.4*frac)+biasD*(1-frac*frac);')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld",accepted,iters);''')
put("lab.cpp")
