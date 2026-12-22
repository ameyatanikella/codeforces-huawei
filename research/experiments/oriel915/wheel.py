"""Suppress repeating the same local transition, allowing a first return."""
from returning import *
def wheel(z=None):
 z=returning(z)
 z=one(z,' int last[505][505],tag[505][505];',''' int tag[505][505];
 struct Mark{unsigned name;int made;float loss;} seen[65536];
 double raw=0;int suppressed=0,local=0,repeated=0,scans=0;
 unsigned key(int a,int b)const{
  unsigned v=a*511+b;
  v^=v>>9;v*=0x71992d7b;v^=v>>15;v*=0x85ebca6b;
  return v^(v>>16);
 }''')
 z=one(z,'  int t=tide.at+1,limit=0,changed=0,old=0,recent=0,lastTouch=0;','''  int t=tide.at+1,changed=0;
  unsigned before=0,after=0;''')
 z=rep(z, '   int v=target[j];if(was[j]==v)continue;', '  auto &b=counts[bucket];','''   int v=target[j],origin=was[j];if(origin==v)continue;
   ++changed;
   before^=mirrored?key(origin,u):key(u,origin);
   after^=mirrored?key(v,u):key(u,v);
  }
  auto fingerprint=[](unsigned b,unsigned a){return (b*0x43b0d7b5u)^(a*0x9e3779b9u);};
  unsigned h=fingerprint(before,after),inverse=fingerprint(after,before);
  Mark&cell=seen[h>>16];Mark&rev=seen[inverse>>16];
  bool repeat=h==cell.name&&cell.made>0;
  int age=repeat?t-cell.made:100000000;
  bool old=rev.name==inverse&&rev.made>0&&t-rev.made<=tenure;
  int group=age<=2?0:age<=4?1:age<=8?2:age<=16?3:age<=32?4:age<=64?5:age<=128?6:age<=256?7:age<=1024?8:9;
  int bucket=1+(phase*2+back)*10+group;
''')
 z=rep(z,'  if(active&&changed&&(mode&1)', '  return false;\n }\n void end(','''  scans++;repeated+=age<=tenure;
  double loss=coin-surplus;
  if(active&&changed&&(mode&1)&&(!(mode&8)||!back)){
   bool cycle=age<=tenure&&(!(mode&2)||old);
   if((mode&4)&&loss<0)cycle=false;
   if((mode&32)&&loss+temp*.15<cell.loss)cycle=false;
   if(cycle&&(strength<0||surplus<temp*strength)){
    ++b.veto;++skipped;local+=!back;return true;
   }
  }
  cell={h,t,float(loss)};
  if(mode&64)for(int j=1;j<=size;j++){
   int u=tail[j],v=was[j],z=target[j];if(v==z)continue;
   if(mirrored)tag[z][u]=bucket;
   else tag[u][z]=bucket;
  }
''')
 z=one(z,'returns.block(s,h,depth,gain,0.)','returns.block(s,h,depth,gain,returns.raw)')
 z=one(z,'     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){', '''     returns.raw=coin;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){''')
 z=one(z,'    if(returns.block(s,m,prevDepth+1,d+coin-pressure*diff,coin))continue;', '''    if(returns.block(s,m,prevDepth+1,d+coin-pressure*diff,coin)){
     if(returns.mode&16)rescue(pressure*diff);
     continue;
    }''')
 z=one(z,'fprintf(stderr,"returns %lld\\n",skipped);','fprintf(stderr,"wheel %d %d %lld %d\\n",scans,repeated,skipped,local);')
 return z
if __name__=='__main__':build('wheel',trial(wheel()))
