struct Swell{
 double begin=atof(envs("OPEN",".31")),end=atof(envs("END",".93")),next=begin;
 double share=atof(envs("SPEND",".095")),drop=atof(envs("LOSS",".8")),mood=atof(envs("MOOD",".7")),diff=atof(envs("DIV",".0085"));
 int width=atoi(envs("WIDTH","58")),span=atoi(envs("SPAN","78")),choices=atoi(envs("DEG","10"));
 double phase=atof(envs("PHASE",".065")),scatter=atof(envs("ISLANDS",".68")),toll=atof(envs("GAPS",".158"));
 long long launched=0,changes=0,large=0,wins=0,legal=0,events=0;
 double spent=0,loss=0,work=0,delta=0;
 void summary(){
  fprintf(stderr,"TIDE %lld %lld %lld %lld %lld %lld %.6f %.6f %.6f %.6f\n",launched,events,changes,large,wins,legal,spent,loss,work,delta);
 }
} swell;
static bool intervene(State&,WindowPenalty&,RNG&,double,double,double,double,double,double);
