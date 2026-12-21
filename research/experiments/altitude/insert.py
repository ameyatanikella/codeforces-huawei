sub('int main(){',(d/'insert.inc').read_text()+'\nint main(){')
sub(' double coverBound=0;', ''' double coverBound=0;
 if(N>=50){
  int cnt=atoi(envs("PATHS","10"));
  RNG independent(47189);
  for(int j=0;j<cnt&&elapsed()<TL*.055;j++){
   auto p=insertion.make(independent,j);
   if(validOrder(p))seeds.push_back({"gap",p});
  }
 }
 if(N<50||atoi(envs("ORIG","0"))){''')
sub('if(N>10)jointSeeds(seeds,rng,TL*0.13);','if(N>10)jointSeeds(seeds,rng,TL*0.13);}')
sub(' offerBest(cur);\n bool exact=', ''' fprintf(stderr,"seed %g %g %zu\\n",100*exp(cur.F())/U,elapsed(),seeds.size());
 offerBest(cur);
 bool exact=''')
sub('   double frac=(t-start)*invDur;fraction=frac;','''   static double launch=atof(envs("START","0."));
   double frac=launch+(1-launch)*(t-start)*invDur;fraction=frac;''')
