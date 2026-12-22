from pathlib import Path
s=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
s=s[:s.index('static void exactBitmaskDP')]+s[s.index('static bool smallSearch'):]
s=s.replace('if(N<=15||elapsed()>=deadline)return;', 'if(elapsed()>=deadline)return;').replace('if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP','exactWindowDP')
s=s.replace(' int generation=0,tab',' int saved=0;\n int generation=0,tab')
s=s.replace('   swap(x,y);\n  }\n\n  if(best>=0)', '''   swap(x,y);
   // Keep partial beam paths, including those that cannot complete
   // in reference order. The trellis enforces windows at each arc.
   if(n&&k%13==9){
    for(int j=0;j<min(n,6);j++){
     int h=(j*n+n/2)/min(n,6);
     auto &t=x[h];
     if(t.rem.a==suffix.a&&t.rem.b==suffix.b)continue;
     auto *p=net.p[net.n-1-(saved++%min(net.n,1536))];
     copy_n(s.p.data(),N,p);
     int pos=rev?r-t.tm:l+t.tm;
     for(int b=k;b>=0;b--){
      auto z=route[b][h];auto &c=job[z.job];h=z.father;
      if(!rev)pos-=c.len;
      copy_n(s.p.data()+c.at,c.len,p+pos);
      if(rev)pos+=c.len;
     }
     pos=rev?l:l+t.tm;
     for(int b=0;b<m;b++){
      int a=rev?m-1-b:b;
      if(t.rem.has(a)){
       auto &c=job[a];copy_n(s.p.data()+c.at,c.len,p+pos);pos+=c.len;
      }
     }
    }
   }
  }

  if(best>=0)''')
s=s.replace('if(n&&k%13==9)', 'if(net.n&&n&&k%13==9)')
s=s.replace('   scan(s,rng,l,l+a,rng.range(2),stop);','''   scan(s,rng,l,l+a,rng.range(2),stop);
   if(saved>=768&&elapsed()<stop){
    net.solve(s,stop,max(0,net.n-1536));saved=0;
   }''')
s=s.replace('    double preBF=BEST_F;', '').replace('w.apply(cur,rng,TL*.98);','w.apply(cur,rng,TL*.971);').replace('net.n&&BEST_F>preBF+1e-12&&elapsed()<TL*.990','net.n&&w.saved&&elapsed()<TL*.990').replace('TL*0.015),max(0,net.n-960)','TL*0.021),max(0,net.n-1536)')
Path('research/sources/former_names/solver_regatta.cpp').write_text(s)
