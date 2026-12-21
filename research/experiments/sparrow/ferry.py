from skua import *
def ferry(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,x
  z=z.replace(x,y)
 sub('struct LinkHistory{','struct LinkHistory{\n short rank0[505][16];')
 sub('  for(int i=0;i<N;++i)next[s.p[i]][slot]=s.at(i+1);','  for(int i=0;i<N;++i)next[s.p[i]][slot]=s.at(i+1),rank0[s.p[i]][slot]=i;')
 sub('for(int u=0;u<N;u++)recent.next[u][t]=a[u];', 'for(int u=0;u<N;u++)recent.next[u][t]=a[u],recent.rank0[u][t]=N-1-recent.rank0[u][t];')
 sub('static LinkHistory recent;', 'static LinkHistory recent;\n'+(d/'ferry.inc').read_text())
 sub(' int id=0,x=s.pos[u]', ' int id=-1,x=s.pos[u]')
 sub(' int gap=1+int(((r>>50&65535)*GAP)>>14);',' if(id>=0)side=ferry.select(s,u,v,id,side,r,false);\n int gap=1+int(((r>>50&65535)*GAP)>>14);')
 sub(' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;', ' int ref=-1;int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;')
 sub('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  ref=(a>>56)*recent.count>>8;v=recent.next[u][ref];
  if((ferry.mode&131072)&&(v<0||s.at(i)==v)){
   ref=recent.alternative(u,ref,(a>>4)&255);
   v=recent.next[u][ref];
  }
  if(v<0)return false;''')
 sub(' if(side?WindowPenalty::distance(v,i-(i>j))', ' if(ref>=0)side=ferry.select(s,u,v,ref,side,a,true);\n if(side?WindowPenalty::distance(v,i-(i>j))')
 sub(' const double curve=0.11,',' ferry.init();\n const double curve=0.11,')
 sub('   if(soft&&frac>=reflect','''   ferry.phase=frac;
   oldP=(ferry.mode&262144)?2:(ferry.mode&524288)?4:(ferry.mode&1048576)?(frac<.45?2:4):(ferry.mode&2097152)?(frac<.45?1:5):3;
   if(soft&&frac>=reflect''')
 sub('recent.save(peak);chronicle.index();','recent.save(peak);chronicle.index();ferry.audit();')
 sub('   if(soft&&frac>=adjustAt){','   if(soft&&frac>=adjustAt){\n    ferry.audit();')
 sub('  extension=recovery/invT;', '  ferry.asked=false;extension=recovery/invT;')
 sub('      tide.record(s);++accepted;', '      ferry.accept();tide.record(s);++accepted;')
 sub('     accepted++;if(!win.total)', '     ferry.accept();accepted++;if(!win.total)')
 sub('  accepted++;\n  if(!win.total','  ferry.accept();accepted++;\n  if(!win.total')
 sub('purse.reset();closeWindows();','ferry.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'ferry.cpp').write_text(ferry(skua()))
