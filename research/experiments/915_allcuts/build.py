from pathlib import Path
p=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
code=(p/'kernel.inc').read_text().replace('endingMin[505],due[505]={}','endingMin[505]')
src=base.replace('static void polish(State&',code+'\nstatic void polish(State&')
(p/'allcuts.cpp').write_text(src.replace('w.apply(cur,rng,TL*.98);','w.apply(cur,rng,TL*.955);\n    scanJoins(cur,rng,TL*.985);'))
replay=src.replace('  exactBudget(cur);','  if(const char* path=getenv("CUT_REPLAY")){\n   auto f=fopen(path,"r");\n   vector<int> p(N);\n   for(int& v:p){if(fscanf(f,"%d",&v)!=1)return 2;--v;}\n   fclose(f);cur.init(p);\n   if(!validOrder(p)||cur.cost>B)return 3;\n   BEST=cur;BEST_F=cur.F();\n   scanJoins(cur,rng,elapsed()+TL,getenv("CUT_AUDIT"));\n  }else{\n  exactBudget(cur);').replace(' const vector<int>&out=', ' }\n const vector<int>&out=')
(p/'replay.cpp').write_text(replay)
