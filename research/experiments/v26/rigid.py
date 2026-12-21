from pathlib import Path
s=Path('deep_pack.py').read_text()
q=s.index("s='\\n'.join")
s=s[:q]+"""# A precedence conflict has a necessary and sufficient crossing range.
base=s
exec(open('b15.py').read().rsplit('put("lab.cpp")',1)[0])
def span(a,b):
 i=s.index(a)
 return s[i:s.index(b,i)]
extract=span(' int loX=N,hiX=', ' int v=w.delta(s,m,old,no);').replace('  if(!releaseK)return false;\\n','').replace('>=releaseK','>=1')
special=span('    bool left=t&1;int ax=', '   }else{\\n    int z=')
special=special.replace('int ax=(t/2)%releaseK,sel=t/(2*releaseK);','int sel=t/2;').replace('hiY+1+ax:loX-ax','hiY+1:loX').replace('if(sel>=releaseK)', 'if(sel)').replace('int r=sel-releaseK;','int r=sel-1;')
s=base
rep(' if(!precedenceBlock(s,m))return false;\\n int v=w.delta(s,m,old,no);',''' // The second rotation must put all offending X vertices to
 // the left of all offending Y vertices. Track their extremes.
'''+extract+' int v=w.delta(s,m,old,no);')
rep(' if(g>0){\\n  bool top=depth==prevDepth;', ''' bool broken=hiX>=0;
 if(broken)g=cuts[1];
 if(g>0){
  bool top=depth==prevDepth;''')
i=s.index('  for(int t=0;t<(top?')
j=s.index('   int z=',i)
k=s.index('   if(h.a==m.a',j)
s=s[:i]+'''  int trials=broken?16:span?(top?nextK:18):0;
  for(int t=0;t<trials;t++){
   Move h;
   if(broken){
'''+special+'''   }else{
'''+''.join(' '+l+'\\n' for l in s[j:k].replace('Move h;h.a','h.a').splitlines())+'''   }
'''+s[k:]
rep('    if(d+grant>bump){','    if(d+grant>bump&&precedenceBlock(s,m)){')
pre('    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){','''    if(!m.type&&int(rng.s>>38&15)<4){
     prevDepth=fraction<origin?0:min(layers,1+int(layers*(fraction-origin)/.28));
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      ++accepted;if(!win.total)offerBest(s);continue;
     }
    }''')
""" +s[q:]
Path('barrier_pack.py').write_text(s)
