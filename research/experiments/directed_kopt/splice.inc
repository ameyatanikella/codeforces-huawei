// Summaries for every split of the variable component of a two-cycle cover.
// A fragment contains exactly the positions marked in its set. For A then B,
// any predecessor of a node in A located in B invalidates the concatenation.
struct Segment{
 int len,early,late;
 ll o,p,cost;
 Bits set[8],need[8];
};
Segment pre[L],suf[L],before,after;
ll sums[L];
int indexSeg[L],flex;
bool insertBlock;
void prepValues(){
 sums[0]=0;
 for(int i=0;i<N;i++)sums[i+1]=sums[i]+s->PO[i]*PIN[s->p[i]];
}
void span(Segment&a,int i,int j)const{
 if(i==j){
  a.len=0;a.early=-999;a.late=999;a.cost=a.o=a.p=0;
  return;
 }
 a.len=j-i;
 int t=31-__builtin_clz((unsigned)(j-i));
 const auto&x=table[t][i];const auto&y=table[t][j-(1<<t)];
 a.early=i+max(x.early,y.early);a.late=i+min(x.late,y.late);
 a.o=s->PO[j]-s->PO[i];a.p=s->PP[j]-s->PP[i];
 a.cost=sums[j]-sums[i]-s->PO[i]*a.p;
 if(arcs)for(int w=0;w<words;w++){
  a.set[w]=first[j][w]^first[i][w];
  a.need[w]=x.pre[w]|y.pre[w];
 }
}
void linkParts(Segment&z,const Segment&a,const Segment&b)const{
 if(!a.len){z=b;return;}
 if(!b.len){z=a;return;}
 z.early=max(a.early,b.early-a.len);z.late=min(a.late,b.late-a.len);
 z.cost=a.cost+b.cost+a.o*b.p;
 z.o=a.o+b.o;z.p=a.p+b.p;z.len=a.len+b.len;
 if(arcs)for(int w=0;w<words;w++){
  if(a.need[w]&b.set[w])z.early=2000;
  z.need[w]=a.need[w]|b.need[w];z.set[w]=a.set[w]|b.set[w];
 }
}
void range(Segment&z,int x,int stop)const{
 span(z,0,0);
 while(x!=stop){
  int a=to[x],b=right[a];Segment t{};
  span(t,a,b);linkParts(z,z,t);x=b;
 }
}
// blocks in the other component are indexed by their ending cut, including a
// boundary at the dummy. Identify membership from the current component labels.
void prepareSplit(int x,const int*part){
 insertBlock=part[x]!=part[0];
 int start=0,ends[L];
 if(insertBlock){
  int i=to[x],j=right[i];Segment rest{};
  span(before,i,j);range(rest,j,x);
  linkParts(before,before,rest);
 }else{
  range(before,0,x);range(after,x,back[N]);
  start=right[0];while(part[start]==part[x])start=right[start];
 }
 flex=0;int v=start;
 span(pre[0],0,0);
 do{
  if(to[v]==N)break;
  int i=to[v],j=right[i];Segment t{};span(t,i,j);
  indexSeg[j]=flex;ends[flex]=j;
  linkParts(pre[flex+1],pre[flex],t);
  v=j;++flex;
 }while(v!=start);
 span(suf[flex],0,0);
 for(int k=flex;k--;){
  int e=ends[k];Segment t{};
  span(t,left[e],e);linkParts(suf[k],t,suf[k+1]);
 }
}
// Once prepared, each alternative needs a pair of range lookups and at most
// five constant-size joins. y has not yet participated in the exchange.
int splice(int y){
 Segment a{},b{},t{};
 if(!y){span(a,0,0);b=pre[flex];}
 else{
  int h=y>>6;Bits v=marks[h]&(~0ULL<<(y&63));
  if(!v){do v=marks[++h];while(!v);}
  int e=h*64+__builtin_ctzll(v),k=indexSeg[e];
  span(t,left[e],y);linkParts(a,pre[k],t);
  span(t,y,e);linkParts(b,t,suf[k+1]);
 }
 if(insertBlock){
  linkParts(t,a,before);linkParts(t,t,b);
 }else{
  linkParts(t,before,b);linkParts(t,t,a);linkParts(t,t,after);
 }
 if(t.early>0||t.late<0||t.len!=N)return 2;
 change=t.cost-sums[N];
 return s->cost+change>B?4:0;
}
