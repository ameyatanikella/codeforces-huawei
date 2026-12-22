from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('struct LinkHistory{','static int strata=atoi(envs("TUNE","1"));\nstruct LinkHistory{')
s=s.replace('   slot=same*10>=N*9?close:worst;if(qualityNow<quality[slot])return;', '''   // Protect the slow archive from the fast slot replacement policy.
   if(strata==1){
    if(same*100>=N*97){slot=close;if(qualityNow<quality[slot])return;}
   }else if(strata==2){
    int a=slot<6?0:slot<12?6:12,b=a==12?16:a+6;
    worst=close=a;
    for(int i=a+1;i<b;i++){
     if(quality[i]<quality[worst])worst=i;
     if(hit[i]>hit[close])close=i;
    }
    slot=hit[close]*100>=N*93?close:worst;
    if(a&&qualityNow<quality[slot])return;
   }else{
    // Keep elites, but select the replacement by its marginal contribution.
    if(same*100>=N*96)slot=close;
    else{
     double low=1e20;
     for(int i=0;i<16;i++){
      double q=quality[i]-.00006*hit[i];
      if(q<low)low=q,slot=i;
     }
    }
    if(qualityNow<quality[slot])return;
   }''')
s=s.replace('if(chronicle.active&&recent.count==16){','if(recent.count==16){')
Path('strata23.cpp').write_text(s)
