from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace(' turn(s,w,m,v);room-=v*pressure;', ''' room-=v*pressure;
 if(depth==prevDepth){
  auto fee=[&](int i,int j){
   int x=s.at(i),y=s.at(j);
   if(x<0||y<0)return 0.;
   uint32_t e=junction[x][y];
   return res[x]+bid[y]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
  };
  double credit=max({fee(m.a-1,m.b),fee(m.c,m.a),fee(m.b-1,m.c+1)});
  double held=pressure*max(0,v);
  if(room+min(held,.38*scal)+max(credit,0.)< -(.11*scal+.6*extension))return false;
 }
 turn(s,w,m,v);''')
s=s.replace('     prevDepth=fraction>=origin?layers:0;', '''     // Cache only failed starts. Both proposed outside joints must
     // match, and a larger acceptance allowance triggers a fresh search.
     struct Hit{unsigned key;int when;double coin;};
     static Hit table[32768];
     unsigned key=(s.p[m.a]*509u+s.p[m.b])*509u+s.p[m.c];
     key=key*509u+s.p[m.b-1];
     Hit &e=table[(key*2654435761u)>>17];
     if(e.key==key&&accepted-e.when<96&&coin<e.coin+.15/invT)return;
     prevDepth=fraction>=origin?layers:0;''')
s=s.replace('      ++accepted;if(!win.total)offerBest(s);\n     }','      ++accepted;if(!win.total)offerBest(s);\n     }else e={key,int(accepted),coin};')
assert 'else e={key' in s
if name=='jetx':
 s=s.replace('(.11*scal+.6*extension)','(.025*scal+.26*extension)').replace('accepted-e.when<96','accepted-e.when<425').replace('nextK=30;stepK=5','nextK=24;stepK=4')
if name=='foilx':
 a=s.index(' if(depth==prevDepth){\n  auto fee')
 b=s.index(' turn(s,w,m,v);',a)
 s=s[:a]+s[b:]
 s=s.replace('accepted-e.when<96','accepted-e.when<680').replace('coin<e.coin+.15/invT','coin<e.coin+.6/invT')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
