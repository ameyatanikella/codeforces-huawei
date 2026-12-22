from pathlib import Path
s=Path('hyb3e.cpp').read_text()
s=s.replace('static int extraSteps;', '''static int extraSteps;
static const int opt22=atoi(getenv("TUNE")?getenv("TUNE"):"0");''')
s=s.replace('    // Pass the uncredited', '''    if(opt22&1){
     unsigned z=memo.mark(s,h);auto&f=memo.saved[z>>16];
     if(f.when&&f.key==z&&tide.at-f.when<1024&&val<=f.room+.024*scal)continue;
    }
    // Pass the uncredited''')
s=s.replace('   for(int t=0,z=0,gap=1;t<trials;t+=2){','''   // Close a second high-value arc, varying which of the two loose ends to repair.
   if(opt22&2)for(int z=0;z<min(span,6);z++){
    int a=pi[z],b=pj[z];if(!use[z])continue;
    int x=b?P[b-1]:N,y=a<N?P[a]:N;
    auto add=[&](int k){
     if(a>b?k>b+2&&k<a-2:k<a-2||k>b+2)ci[ns]=a,cj[ns]=b,ck[ns++]=k;
    };
    if(x<N&&PREFN[x])add(Q[PREF[x*24]&65535]);
    if(y<N&&nr[y])add(Q[invQ[y][0]]+1);
   }
   for(int t=0,z=0,gap=1;t<trials;t+=2){''')
s=s.replace('   layers=frac<.44?12:12;', '''   layers=frac<.44?12:12;
   if(opt22&4){
    // Trade early depth for more independent attempts. Deepen near freezing.
    layers=frac<.42?4:frac<.69?8:12;
    stepK=invK=frac<.46?3:frac<.7?4:5;
    nextK=frac<.46?14:frac<.7?22:30;
   }''')
Path('forge22.cpp').write_text(s)
