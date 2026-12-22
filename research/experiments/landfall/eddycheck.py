from build import *
f=Path('research/sources/former_names/solver_eddy.cpp').read_text()
# How often is the new branch contributing to a legal incumbent?
s=replace(f,'static void anneal(','static long tries,hit,legal,leaders;static double liftLog;\nstatic void anneal(')
s=replace(s,'     rescue(pressure*(pay-old));','''     ++tries;double prev=BEST_F;long aa=accepted;
     rescue(pressure*(pay-old));
     if(accepted>aa){
      ++hit;
      if(!win.total)++legal;
      if(BEST_F>prev){++leaders;liftLog+=BEST_F-prev;}
     }''')
s=replace(s,' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%ld %ld %ld %ld %.13g\n",tries,hit,legal,leaders,liftLog);
 fputs(buf.c_str(),stdout);''')
save('eddymeter',s)
