from build import *
s=(d/'crowd.cpp').read_text()
def finish(limit,blend):
 return s.replace('int owner=0,id0=-1;', 'int owner=0,id0=-1;Mask remain{};').replace('''     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }''','''     double residual=0;
     if(g<=LIMIT){
      Mask starts={tail.a&~(tail.a<<1),tail.b&~((tail.b<<1)|(tail.a>>63))};
      Mask ends={tail.a&~((tail.a>>1)|(tail.b<<63)),tail.b&~(tail.b>>1)};
      int prev=i;
      while(starts){residual+=value[prev][starts.pop()];prev=ends.pop();}
      residual+=value[prev][m];
      if(d+residual>high){
       Mask b=tail;int a=at+z.len;
       bool ok=true;
       while(b){
        auto&q=job[b.pop()];
        if(q.early>a||q.late<a){ok=false;break;}
        a+=q.len;
       }
       if(ok)high=d+residual,best=k,owner=j,id0=i,remain=tail;
      }
     }'''.replace('LIMIT',str(limit))).replace('double fit=d-ev*g+',f'double fit=d-ev*g+{blend}*residual+').replace('   int a=rev?r-pi[best+1]:l;', '''   while(remain)ids[++best]=remain.pop();
   int a=l;''')
v={'complete':finish(2,0),'lasting':finish(6,.18),'trail':finish(3,.38)}
compile_cases(v,sys.argv[1:])
