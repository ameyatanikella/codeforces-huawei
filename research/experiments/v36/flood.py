exec(open('trellis.py').read())
rep('int size=atoi', '''int d=atoi(envs("PAD","1")),touch=atoi(envs("TAKE","48")),mode=atoi(envs("RULE","0"));
 int size=atoi''')
rep('M=2048,H=8192,K=6400;','M=2048,H=32768,K=25000,X=11000;')
rep(' Set cells[M+1];',' Set cells[X+1];')
rep('(64-13)','(64-15)')
rep('if(!i){i=++count;','if(!i&&count<X){i=++count;')
rep('a[j]<=k&&k<=b[j]', 'a[j]-2*d<=k&&k<=b[j]+2*d')
rep('   int q=0;','''   if(k+1<N&&d>0){
    int reps=min(r,touch);
    int end=y->count;
    for(int ii=0;ii<reps;ii++){
     int j=n-ii*r/reps;auto a=p[j];
     for(int t=k;t>=max(0,k+1-d);--t){
      int v=a[t];if(hi[v]<k+1)continue;
      bool pass=true;
      for(int h=t+1;h<=k;h++)if(isAnc(a[h],v)){pass=false;break;}
      if(!pass)continue;
      auto b=bits[j]^key[v];
      if(mode==1&&!x->row[x->slot(b)])continue;
      if(mode==2&&t<k&&j!=n)continue;
      for(int f=k+1;f<min(N,k+1+d);++f){
       int w=a[f];if(lo[w]>k||isAnc(w,v))continue;
       bool ok=true;
       for(int h=k+1;h<f;h++)if(isAnc(w,a[h])){ok=false;break;}
       if(ok)y->add(b^key[w]);
      }
     }
    }
    miss+=y->count-end;
   }
   int q=0;''')
rep('int j=n-ii*r/reps','int j=n-ii*r/reps')
