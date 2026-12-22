from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('double wave=.34,wake=0;', '''double wave=.32,wake=0;
 double strength=1.,base=0;
 State parent;
 int center=0;''')
s=s.replace('  if(!win.total)offerBest(s);\n };\n constexpr double sens', '''  if(!win.total)offerBest(s);
  // Closed-loop excursion size. Penalize less after large disruptions.
  int broken=0;
  for(int i=0;i<np;i++)broken+=s.pos[pairA[i]]+1!=s.pos[pairB[i]];
  if(np)strength=clamp(strength*exp(.45*(.45-double(broken)/np)),.4,3.);
 };
 constexpr double sens''')
s=s.replace('altered=false;np=0;', 'altered=false;').replace('  if(np)strength=', '  if(np)strength=').replace(')),.4,3.);', ')),.4,3.);np=0;')
s=s.replace('wave=frac+.036;wake=frac+.007;', '''wave=frac+.026;wake=frac+.005;
    center=BADN?s.pos[BADA[pivotRng.range(BADN)]]:pivotRng.range(N);''')
s=s.replace('int(1.8e6/invT)','int(strength*1.8e6/invT)').replace('if(trust[a]<8||pivotRng.range(10))continue;', '''if(trust[a]<7||pivotRng.range(3+min(24,abs(center-k)*30/N)))continue;''')
s=s.replace('double strength=1.,base=0;\n State parent;', 'double strength=1.;')
assert 'if(np)strength' in s and 'np=0;' in s[s.index('if(np)strength'):]
if name=='keelson':
 s=s.replace('  altered=false;', '''  altered=false;''')
 s=s.replace(' double strength=1.;',' double strength=1.;State save;').replace('    center=BADN?', '    save=s;center=BADN?')
 s=s.replace('  if(np)strength=', '''  // Compare each excursion with its starting state after removing the bias.
  int due=0;
  for(int i=0;i<N;i++)due+=win.multiplier[save.p[i]]*win.distance(save.p[i],i);
  if(s.F()-save.F()-(price-1)*(s.cost-save.cost)*INV_B+pressure*(due-win.total)<-3/invT){
   s=save;win.init(s);win.total=due;
   for(int i=0;i<N;i++)win.prefix[i+1]=win.prefix[i]+win.D[i];
  }
  if(np)strength=''')
if name=='gulf':
 s=s.replace('3+min(24,abs(center-k)*30/N)','6').replace('center=BADN?s.pos[BADA[pivotRng.range(BADN)]]:pivotRng.range(N);','').replace(' int center=0;','')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
