from build import *
s=(d/'crowd.cpp').read_text()
def transfer(modes,cut):
 r=s.replace(' Ring mem[505][505];',' Ring mem[505][505]; Way left[505],right[505];').replace('  h.way[0]={u.x,u.y,tide.at};','''  h.way[0]={u.x,u.y,tide.at};
  left[u.i]=right[u.j]=h.way[0];''')
 r=r.replace('  for(int v=0;v<n;v++){\n   auto q=h.way[v];\n   if(!q.when)break;', '''  Way l=mirrored?right[a]:left[a],r=mirrored?left[b]:right[b];
  for(int v=0;v<COUNT;v++){
   auto q=v<2?h.way[v]:v==2?l:v==3?r:Way{mirrored?l.a:r.a,mirrored?r.b:l.b,l.when&&r.when};
   if(!q.when)continue;
   if(v>=2&&h.way[0].when&&q.a==h.way[0].a&&q.b==h.way[0].b)continue;'''.replace('COUNT',str(modes)))
 return r.replace('  tc=reply.entries(s,g,options,tc);','  int saved=tc;tc=reply.entries(s,g,options,tc);'+cut)
v={'borrow':transfer(4,''),'fuse':transfer(5,'if(tc>saved)trials=min(20,trials);'),'sparse':transfer(5,'if(tc>saved+1)trials=min(12,trials);')}
assert all('Way l=mirrored?' in x for x in v.values())
compile_cases(v,sys.argv[1:])
