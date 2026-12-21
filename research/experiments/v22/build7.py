from pathlib import Path
s=Path('base.cpp').read_text()
s=s.replace(' const bool adapt=', '''const double push=atof(envs("PUSH",".8")),bleed=atof(envs("BLEED",".68")),bounce=atof(envs("BUMP","1")),kick=atof(envs("KICK",".32")),finish=atof(envs("END",".944"));
 int slots[4096]={};long novel=0,oldNovel=0,toggle=0;
 double repeat=0;
 const bool adapt=''')
s=s.replace('    double u=frac/0.85;', '    double u=frac/finish;')
s=s.replace('    double rate=(accepted-last)/8192.0;', '''    double rate=(accepted-last)/8192.0;
    if(mainPass&&shortlist&&frac>.22){
     double hits=1.-double(novel-oldNovel)/max(1L,accepted-last);
     repeat=.8*repeat+.2*hits;
     rate*=1-push*repeat;
     if((iters&65535)==0&&repeat>kick){
      toggle=iters+8192;
      for(int u=0;u<N;++u){
       int v=s.at(s.pos[u]+1);
       if(v>=0&&recent.count==16&&v==recent.next[u][rng.range(16)]) BADA[rng.range(BADN)]=u;
      }
     }
    }
    oldNovel=novel;''')
s=s.replace('double target=(shortlist?', 'double target=(mainPass?1-(1-bleed)*frac:1)*(shortlist?')
s=s.replace('invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*(iters<toggle?bounce:1.));')
s=s.replace('  accepted++;','''  if(mainPass){
   unsigned k=unsigned(s.Gi*0x75ad16d1ULL+s.cost*0x8cf241adULL+s.Ei*0x79783731ULL);
   if(slots[k>>20]!=int(k))novel++;
   slots[k>>20]=int(k);
  }
  accepted++;''')
Path('lab.cpp').write_text(s)
