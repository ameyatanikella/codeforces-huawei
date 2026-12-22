from build import *
s=(d/'crowd.cpp').read_text()
def expand(radius,limit,gate):
 return s.replace('   int q=0;\n   int ref=s.p[k]', '''   // Exchange a maximal prefix element for a minimal suffix element.
   // Reconnect through any archived prefix of adjacent cardinality.
   if(GATE){
    int stopAt=min(M-1,y->count+LIMIT);
    for(int j=r-1;j>=0&&y->count<stopAt;j--){
     if(j<r-1&&by[j]==by[j+1])continue;
     auto row=p[j+offset];
     for(int delta=1;delta<=RADIUS&&y->count<stopAt;delta++)
      for(int a=max(0,k-delta+1);a<=k&&a+delta<N&&y->count<stopAt;a++){
       int b=a+delta,u=row[a],v=row[b];
       if(hi[u]<=k||lo[v]>k)continue;
       bool ok=true;
       for(int z:succ[u])if(find(row+a+1,row+k+1,z)!=row+k+1){ok=false;break;}
       if(!ok)continue;
       for(int z:pred[v])if(z==u||find(row+k+1,row+b,z)!=row+b){ok=false;break;}
       if(ok)y->add(bits[j]^key[u]^key[v],trace[j]^tag[u]^tag[v]);
      }
    }
   }
   int q=0;
   int ref=s.p[k]'''.replace('GATE',gate).replace('LIMIT',str(limit)).replace('RADIUS',str(radius)))
v={'lattice':expand(2,320,'offset==0'),'plait':expand(1,128,'true'),'halo':expand(6,65,'offset==0||offset>1500')}
compile_cases(v,sys.argv[1:])
