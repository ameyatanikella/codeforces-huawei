from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace(' int generation=0,tab',' short slack[M][M];\n int generation=0,tab')
s=s.replace('  Line*x=front,*y=after;', '''  // A retained prefix can be closed by appending the remaining jobs
  // in reference order. Each residual run shifts only to the right.
  for(int i=0;i<m;i++){
   int x=1000;
   for(int j=i;j<m;j++)slack[i][j]=x=min(x,job[j].late-pi[j]);
  }
  Mask rest={};
  Line*x=front,*y=after;''')
s=s.replace('   for(int j=0;j<n;j++){\n    auto&t=x[j];Mask a=t.rem;', '''   for(int j=0;j<n;j++){
    auto&t=x[j];Mask a=t.rem;''')
s=s.replace('     Mask tail=a;tail.del(i);','''     Mask tail=a;tail.del(i);
     double extra=0;
     if(g<=4&&d>high-.72){
      Mask b=tail;
      double sum=d;
      int prev=i,now=at+z.len;
      bool legal=true;
      while(b){
       int u=b.first(),e;
       if(u<64){
        U64 bits=(~b.a)&(~0ULL<<u);
        if(bits){e=__builtin_ctzll(bits);b.a&=(~0ULL<<e);}
        else{e=64;b.a=0;}
       }else{
        e=64+__builtin_ctzll((~b.b)&(~0ULL<<(u-64)));b.b&=(~0ULL<<(e-64));
       }
       double join=value[prev][u];
       sum+=join;
       extra+=max(-.28,join);
       if(now-pi[u]>slack[u][e-1])legal=false;
       now+=pi[e]-pi[u];prev=e-1;
      }
      sum+=value[prev][m];
      extra+=max(-.28,value[prev][m]);
      if(legal&&sum>high)high=sum,best=k,owner=j,id0=i,rest=tail;
     }''')
s=s.replace('if(cost>high)high=cost,best=k,owner=j,id0=i;','if(cost>high)high=cost,best=k,owner=j,id0=i,rest=tail;')
s=s.replace('double fit=d-ev*g+', 'double fit=d+.45*extra-ev*g+')
s=s.replace('   auto p=s.p;\n   int a=rev?r-pi[best+1]:l;', '''   while(rest)ids[++best]=rest.pop();
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;''')
if name=='tidex':s=s.replace('.45*extra','0*extra').replace('g<=4&&d>high-.72','g<=3&&d>high-.15')
if name=='inletx':s=s.replace('.45*extra','.82*extra').replace('g<=4&&d>high-.72','g<=6').replace('width=244','width=128').replace('fee=0.188','fee=.085')
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
