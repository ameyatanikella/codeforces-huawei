 // Retain separate components so an old route can be priced at today's rates.
 struct Stamp{double ge,c;int w;};
 Stamp ring[512];long saved=0;
 const int lag=atoi(envs("LAG","64"));
 const double onset=atof(envs("FROM",".53")),part=atof(envs("PART",".65")),ceilingM=atof(envs("CAP","3.2"));
 double allowance=0,share=0;
