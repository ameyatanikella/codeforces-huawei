t=tag
tag='plainboth'
exec((d/'both.py').read_text())
tag=t
s=s.replace('int main(){',(d/'chart.inc').read_text()+'\nint main(){')
a=s.index('   fprintf(stderr,"seed ')
b=s.index('   skip0=',a)
s=s[:a]+'''   if(getenv("SAVED")){
    FILE*f=fopen(getenv("SAVED"),"r");if(!f)return 2;
    vector<int> ord(N);
    for(int &x:ord){if(fscanf(f,"%d",&x)!=1)return 4;--x;}fclose(f);
    if(!validOrder(ord)||fullCost(ord)>B)return 5;
    cur.init(ord);offerBest(cur);
   }
   double t0=elapsed(),p0=cur.F();RNG st(33255501297ULL);
   parser.build(cur,st,t0+atof(envs("TAKE",".055"))*TL);
   fprintf(stderr,"seed %.8f %.6f %.8f %.6f %d %d %d\\n",100*exp(p0)/U,t0,100*exp(cur.F())/U,elapsed()-t0,parser.rounds,parser.total,parser.applied);
   if(getenv("SAVED")){
    for(int v:cur.p)printf("%d ",v+1);
    return 0;
   }
''' +s[b:]
