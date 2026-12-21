from pathlib import Path
exec(open('census.py').read().split("Path('checkcuts.cpp')")[0])
s=s.replace(' for(int i=0;i<N-1;i++)for(int k=i+1;k<N;k++){',Path('two.inc').read_text()+' for(int i=0;i<N-1;i++)for(int k=i+1;k<N;k++){')
s=s.replace('for(int j=i+1;j<=k;j++){','for(int j=k;j<=k;j++){').replace('++valid[w];','++valid[w];paired(i,k,l);')
s=s[:s.index(' if(N<15)')]+r'''
 if(N<12){
  double brute=0;
  for(int i=0;i<N;i++)for(int k=i+1;k<N;k++)for(int l=k+1;l<=N;l++){
   auto q=p;rotate(q.begin()+i,q.begin()+k,q.begin()+l);
   if(!validOrder(q)||fullCost(q)>B)continue;
   for(int x=0;x<N;x++)for(int y=x+1;y<N;y++)for(int z=y+1;z<=N;z++){
    bool hit=false;for(int j:{i,i+l-k,l})if(x==j||y==j||z==j)hit=true;
    if(!hit)continue;
    auto r=q;rotate(r.begin()+x,r.begin()+y,r.begin()+z);
    if(validOrder(r)&&fullCost(r)<=B)brute=max(brute,scoreF(r)-base);
   }
  }
  if(fabs(top-brute)>1e-10)return 13;
 }
 printf("%d,%lld,%lld,%.12f",N,firsts,tested,100*exp(base)*expm1(top)/U);
 for(int x:bestCut)printf(",%d",x);puts("");
}
'''
Path('checktwo.cpp').write_text(s)
