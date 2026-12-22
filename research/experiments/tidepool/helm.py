from build import *
sp=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
def incoming(t):
 t=replace(t,' int next[505][16];',' int next[505][16],incoming[505][16];')
 return replace(t,' void indexRows(){',''' void indexRows(){
  for(int j=0;j<count;j++){
   for(int i=0;i<N;i++)incoming[i][j]=-1;
   for(int i=0;i<N;i++)if(next[i][j]>=0)incoming[next[i][j]][j]=i;
  }''')
def backfill(s,kind):
 t=incoming(s)
 # The two heads in the shortlist can just reproduce the edge we
 # want to remove. Use a snapshot to fill this otherwise wasted pair.
 tag='if(i==j||i==j+1)continue;'
 condition='i==j'if kind==0 else 'i==j||len>1'
 key='   int gap=len;\n   if(++z0==span)z0=0,++len;'
 t=replace(t,key,'''   if(('''+condition+''')&&recent.count){
    int donor=(tick+z0+depth)%recent.count;
    if(z<limit){
     int x=recent.next[u][donor];
     if(x==v)donor=recent.alternative(u,donor,(tick+v)&255),x=recent.next[u][donor];
     if(x>=0)j=s.pos[x];
    }else{
     int x=recent.incoming[v][donor];if(x>=0)i=s.pos[x]+1;
    }
   }
'''+key)
 return t
save('telltale',backfill(sp,0))
save('rigging',backfill(sp,1))
# Use the best legal answer as the other parent, even if it ceased
# to be one of the recent local peaks.
key='   int gap=len;\n   if(++z0==span)z0=0,++len;'
save('bosun',replace(sp,key,'''   if((i==j||len>1)&&!BEST.p.empty()){
    if(z<limit){
     int x=BEST.at(BEST.pos[u]+1);if(x>=0&&x!=v)j=s.pos[x];
    }else{
     int x=BEST.at(BEST.pos[v]-1);if(x>=0&&x!=u)i=s.pos[x]+1;
    }
   }
'''+key))
