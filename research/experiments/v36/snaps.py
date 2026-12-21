rep(' double fraction=0;', ' double fraction=0;int stamp=0;')
add('   if(N>=20&&(iters&16383)==0){','''   if(mainPass&&shortlist&&frac>=.08+.15*stamp){
    fprintf(stderr,"SLICE %d %.8f",stamp++,frac);
    for(int x:s.p)fprintf(stderr," %d",x+1);fprintf(stderr,"\\n");
   }''')
