// Consecutive third cuts for a requested join. Keep a repairable option
// when none of the sampled rotations passes the one-step acceptance test.
struct Flare{
 int mode=0;
 double phase=0;
 long long sampled=0,good=0,spare=0,early=0;
 void init(){mode=atoi(envs("MODE","0"));}
 void show(long it,long acc){
  fprintf(stderr,"flare %ld %ld %lld %lld %lld %lld\n",it,acc,sampled,good,spare,early);
 }
} flare;
