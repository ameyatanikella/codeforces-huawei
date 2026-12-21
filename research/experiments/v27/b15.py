exec(open('b14.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int tick,timeoutR;', '''static double ratioC,coreC,dampC,capC;
static inline double exposed(int x,int y){
 return min(capC*scal,ratioC*INV_B*common[x][y]);
}''')
rep(' commonPrefix();\n double charge=', ''' commonPrefix();
 ratioC=atof(envs("RC",".32"));coreC=atof(envs("CORE",".6"));dampC=atof(envs("DAMP",".12"));capC=atof(envs("CAP",".68"));
 double charge=''')
rep('  double z=sv(x,y)*s.invQG-.002*rv(x,y);\n  if(z<low)', '''  double z=sv(x,y)*s.invQG-.002*rv(x,y)-coreC*(res[x]+bid[y]+exposed(x,y));
  if(z<low)''')
rep('     return q-sv(x,y)*s.invQG+.002*rv(x,y);','     return q-sv(x,y)*s.invQG+.002*rv(x,y)+exposed(x,y);')
rep('      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;', '      return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002+exposed(x,y);')
rep(' const double grantW=1,startCredit=.63,gateW=1,radiusW=1.5;', ' const double grantW=1,startCredit=.63,gateW=1-dampC,radiusW=1.5;')
s=s.replace('"JS","1"','"JS",".6"').replace('"SH",".3"','"SH",".67"')
put("lab.cpp")
