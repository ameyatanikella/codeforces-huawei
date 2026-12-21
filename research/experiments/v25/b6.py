exec(open('b5.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int multiK,nShift,rough;', '''static double cutoffR;static int gateR,nightR,mirrorR;''')
rep(' const int chance=4, GRate=256;', ' const int chance=atoi(envs("FAN","12")), GRate=atoi(envs("GR","384"));')
rep(' multiK=4;rough=0;nShift=6;', ''' multiK=atoi(envs("M","5"));rough=atoi(envs("ROUGH","0"));nShift=6;
 cutoffR=atof(envs("CF","3"));gateR=atoi(envs("GATE","0"));nightR=atoi(envs("NG","0"));mirrorR=atoi(envs("MR","0"));''')
rep(' double th=1/invT,best=0;', ' double th=1/invT,best=-1e3;')
rep(' int kept=-1;', ' int kept=-1;double baseCoin=coins[b&4095]*th;')
rep('  int w=k+(side?t:-t);','''  int w=k+(side?t:-t);
  if(nightR)w=side?j+t+1:i-1-t;
  if(mirrorR&&(t&1))w=side?i-1-t/2:j+1+t/2;''')
rep('  if(w>mx||w<mn)w=side?mn+t-1:mx-t+1;','''  if(mirrorR&&(t&1)){
   if(i<j?(w<0||w>N||(w>=i&&w<=j)):(w<=j||w>=i))continue;
  }else if(w>mx||w<mn)w=side?mn+t-1:mx-t+1;''')
rep('  if(w<mn||w>mx)break;', '  if((!mirrorR||!(t&1))&&(w<mn||w>mx))break;')
rep('  double coin=coins[b&4095]*th;', '  double coin=gateR?baseCoin:coins[b&4095]*th;')
rep('  if(z>best){', '  if(z>best&&z+coin*(cutoffR-1)>0){')
rep('   if(!rough)break;', '   if(z>0&&!rough)break;')
rep('  b>>=12;', '  b=(b>>12)|(b<<52);')
put("lab.cpp")
