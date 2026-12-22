from workshop import *
import parallax
def core(m):
 z=parallax.make(dunlin(),m)
 assert not(m&4099)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub(' static constexpr int mode='+str(m)+';','')
 sub(' double interval()const{return mode&4?.145:mode&8?.054:mode&16?.31:mode&32?.023:2.;}', '')
 sub(' double first()const{return mode&1024?.025:mode&2048?.305:.133;}','')
 step='.145'if m&4 else '.054'if m&8 else '.31'if m&16 else '.023'if m&32 else '2.'
 first='.025'if m&1024 else '.305'if m&2048 else '.133'
 sub('const double local=mode&128?.89:mode&256?.26:.47,dis=.65,cost=.72;', 'const double local='+('.89'if m&128 else '.26'if m&256 else '.47')+',dis=.65,cost=.72;')
 sub('weight[u][v]=mode&512?.42*weight[u][v]+.58*val:val;', 'weight[u][v]='+('.42*weight[u][v]+.58*val;'if m&512 else 'val;'))
 sub('double reflect=prx.mode&64?.201:.385;', 'double reflect='+('.201;' if m&64 else '.385;'))
 sub('prx.next=prx.interval()<1.?prx.first():2.;','prx.next='+(first if step!='2.'else '2.')+';')
 sub('    bool due=frac>=reflect,flip=due&&!(prx.mode&2),extra=frac>=prx.next;','    bool flip=frac>=reflect,extra=frac>=prx.next;')
 sub('    if(due)reflect+=prx.mode&64?.116:.25;', '    if(flip)reflect+='+('.116;'if m&64 else '.25;'))
 sub('    if(extra)prx.next=frac+prx.interval();','    if(extra)prx.next=frac+'+step+';')
 sub('    bool refresh=(due&&!(prx.mode&1))||extra;\n    if(flip||refresh){','    {')
 sub('     if(prx.mode&4096)prx.refit(s,shortlist,true,false);\n     else{edgePrices(s.invQG);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();}', '     edgePrices(s.invQG);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();')
 sub('void refit(const State&s,unsigned shortlist,bool update,bool flip){\n  if(update){','void refit(const State&s,unsigned shortlist){\n  {')
 sub('prx.refit(s,shortlist,refresh,flip);','prx.refit(s,shortlist);')
 assert 'prx.mode'not in z and z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for m in [516,16,64,1032,256]:print(m,len(core(m)))
