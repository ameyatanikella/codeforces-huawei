// Diversity price for entries that repeat a feature at the same layer.
int tags0[W],tags1[W],tag0[W*(K+M/2+3)];
int stamp[1<<14]={},counter[1<<14];
double bonus[512];
float known[M][M]={},placement[505][M]={};
int kind0=atoi(envs("DIFFER","1"));
double weight0=atof(envs("WD",".065")),growth=atof(envs("GROW","1."));
double structural=atof(envs("POPULAR",".045")),slots=atof(envs("SLOTS",".053"));
