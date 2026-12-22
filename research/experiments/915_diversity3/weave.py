from build import *
s=(d/'crowd.cpp').read_text()
def weave(period,delay,rule):
 return s.replace('  copy_n(s.p.data(),N,p[n++]);','''  if(n>DELAY&&n%PERIOD==0){
   auto a=p[n-DELAY],b=p[n];
   int seen[505]{},j=0;
   bool late=RULE;
   for(int i=0;i<N;i++){
    int k=late?N-1-i:i;
    for(int x:{int(a[k]),s.p[k]})if(!seen[x]++)b[late?N-1-j:j]=x,j++;
   }
   n++;
  }else copy_n(s.p.data(),N,p[n++]);'''.replace('DELAY',str(delay)).replace('PERIOD',str(period)).replace('RULE',rule))
def cross(period,delay):
 return s.replace('  copy_n(s.p.data(),N,p[n++]);','''  if(n>DELAY&&n%PERIOD==0){
   int rank[505],seen[505]{},j=0;
   auto a=p[n-DELAY],b=p[n];
   for(int k=0;k<N;k++)rank[a[k]]=k;
   int x=0,y=0;
   while(j<N){
    while(seen[a[x]])x++;
    while(seen[s.p[y]])y++;
    int v=rank[s.p[y]]-y<s.pos[a[x]]-x?s.p[y]:a[x];
    b[j++]=v;seen[v]=1;
   }
   n++;
  }else copy_n(s.p.data(),N,p[n++]);'''.replace('DELAY',str(delay)).replace('PERIOD',str(period)))
v={'weave':weave(4,37,'n&4'),'braid':weave(3,8,'n&1'),'lace':weave(8,203,'n&8'),'stitch':cross(4,31)}
compile_cases(v,sys.argv[1:])
