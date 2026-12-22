from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace(' double nextMerge=.625;', ''' struct Miss{uint64_t id;int time;float coin;};
 static Miss failed[32768];
 int age=atoi(envs("AGE","16"));
 double margin=atof(envs("MARGIN","1"));
 long skips=0,tries=0,wins=0;
 double nextMerge=.625;''')
s=s.replace('     prevDepth=fraction>=origin?layers:0;', '''     ++tries;
     // Six endpoints identify the three directed edges to be cut.
     uint64_t id=0;
     for(int k:{m.a,m.b,m.c+1})
      id=(id<<18)+((s.at(k-1)+1)<<9)+s.at(k)+1;
     auto &miss=failed[id*11400714819323198485ULL>>49];
     if(miss.id==id&&tick-miss.time<age&&coin<=miss.coin*margin){++skips;return;}
     prevDepth=fraction>=origin?layers:0;''')
s=s.replace('      ++accepted;if(!win.total)offerBest(s);\n     }','''      ++wins;++accepted;if(!win.total)offerBest(s);
     }else miss={id,tick,float(coin)};''')
s=s.replace(' BADN=0;\n}', ''' if(getenv("TRACE79"))fprintf(stderr,"%ld %ld %ld %ld\\n",iters,tries,skips,wins);
 BADN=0;
}''')
Path('research/sources/former_names/solver_v79.cpp').write_text(s)
