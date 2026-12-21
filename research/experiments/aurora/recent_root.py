# Restore the failure filter from the Rapid comparison with exactly the
# same constants, without changing the clock or the width of the search.
inject('static bool chainStep(', 'static int lastTrial[505][505];')
change('    if(d+grant>bump&&precedenceBlock(s,m)){','''    if(d+grant>bump&&precedenceBlock(s,m)){
     int x=s.p[m.a],y=s.p[m.c];
     if(tick-lastTrial[x][y]<4&&int((rng.s>>30)&15)<14)return;''')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total)offerBest(s);\n     }else lastTrial[x][y]=tick;')
change('    mirror(s,win,shortlist);','    mirror(s,win,shortlist);memset(lastTrial,0,sizeof lastTrial);')
