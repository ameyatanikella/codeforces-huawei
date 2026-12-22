from pathlib import Path
d=Path('research/experiments/v60')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('struct LinkHistory{',(d/'pop.inc').read_text()+'\nstruct LinkHistory{')
s=s.replace('  int k=count++;','  int k=count++;')
s=s.replace('  int k=count++;\n  while(k&&key','  value+=elite.bonus*min(6,elite.freq[u][v]);\n  int k=count++;\n  while(k&&key')
s=s.replace(' if(int((r>>47)&7)<oldP&&recent.count>=4){',''' if(elite.cnt[u]&&int(r>>60)<elite.replace){
  v=elite.alt[u][r>>36&15];e=v;
 }else if(int((r>>47)&7)<oldP&&recent.count>=4){''')
s=s.replace(' if(int(a>>46&7)<oldP&&recent.count>=4){',''' if(elite.cnt[u]&&int(a>>60)<elite.replace){
  v=elite.alt[u][a>>36&15];e=v;
 }else if(int(a>>46&7)<oldP&&recent.count>=4){''')
s=s.replace('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if(mainPass&&frac>.28&&(iters&16383)==0){
     elite.observe(s,s.F()-pressure*win.total,scale);
     if(!(iters&65535)&&!BEST.p.empty())elite.observe(BEST,BEST_F,scale);
     elite.prepare(s);
    }
    if((iters&8191)==0)updateCoalitions(s,rng);''')
s=s.replace('    w.apply(cur,rng,TL*.98);','''    w.width=atoi(envs("BW","144"));w.apply(cur,rng,TL*.98);''')
s=s.replace('  cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);','  cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(memory0.strength(a,b)*.45+.55*elite.freq[a][b]/max(1,elite.nb));')
Path('research/sources/former_names/solver_v60.cpp').write_text(s)
