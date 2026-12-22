from build import *
s=(d/'nearest.cpp').read_text()
def pairs(s,n,mode):
 extra='''  for(int a=0;a<l;a++)for(int b=0;b<r;b++){
   int x=s.pos[old[a]]+1,y=s.pos[out[b]];
   if(x==y||y==g||x==g)continue;
   int h=0;
   for(;h<m;h++)if(dest[h].i==g&&dest[h].j==y&&dest[h].k==x)break;
   if(h==m)send(g,y,x);
  }
'''
 if mode==1:extra=extra.replace('if(h==m)', 'if(h==m&&(a==0||b==0))')
 if mode==2:extra=extra.replace('for(int a=0;', 'if((slot&3)==0)for(int a=0;')
 if mode==3:extra=extra.replace('int h=0;', 'int h=m;')
 return s.replace('  constexpr int each=2;',f'  constexpr int each={n};').replace('  return m;\n }\n} chronicle;',extra+'  return m;\n }\n} chronicle;')
v={'duplex':pairs(s,2,0),'triple':pairs(s,3,1),'mixpair':pairs(s,2,2),'freely':pairs((d/'crowd.cpp').read_text(),2,3)}
for t in v.values():assert 's.pos[old[a]]' in t
compile_cases(v,sys.argv[1:])
