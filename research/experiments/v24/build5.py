exec(open('build3.py').read().rsplit("put('lab.cpp')",1)[0])
for a,b in [('NK","36','NK","48'),('SK","5','SK","4'),('REV","5','REV","4'),('BR","9','BR","14'),('X","1.95','X","2.3')]:s=s.replace(a,b)
rep(' int next[505][16];',' int next[505][16],prev[505][16];')
rep('  slot=(slot+1)&15;', '  for(int i=0;i<N;++i)prev[s.p[i]][slot]=s.at(i-1);\n  slot=(slot+1)&15;')
rep('static int invK,','static int repeatK,invK,')
pre(' invK=atoi',' repeatK=atoi(envs("REC","1"));')
rep('  int n=min(invK,nr[v]);int span=limit+n;', '''  int n=min(invK,nr[v]),extra=recent.count>=8?repeatK:0;
  int span=limit+n+2*extra;''')
rep('   else i=s.pos[invQ[v][z-limit]]+1;', '''   else if(z<limit+n)i=s.pos[invQ[v][z-limit]]+1;
   else{
    int q=(z-limit-n)%2,t0=r.range(recent.count);
    int h=q?recent.next[u][t0]:recent.prev[v][t0];
    if(h<0)continue;
    if(q)j=s.pos[h];else i=s.pos[h]+1;
   }''')
rep('   deltaBlock(s,h);\n   double rem=room+deltaF(s,h,1,price);','''   int L=h.a,C=h.b,D=h.c+1;
   int i1=L?s.p[L-1]:N,i2=s.p[C-1],i3=s.p[D-1],j1=s.p[L],j2=s.p[C],j3=D<N?s.p[D]:N;
   uint32_t A=junction[i1][j2]+junction[i2][j3]+junction[i3][j1],Z=junction[i1][j1]+junction[i2][j2]+junction[i3][j3];
   h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
   h.dC=(s.PO[D]-s.PO[C])*(s.PP[C]-s.PP[L])-(s.PP[D]-s.PP[C])*(s.PO[C]-s.PO[L]);
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;''')
rep('if(p==w.forbidden||rem<=pressure*p||!precedenceBlock(s,h))continue;', 'if(p==w.forbidden||room+deltaF(s,h,1,price)<=pressure*p||!precedenceBlock(s,h))continue;')
rep(' double low=', ' double low=') if False else None
rep('   if(d+coin+pressure*old<=0){','   if(d+coin+pressure*old<=0){')
put('lab.cpp')
