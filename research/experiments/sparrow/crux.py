from aim import *
def crux(z):
 z=z.replace('static bool retried;', (d/'crux.inc').read_text())
 z=z.replace(' const double curve=0.11,',' crux.init();\n const double curve=0.11,')
 z=z.replace('fraction=frac;', 'fraction=frac;crux.phase=frac;')
 z=z.replace(' if(depth==prevDepth)retried=false;', ''' if(depth==prevDepth)crux.begin(room);
 if(++crux.n>crux.lim)return false;
 crux.used++;''')
 z=z.replace('  const bool branch=depth&&!retried;', '''  const bool branch=crux.branch(depth);
  const bool three=branch&&(crux.mode&8388608)&&crux.left>1;
  Move third;double lastChoice=best,extraRoom=0;''')
 z=z.replace('    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});','''    double l0=weak(xi,yj),l1=weak(xj,yk),l2=weak(xk,yi);
    double opt=max({l0,l1,l2});''')
 z=z.replace('    gain+=min(ceiling,weightR*opt);','''    gain+=min(ceiling,crux.learned?crux.worth(h,l0,l1,l2,gain,price,p*pressure,t<0):weightR*opt);''')
 z=z.replace('    if(tick-dead[x][y]<timeoutR)gain-=caution*scal;','    if(tick-dead[x][y]<timeoutR)gain-=(crux.learned?.072:caution)*scal;')
 z=z.replace('(branch?second:best)','(three?lastChoice:branch?second:best)')
 a=z.index('    if(gain>best){',z.index('    // Pass the uncredited score down.'))
 e=z.index('    bound=max(bound,',a)
 z=z[:a]+'''    auto same=[&](const Move&q){return h.a==q.a&&h.b==q.b&&h.c==q.c;};
    if(same(more)||same(backup))continue;
    if(three){
     if(gain<=second){lastChoice=gain;third=h;extraRoom=val;continue;}
     third=backup;lastChoice=second;extraRoom=credit;
    }
    if(gain>best){
     if(branch)backup=more,second=best,credit=remain;
     best=gain;more=h;remain=val;arg1=x;arg2=y;
    }else{backup=h;second=gain;credit=val;}
'''+z[e:]
 a=z.index('   if(backup.b&&!retried)')
 e=z.index('\n  }\n }\n Move inv;',a)
 z=z[:a]+'''   auto retry=[&](const Move&h,double score,double value){
    if(!h.b||!crux.tryMore(depth,score,best,value))return false;
    auto way=reply.record(s,h,g);
    if(chainStep(s,w,h,value,price,pressure,depth-1)){
     reply.write(way);return true;
    }
    return false;
   };
   if(retry(backup,second,credit)||(three&&retry(third,lastChoice,extraRoom)))return true;'''+z[e:]
 z=z.replace('      tide.record(s);++accepted;', '      crux.done++;crux.finished+=crux.fork>0;crux.deep+=crux.fork>1;tide.record(s);++accepted;')
 z=z.replace('purse.reset();closeWindows();','crux.show(iters,accepted);purse.reset();closeWindows();')
 assert 'retried' not in z and z.count('crux.worth')==1 and 'crux.done++' in z
 return z
if __name__=='__main__':(b/'crux.cpp').write_text(crux(direct(linnet(),7)))
