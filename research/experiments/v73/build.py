from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('  copy_n(s.p.data(),N,p[n++]);','''  auto a=p[n++];
  copy_n(s.p.data(),N,a);
  static int rounds=atoi(envs("PASSES","1"));
  static double gate=atof(envs("PROJ",".0"));
  static int width=atoi(envs("RANGE","0"));
  if(frac>=gate)for(int rep=0;rep<rounds;rep++){
   // A late job crosses a block of unrelated jobs. Reflection handles releases.
   bool changed=false;
   for(int dir=0;dir<2;dir++)for(int k=0;k<N;k++){
    int i=dir?N-1-k:k,u=a[i],d=dir?1:-1;
    int gap=dir?lo[u]-i:i-hi[u];
    if(gap<=0)continue;
    int best=0;double high=-1e30;
    for(int j=1;j<=gap+width;j++){
     int pos=i+d*j;
     if(pos<0||pos>=N)break;
     int v=a[pos];
     if(dir?isAnc(v,u):isAnc(u,v))break;
     if(j<gap)continue;
     if(!width){best=j;break;}
     int x=dir?a[pos]:pos?a[pos-1]:-1,y=dir?(pos+1<N?a[pos+1]:-1):a[pos];
     auto val=[&](int v,int w){return sv(v,w)*s.invQG-.002*rv(v,w);};
     double f=val(x,u)+val(u,y)-val(x,y)-.00015*(j-gap);
     if(f>high)best=j,high=f;
    }
    if(best){
     for(int j=0;j<best;j++)a[i+d*j]=a[i+d*(j+1)];
     a[i+d*best]=u;changed=true;
    }
   }
   if(!changed)break;
  }''')
Path('research/sources/former_names/solver_v73.cpp').write_text(s)
