from build import *
def donor(s,mode):
 s=s.replace(' pair<int,int> select(const State&s,RNG&rng){',''' int alt[505]; bool joint;
 pair<int,int> select(const State&s,RNG&rng){
  joint=false;
  if(net.n>32&&rng.range(4)<CHANCE){
   int cur=net.n-1;
   for(int j=0;j<6;j++){
    int q=max(0,cur-rng.range(max(1,net.n/3)));
    auto path=net.p[q];int count=1;
    alt[path[N-1]]=N;
    for(int i=1;i<N;i++)alt[path[i-1]]=path[i];
    for(int i=0;i<N-1;i++)count+=brk[i]=alt[s.p[i]]!=s.p[i+1];
    if(count>126){cur=(cur+net.n)/2;continue;}
    if(count<16){cur=q;continue;}
    joint=true;
    return {0,N};
   }
  }'''.replace('CHANCE',str(3 if mode!=1 else 2)))
 return s.replace('    if(nn==degree&&rank[nn-1]>=z)continue;', '''    if(joint&&(rev?alt[job[j].from]==d.last:d.last<N&&alt[d.last]==job[j].from))z+=2*unit;
    if(nn==degree&&rank[nn-1]>=z)continue;''').replace('     if(g>cap)continue;', '     if(g>(joint?CAP:cap))continue;'.replace('CAP',str([6,12,18][mode]))).replace('double fit=d-ev*g+noise0', 'double fit=d-ev*g*(joint?MULT:1.)+noise0'.replace('MULT',['1.','.5','.18'][mode]))
v={'blocks':donor(base,0),'blockswide':donor(base,1),'blocksopen':donor(base,2)}
if __name__=='__main__':compile_cases(v,sys.argv[1:])
