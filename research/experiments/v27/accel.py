def accelerate():
 rep('  if(total)for(int k=was?a:0;k<N;++k)prefix[k+1]=prefix[k]+D[k];','''  // Only the changed interval requires a serial prefix calculation.
  // Every later prefix differs from its old value by exactly diff.
  if(total){
   for(int k=was?a:0;k<=(was?c:N-1);++k)prefix[k+1]=prefix[k]+D[k];
   if(was&&diff)for(int k=c+2;k<=N;k++)prefix[k]+=diff;
  }''')
 rep(' int total=0,prefix[505]={',' bool freeAll=false;\n int total=0,prefix[505]={')
 rep('  const int a=m.a,b=m.b,c=m.c;\n  if(m.type==2){','  if(freeAll)return 0;\n  const int a=m.a,b=m.b,c=m.c;\n  if(m.type==2){')
 rep('  const int was=total;', '  if(freeAll)return;\n  const int was=total;')
 rep('  win.init(s);','''  win.init(s);
  win.freeAll=true;
  for(int u=0;u<N;u++)if(lo[u]||hi[u]!=N-1)win.freeAll=false;''')
 rep('if((iters&65535)==0)win.adjust(s);','if(!win.freeAll&&(iters&65535)==0)win.adjust(s);')
 rep(' rotate(s.p.begin()+m.a,s.p.begin()+m.b,s.p.begin()+m.c+1);',''' int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];
 if(x<y){
  memcpy(t,p,4*x);memmove(p,p+x,4*y);memcpy(p+y,t,4*x);
 }else{
  memcpy(t,p+x,4*y);memmove(p+y,p,4*x);memcpy(p,t,4*y);
 }'''.replace('4*x','sizeof(int)*x').replace('4*y','sizeof(int)*y'))
 rep('     return q-sv(x,y)*s.invQG+.002*rv(x,y);','''     uint32_t e=junction[x][y];
     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);''')
 rep('  double z=sv(x,y)*s.invQG-.002*rv(x,y);\n  if(z<low)','''  uint32_t e=junction[x][y];
  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);
  if(z<low)''')
