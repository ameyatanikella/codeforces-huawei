from loon import *
def diagnostic(z):
 def sub(k,t,n=1):
  nonlocal z
  assert z.count(k)==n,(k,z.count(k))
  z=z.replace(k,t)
 sub('static bool retried;', (d/'quill.inc').read_text()+'\nstatic bool retried;\n'+(d/'rowan.inc').read_text())
 sub(' if(depth==prevDepth)retried=false;', ''' if(journal0.testing)journal0.steps++;
 const bool collect=rowan.active&&depth&&!journal0.testing;
 if(collect)rowan.len[depth]=0;
 if(depth==prevDepth)retried=false;''')
 sub('reply.write(', 'if(!journal0.testing)reply.write(',3)
 sub('dead[arg1][arg2]=tick;', 'if(journal0.testing)journal0.remember(dead[arg1][arg2]);dead[arg1][arg2]=tick;')
 sub('cell={index,tide.at,budget};','if(journal0.testing)journal0.remember(cell);cell={index,tide.at,budget};')
 sub('    if(gain<=(branch?second:best))continue;', '    if(!collect&&gain<=(branch?second:best))continue;')
 sub('    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;','''    if(collect&&gain>-extension&&precedenceBlock(s,h))
     rowan.see(s,w,g,h,depth,val,val-pressure*p,gain,pressure,price,p,t,bonus,low);
    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;''')
 sub('    bound=max(bound,(branch?second:best)-ceiling);','    if(!collect)bound=max(bound,(branch?second:best)-ceiling);')
 sub('    if(chainStep(s,w,more,remain,price,pressure,depth-1)){','''    Rowan::Trace before;
    if(collect)before=rowan.probe(s,w,depth,more,backup,price,pressure);
    bool ok=chainStep(s,w,more,remain,price,pressure,depth-1);
    rowan.check(before,s,w,ok);
    if(ok){''')
 sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     rowan.start(s,win,fraction,prevDepth);
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){''')
 sub(' const double curve=0.11,',' rowan.setup();\n const double curve=0.11,')
 sub('purse.reset();closeWindows();','rowan.close(iters);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=diagnostic(dunlin())
 assert z.count('{')==z.count('}')
 (b/'rowan.cpp').write_text(z)
