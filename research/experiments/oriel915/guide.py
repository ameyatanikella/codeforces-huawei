from thin import *
def guide(z=None):
 z=z or lean()
 z=one(z,' float rebate[505][505];',' float rebate[505][505];\n'+inc('guide'))
 z=one(z,' relief.init();double adjustAt=.12;', ''' relief.init();double adjustAt=.12;
 relief.mode=atoi(envs("MODE","0"));relief.charge=atof(envs("COST",".055"));
 relief.bias=atof(envs("BIA","0"));relief.end=atof(envs("STOP",".91"));relief.start=atof(envs("BEGIN",".15"));
 double interval=atof(envs("INT",".016"));''')
 z=one(z,'    adjustAt=frac+.052;', '    adjustAt=frac+interval;')
 z=one(z,'    else relief.strength=0.;','''    else relief.strength=0.;
    relief.penalize(s,frac,1./invT);''')
 z=one(z,'   if(soft&&frac>=adjustAt){','   if(soft&&!(iters&8191))relief.stamp(s,frac,1./invT);\n   if(soft&&frac>=adjustAt){')
 return z
if __name__=='__main__':build('guide',trial(guide()))
