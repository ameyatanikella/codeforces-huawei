c=(d/'tile.inc').read_text().split(' void solve(')[0]+'};\n'
c=c.replace('  int n=N;', '  int n=N;').replace('bool exact){','bool exact,WindowPenalty&w){')
c=c.replace('for(int j=0;j<n;j++){','for(int j=max(0,i-2*limit);j<min(n,i+2*limit);j++){')
c=c.replace('lost=penalty*max','lost=penalty*w.multiplier[v]*max').replace('upper[i][l]+=max','upper[i][l]+=w.multiplier[z]*max').replace('penB+=max','penB+=w.multiplier[y]*max')
c=c.replace('if(newpos+radius<lo[y])break;', 'if(newpos+radius<lo[y])break;')
s=s.replace('static void anneal(',c+'static void anneal(')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 static Tile globalDP;
 int per=atoi(envs("PER","65536")), range=atoi(envs("SPAN","10")),cnt=0;
 double degree=atof(envs("DEG","1.3"));
 RNG tilt(78172);
 double spent=0;
''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&frac>.12&&frac<.949&&!(iters&(per-1))){
    if(globalDP.run(s,tilt,range,degree/invT,price,pressure,deadline,false,win)){
     win.init(s);
     for(int j=0;j<N;j++)win.prefix[j+1]=win.prefix[j]+win.D[j];
     win.total=win.prefix[N];cnt++;
    }
    spent+=elapsed()-t;
   }
   if(soft&&dual.mode''')
s=s.replace(' closeWindows();\n offerBest(s);',' fprintf(stderr,"passes %d time %.6f\\n",cnt,spent);\n closeWindows();\n offerBest(s);')
