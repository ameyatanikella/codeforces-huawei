from pathlib import Path
d=Path(__file__).parent
s=(d.parent/'915_chain_throughput/reuse.cpp').read_text()
def learn(s,kind):
 # Repeated failure on the broken edge under comparable or better credit.
 s=s.replace(' int g=-1;double low=1e5;', ' int g=-1;double low=1e5;')
 a=s.index('static bool chainStep(');b=s.index('// Track connections',a)
 f=s[a:b].replace('  int n=min(invK,nr[v]);','''  int n=min(invK,nr[v]);
  struct Miss{float room;int seen;};
  static Miss failures[505][505];
  auto &fail=failures[u][v];
  bool stale=fail.seen&&tide.at-fail.seen<384&&room<fail.room+.023*scal;''')
 f=f.replace('  int trials=span?nextK:0;', '  int trials=span?('+kind+'):0;')
 f=f.replace('reply.write(trial);','fail.seen=0;reply.write(trial);').replace('reply.write(way);','fail.seen=0;reply.write(way);')
 f=f.replace(' }\n Move inv;', '  if(!stale&&depth>2)fail={float(room),tide.at};\n }\n Move inv;')
 return s[:a]+f+s[b:]
def focus(s):
 # Stop at two plausible options only when in the exploratory phase
 return s.replace('   int z=limit==n?', '''   if(t==6&&backup.b&&depth<prevDepth&&extraSteps>5)break;
   int z=limit==n?''')
def train(s):
 i=s.index('static bool chainStep(');j=s.index('// Track connections',i)
 f=s[i:j].replace('  int trials=span?nextK:0;', '''  int trials=span?nextK:0;
  static unsigned char rank[2][505][16];
  int choice=-1,other=-1;
  auto reward=[&](int t){
   if(t<0)return;
   auto &h=rank[t&1][(t&1)?v:u][t>>1];
   h=min(255,int(h)+16);
  };''').replace('   if(i==j||i==j+1)continue;', '''   if(t>=6&&t<32){
    int q=t/2;
    auto &h=rank[q&1][(q&1)?v:u][q>>1];
    if(h)--h;
    else if(((index>>(q+1))&3)&&more.b)continue;
   }
   if(i==j||i==j+1)continue;''').replace('    auto trial=','    reward(t/2-(t<0));auto trial=').replace('if(branch)backup=more','if(branch)other=choice,backup=more').replace('best=gain;more=h','choice=t<0?-1:t/2;best=gain;more=h').replace('backup=h;','other=t<0?-1:t/2;backup=h;').replace('{reply.write(way);return true;}','{reward(choice);reply.write(way);return true;}',1).replace('{reply.write(way);return true;}','{reward(other);reply.write(way);return true;}')
 return s[:i]+f+s[j:]
v={'miss':learn(s,'stale?4:nextK'),'focus':focus(s),'rank':train(s),'blend':focus(learn(s,'stale?8:nextK'))}
import sys
from build import build
build(v,sys.argv[1:])
