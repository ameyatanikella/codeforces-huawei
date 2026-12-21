exec(open("base.py").read())
pre('static int invK,invQ[505][12],nr[505];','''static int tenure,avoid,stamp=1,strength;
static long hits,attempts;
static int seen[65536];static uint64_t which[65536];
static bool cycle(const State&s,const Move&m,bool write){
 uint64_t k=uint64_t(s.cost+m.dC)*11995408973635179863ULL+uint64_t(s.Ei+m.dEi)*0x94d049bb133111ebULL+uint64_t(s.Gi+m.dGi)*0xbf58476d1ce4e5b9ULL;
 int idx=k>>48;
 if(write){
  which[idx]=k;seen[idx]=++stamp;return false;
 }
 ++attempts;
 if(which[idx]==k&&stamp-seen[idx]<tenure){hits++;return true;}
 return false;
}''')
pre(' nextK=48;stepK=4;',''' tenure=atoi(envs("K","64"));avoid=atoi(envs("AV","3"));strength=atoi(envs("POWER","16"));''')
rep('   applyMove(s,h);w.update(s,h,p);return true;', '''   if((avoid&2)&&cycle(s,h,false))continue;
   cycle(s,h,true);
   applyMove(s,h);w.update(s,h,p);return true;''')
rep('   applyMove(s,m);\n   win.update(s,m,diff);','''   if((avoid&1)&&cycle(s,m,false)&&int(rng.s>>38&15)<strength){if(avoid&4)rescue(0);continue;}
   cycle(s,m,true);
   applyMove(s,m);
   win.update(s,m,diff);''')
pre(' BADN=0;\n}', ''' if(getenv("LOG"))fprintf(stderr,"%ld/%ld/%ld/%ld",hits,attempts,accepted,iters);''')
put("lab.cpp")
