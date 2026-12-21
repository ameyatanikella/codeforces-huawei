from distinct import *
# Add the alternative index to the second move sampler too.
p=Path('bin/stride/spinnaker.cpp').read_text()
f=Path('bin/stride/topsail.cpp').read_text()
def fan(t):
 a=f.index('  int id=(a>>56)*recent.count>>8;')
 return replace(t,'  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;',f[a:f.index('\n  e=v;',a)])
save('regatta',fan(p))
# Borrow an entire competing arc from any one distinct donor group,
# dropping multiplicity. Only the new choice on a no-op is affected.
def groups(t):
 return replace(t,'''   for(int k=0;k<count;k++)if(next[i][k]>=0&&next[i][k]!=next[i][j])pool[i][j][n++]=k;''','''   for(int k=0;k<count;k++)if(next[i][k]>=0&&next[i][k]!=next[i][j]){
    int q=0;
    while(q<n&&next[i][pool[i][j][q]]!=next[i][k])++q;
    if(q==n)pool[i][j][n++]=k;
   }''')
save('galleon',groups(p))
# Ablate block inheritance. The original quick lengths still run.
x=index(base)
a=p.index(' int id=0,x=s.pos[u]')
b=p.index(' int y=s.pos[v];',a)
x=x[:x.index(' int x=s.pos[u],e=tableQ[u][(r>>35)')]+p[a:b]+x[x.index(' int y=s.pos[v];',x.index('static inline bool quick(')):]
save('windlass',x)
