from build import *
s=(d/'crowd.cpp').read_text()
def quota(s,n):
 return s.replace('int b=(h+key[i]*13585u)>>16;',f'int b=(h+(i%{n})*2654435761u)>>16;').replace('&&pool[loc[b]].job==i','')
def anchor(s):
 s=s.replace('  for(int k=0;k<m&&n;k++){','''  Mask due=prefix(m);unsigned total=0;
  for(int k=0;k<m;k++){
   if(k){
    due.del(job[k-1].deadline);total^=key[k-1];
    x[n]={Mask{~prefix(k).a&prefix(m).a,~prefix(k).b&prefix(m).b},due,pi[k],k-1,total,0};
    route[k-1][n++]={-1,short(k-1)};
   }''')
 return s.replace('auto z=route[k][ix];ids[k]=z.job;ix=z.father;', 'if(ix<0){ids[k]=k;continue;}auto z=route[k][ix];ids[k]=z.job;ix=z.father;')
def terminal(s):
 return s.replace('     if(fit<floor', '''     if(tail){
      int z=tail.first();double rest=value[i][z];
      if(z<k+1&&tail.has(k+1))rest=max(rest,value[i][k+1]);
      fit+=.37*max(-.4,min(.4,rest));
     }
     if(fit<floor''')
v={'oneper':quota(s,1),'threeper':quota(s,3),'roots':anchor(s),'look':terminal(s),'rootmix':anchor(quota(s,2))}
compile_cases(v,sys.argv[1:])
