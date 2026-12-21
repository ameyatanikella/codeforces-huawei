def loadSnapshot():
 cut('   fclose(archiveFile);','  }\n  t=elapsed();',r'''   auto pull=[&](void*a,size_t b){if(fread(a,1,b,archiveFile)!=b)abort();};
   pull(&rng.s,sizeof rng.s);pull(&memory0,sizeof memory0);pull(res,sizeof res);pull(bid,sizeof bid);
   pull(shock,sizeof shock);
   for(int i=0;i<N;i++){
    pull(&PREFN[i],4);if(PREFN[i]<0||PREFN[i]>24)abort();
    preferred[i].resize(PREFN[i]);
    if(PREFN[i])pull(preferred[i].data(),sizeof(int)*PREFN[i]);
   }
   if(fgetc(archiveFile)!=EOF)abort();
   fclose(archiveFile);
''')
