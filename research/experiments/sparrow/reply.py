from kestrel import *
def reply(z):
 z=z.replace('static bool retried;', (d/'reply.inc').read_text()+'\nstatic bool retried;')
 z=z.replace(' const double curve=0.11,',' reply.init();\n const double curve=0.11,')
 z=z.replace(' if(depth==prevDepth)retried=false;', ''' if(depth==prevDepth)retried=false;
 if(!reply.permit(s,m,room,depth))return false;
 double initial=room;''')
 z=z.replace(' turn(s,w,inv,-v);return false;', ' turn(s,w,inv,-v);reply.failed(s,m,initial,depth);return false;')
 z=z.replace('  Chronicle::Trio options[32];int tc=chronicle.moves(s,g,options,scene);','''  Chronicle::Trio options[64];int tc=chronicle.moves(s,g,options,scene);
  int base=tc;
  tc=reply.entries(s,g,options,tc);
  if(reply.mode&8192)trials=max(10,trials-2*(tc-base));''')
 z=z.replace('    turn(s,w,h,p);return true;', '''    reply.finish++;reply.wins+=t< -base;
    if(reply.mode&256)reply.write(reply.record(s,h,g));
    turn(s,w,h,p);return true;''')
 for name,arg in [('more','remain'),('backup','credit')]:
  key=f'if(chainStep(s,w,{name},{arg},price,pressure,depth-1))'+'{return true;}'
  code=f'Reply::Trial way=reply.record(s,{name},g);\n    '+key.replace('return true;', 'reply.write(way);return true;')
  assert key in z
  z=z.replace(key,code)
 z=z.replace(' purse.reset();closeWindows();',' reply.show(iters,accepted);purse.reset();closeWindows();')
 assert 'reply.entries' in z and 'reply.failed' in z and 'reply.finish' in z
 return z
if __name__=='__main__':(b/'reply.cpp').write_text(reply(kestrel()))
