from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace(' const bool adapt=', '''const unsigned int tenure=atoi(envs("K","12"));
 const int keep=atoi(envs("KEEP","0"));
 const double ratef=atof(envs("RATE","1"));
 static uint64_t seen[65536];
 static long since[65536];
 long hits[5]={},tries[5]={},instant[5]={},lastChange=0;
 int tick=0;
 uint64_t prevhash=0,lastHash=0;
 const bool adapt=''')
s=s.replace('   double frac=(t-start)*invDur;', '''   double frac=(t-start)*invDur;
   tick=min(4,int(frac*5));''')
s=s.replace('double target=(shortlist?', 'double target=(mainPass?ratef:1)*(shortlist?')
s=s.replace('  if(soft){\n   int old=win.before(m);','''  auto stale=[&](){
   if(!mainPass)return false;
   uint64_t hash=(s.Gi+m.dGi)*0x1022b71a3e389075ULL+(s.Ei+m.dEi)*0x707929a349c144ddULL+(s.cost+m.dC)*0x508a6c780e8bd25bULL;
   unsigned h=hash>>48;
   ++tries[tick];
   if(hash==prevhash)++instant[tick];
   if(seen[h]==hash&&since[h]<=iters&&since[h]>iters-524288){
    ++hits[tick];
    if(tenure&&since[h]+tenure>iters&&int(rng.next()&15)>=keep)return true;
   }
   prevhash=lastHash;lastHash=hash;
   seen[h]=hash;since[h]=iters;
   return false;
  };
  if(soft){
   int old=win.before(m);''')
s=s.replace('   applyMove(s,m);\n   win.update', '   if(stale())continue;\n   applyMove(s,m);\n   win.update')
s=s.replace('   if(!feasibleMove(s,m))continue;\n   applyMove(s,m);\n  }\n  accepted++', '   if(!feasibleMove(s,m)||stale())continue;\n   applyMove(s,m);\n  }\n  accepted++')
s=s.replace(' BADN=0;\n}', ''' if(mainPass&&getenv("LOG"))
  for(int i=0;i<5;i++)fprintf(stderr," %ld/%ld/%ld",instant[i],hits[i],tries[i]);
 BADN=0;
}''').replace(',lastChange=0','')
s=s.replace('const unsigned int tenure','const long tenure')
Path('lab.cpp').write_text(s)
