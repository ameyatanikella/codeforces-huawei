from build import *
s=(d/'remap.cpp').read_text()
def near(s):
 return s.replace('  cut[n++]=b;', '''  if(b!=base&&b>0&&b<N&&r.range(3)){
   int x=s.p[b-1],y=s.p[b];
   if(h<22&&s.pos[x]-lo[x]<1&&hi[y]-s.pos[y]<1)continue;
  }
  cut[n++]=b;
  if(n<=K&&b&&b<N&&h%3!=2){
   int z=h%3?b-coalBwd[s.p[b-1]]:b+coalFwd[s.p[b]];
   if(z>=0&&z<=N&&find(cut,cut+n,z)==cut+n)cut[n++]=z;
  }''')
def soft(s):
 return s.replace('  double gain[K+1][K+1];','  double gain[K+1][K+1];').replace('   if(at<early[j]||at>late[j]||(need[j]&~m))continue;', '''   if((need[j]&~m)||at+4<early[j]||at-4>late[j])continue;
   int penalty=0;
   if(at<early[j]||at>late[j])for(int t=cut[j];t<cut[j+1];t++){
    int v=s.p[t];penalty+=w.multiplier[v]*WindowPenalty::distance(v,at+t-cut[j]);
   }''').replace('dp[b][j]=value-bill*p[j]','dp[b][j]=value-bill*p[j]-pressure*penalty').replace('diff-=w.D[i];','diff+=w.multiplier[q.p[i]]*WindowPenalty::distance(q.p[i],i)-w.D[i];')
def seed(s):
 return s.replace(' int reach=min(N,170);',''' int reach=min(N,170);
 if(recent.count==16){
  int a=r.range(16);
  for(int t=0;t<18&&n<=K;t++){
   int b=cut[n-1];if(!b)break;
   int v=recent.next[s.p[b-1]][a];if(v<0)break;
   int k=s.pos[v];if(find(cut,cut+n,k)!=cut+n)break;
   cut[n++]=k;
  }
 }''')
def debt(s):
 return s.replace(' int base=cut[0]=s.pos[u]+1;', ''' if(w.total){
  int a=r.range(w.total);
  int k=upper_bound(w.prefix,w.prefix+N+1,a)-w.prefix-1;
  if(k>=0&&k<N)u=s.p[k];
 }
 int base=cut[0]=s.pos[u]+1;''')
v={'bundle':near(s),'flex':soft(s),'heir':seed(s),'arrears':debt(soft(s))}
compile_cases(v,sys.argv[1:])
