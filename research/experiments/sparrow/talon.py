from forge import *
def talon(z):
 z=z.replace('static bool retried;', '''// Track the installed transitions at each level of the open chain.
static int tails[24][3],heads[24][3];
static bool retried;''')
 z=z.replace(' for(int k:cuts)if(k&&k<N){',''' auto inspect=[&](int k){
  if(k<=0||k>=N)return;''')
 z=z.replace('  if(z<low)g=k,low=z;\n }\n\n if(g>0){','''  if(z<low)g=k,low=z;
 };
 for(int t=0;t<3;t++){
  int k=cuts[t];
  inspect(k);
  tails[depth][t]=s.at(k-1);heads[depth][t]=s.at(k);
 }
 for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++){
  int x=tails[k][j];
  if(x>=0&&s.at(s.pos[x]+1)==heads[k][j])inspect(s.pos[x]+1);
 }
 if(g>0){''')
 z=z.replace(' layers=7;recovery=2.18;',' layers=12;recovery=2.18;')
 assert 'tails[depth]' in z
 return z
def sweep(z):
 z=z.replace('static bool retried;', 'static int armF;static bool retried;')
 z=z.replace(' layers=12;recovery=2.18;', ''' armF=atoi(envs("MODE","0"));
 layers=armF&1?7:armF&2?18:armF&4?3:12;
 recovery=armF&8?3.25:armF&16?1.44:2.18;
 if(armF&32)limitR=.67,pruneR=.85;
 if(armF&64)limitR=.35,pruneR=.57;''')
 z=z.replace(' for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++){',' if(!(armF&128))for(int k=depth+1;k<=prevDepth;k++)for(int j=0;j<3;j++){')
 z=z.replace(' nextK=30;stepK=5;origin=.34;', ''' nextK=armF&256?18:armF&512?50:30;stepK=armF&256?3:armF&512?7:5;origin=armF&1024?.12:.34;''')
 z=z.replace(' const double lose=2.52;', ' const double lose=armF&2048?1.37:armF&4096?3.65:2.52;')
 z=z.replace(' const int freq=8;', ' const int freq=armF&8192?16:armF&16384?0:8;')
 z=z.replace('    if(fraction>=origin+.01&&d+grant<=bump&&int((rng.s>>34)&15)<freq){','''    if(fraction>=origin+.01&&(d+grant<=bump||(armF&32768))&&int((rng.s>>34)&15)<freq){
     double early=grant;''')
 z=z.replace('     grant=gateW*grant+grantW*opt;', '''     grant=gateW*grant+grantW*opt;
     if(armF&32768)grant=min(early*1.48,coin*1.42+opt*.97+.09*scal);''')
 z=z.replace('  int trials=span?nextK:0;', '  int trials=span?((armF&65536)&&depth==0?16:nextK):0;')
 z=z.replace('  const bool branch=depth&&!retried;', '  const bool branch=depth&&!retried&&!(armF&131072);')
 z=z.replace('if(backup.b&&!retried){','if(backup.b&&!retried&&!(armF&131072)){')
 z=z.replace('  if(z<low)g=k,low=z;', '''  if((armF&262144)&&low<0&&k!=cuts[0]&&k!=cuts[1]&&k!=cuts[2])z+=.09*scal;
  if(z<low)g=k,low=z;''')
 return z
if __name__=='__main__':
 z=talon(swift(rook()))
 (b/'sweep.cpp').write_text(sweep(z))
 ship('talon',z,335)
