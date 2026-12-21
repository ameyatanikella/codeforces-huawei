"""Continue only above the first successful gain, without a new draw.
Use the actual old and new penalty when entering and backing out."""
from petrel import *
def crescent(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,x
  z=z.replace(x,y)
 sub('static bool retried;', (d/'crescent.inc').read_text()+'\nstatic bool retried;')
 sub(' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth){retried=false;crescent.keep=0;}')
 sub('  Move more,backup;int arg1=N,arg2=N;', '''  Move more,backup;int arg1=N,arg2=N;
  Move close;int bill=0,endTrial=999,number=0;
  double top=0,first=0;''')
 sub('   int z=limit==n?', '   if(t>endTrial)break;\n   int z=limit==n?')
 sub('    reply.write(reply.record(s,h,g));\n    turn(s,w,h,p);return true;', '''    if(!number){
     ++crescent.passed;
     if(!crescent.willing(depth)){
      reply.write(reply.record(s,h,g));turn(s,w,h,p);return true;
     }
     ++crescent.live;first=gain;endTrial=t+crescent.wait;
    }
    crescent.offers++;
    if(gain>top){close=h;top=gain;bill=p;bound=gain;}
    if(++number>=crescent.cap||top>=crescent.threshold||(crescent.mode&4194304))goto closeNow;
    continue;''')
 sub('  if(more.b){',''' closeNow:
  if(number){
   if(top>first){
    ++crescent.higher;crescent.gain+=(top-first)/scal;
   }
   auto way=reply.record(s,close,g);
   if(depth&&crescent.keep<crescent.room&&(!(crescent.mode&8388608)||top<crescent.threshold)){
    ++crescent.keep;
    ++crescent.probes;
    // chainStep subtracts pressure*bill as soon as close is applied.
    // Set the next room to -extra at that point, without another coin.
    if(chainStep(s,w,close,pressure*bill-crescent.extra,price,pressure,depth-1)){
     ++crescent.took;reply.write(way);return true;
    }
   }
   if(crescent.mode&16777216){
    Move copy=close;deltaBlock(s,copy);
    int fee=w.delta(s,close,w.before(close),[](int){return false;});
    if(fee!=bill||copy.dC!=close.dC||copy.dGi!=close.dGi||copy.dEi!=close.dEi||!precedenceBlock(s,close))abort();
    if(abs(room+deltaF(s,copy,1,price)+relief.add(s,copy)-pressure*bill-top)>1e-8)abort();
    ++crescent.checked;
   }
   reply.write(way);turn(s,w,close,bill);return true;
  }
  if(more.b){''')
 sub(' const double curve=0.11,',' crescent.init();\n const double curve=0.11,')
 sub('fraction=frac;', 'fraction=frac;crescent.step(frac);')
 sub('purse.reset();closeWindows();','crescent.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=crescent(sora())
 assert z.count('{')==z.count('}') and 'void deltaBlock(' in z
 (b/'crescent.cpp').write_text(z)
