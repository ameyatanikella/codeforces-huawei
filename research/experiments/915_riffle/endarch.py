from build import *
s=(d/'reversearc.cpp').read_text()
def end(gate,select):
 return s.replace(' if(b>c+3&&r.range(1)==0)', ' if(b>c+3&&'+gate+')').replace(' int b=s.pos[u]+1,c=s.pos[v];\n if(b>c+3',select+'\n int b=s.pos[u]+1,c=s.pos[v];\n if(b>c+3')
v={'latearc':end('!w.total',''),'elitearc':end('!w.total',''' if(!w.total&&recent.count>=4&&r.range(2)){
  int t=recent.next[u][r.range(recent.count)];
  if(t>=0&&t!=s.at(s.pos[u]+1))v=t;
 }'''),'archfix':end('!w.total','').replace('double best=0;\n int pos=-1','double best=0;\n int pos=-1').replace('  if(ok)best=gain','  if(ok&&!p)best=gain')}
compile_cases(v,sys.argv[1:])
