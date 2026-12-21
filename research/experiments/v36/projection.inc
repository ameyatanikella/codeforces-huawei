// Insert the selected agents into a fixed core, allowing all permutations
// that respect precedence. One row per subset covers every possible prefix.
static void shelves(const int16_t*row,int16_t out[][505],int l,int end,const int*selected,int count){
 int bit[505]={},gaps[505],core[505],m=0;
 int ready[8]={},latest[8],depends[8]={};
 for(int j=0;j<count;j++)bit[row[selected[j]]]=1<<j;
 for(int k=l;k<end;k++){
  int u=row[k];
  gaps[u]=m;
  if(!bit[u])core[m++]=u;
 }
 // Gaps outside the interval do not constrain a projected prefix.
 int inside[505]={};
 for(int k=l;k<end;k++)inside[row[k]]=1;
 for(int j=0;j<count;j++){
  int v=row[selected[j]];latest[j]=m;
  for(int u:pred[v])if(inside[u]){
   if(bit[u])depends[j]|=bit[u];
   else ready[j]=max(ready[j],gaps[u]+1);
  }
  for(int u:succ[v])if(inside[u]&&!bit[u])latest[j]=min(latest[j],gaps[u]);
 }
 for(int mask=0;mask<1<<count;mask++){
  int a=0,b=m,slot[8];bool ok=true;
  for(int j=0;j<count;j++)if(mask>>j&1){
   ok&=!(depends[j]&~mask);
   slot[j]=a=max(a,ready[j]);
  }
  for(int j=count-1;j>=0;j--)if(!(mask>>j&1))slot[j]=b=min(b,latest[j]);
  if(!ok||a>b){
   copy(row+l,row+end,out[mask]+l);
   continue;
  }
  int k=0,t=l;
  for(int side=1;side>=0;side--)for(int j=0;j<count;j++)if((mask>>j&1)==side){
   while(k<slot[j])out[mask][t++]=core[k++];
   out[mask][t++]=row[selected[j]];
  }
  while(k<m)out[mask][t++]=core[k++];
 }
}
