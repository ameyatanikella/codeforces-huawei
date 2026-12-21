add('struct State{','''struct Contact{
 int x,y;uint32_t old;
 int o,p;
};
static uint32_t junction[505][505];
''')
rep('static uint32_t junction[505][505];\n\nstatic void fillQ','static void fillQ')
rep(' vector<int>p,pos;', ' vector<int>p,pos;vector<Contact>cut;')
rep('  PP.assign(N+1,0);','  PP.assign(N+1,0);cut.resize(N+1);')
rep('   PP[k+1]=PP[k]+PIN[p[k]];\n  }','''   PP[k+1]=PP[k]+PIN[p[k]];
  }
  for(int k=a;k<=c+1;k++){
   int x=k?p[k-1]:N,y=k==N?N:p[k];
   cut[k]={x,y,junction[x][y],int(PO[k]),int(PP[k])};
  }''')
rep(' if(shortlist)initQ(shortlist);',' if(shortlist){initQ(shortlist);s.rebuild(0,N-1);}')
cut('   int i1=L?s.p[L-1]:N,','   // Concavity bounds', '''   auto &a=s.cut[L],&b=s.cut[C],&dc1=s.cut[D];
   int i1=a.x,i2=b.x,i3=dc1.x,j1=a.y,j2=b.y,j3=dc1.y;
   uint32_t A=junction[i1][j2]+junction[i2][j3]+junction[i3][j1],Z=a.old+b.old+dc1.old;
   h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
   h.dC=ll(dc1.o-b.o)*(b.p-a.p)-ll(dc1.p-b.p)*(b.o-a.o);
''')
cut(' int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[c-1],A=s.p[a]', ' return true;\n}', ''' auto &v0=s.cut[a],&v1=s.cut[b],&v2=s.cut[c];
 uint32_t g=junction[v0.x][v1.y]+junction[v1.x][v2.y]+junction[v2.x][v0.y],h=v0.old+v1.old+v2.old;
 m.dGi=int(g&524287)-int(h&524287);
 m.dEi=int(g>>19)-int(h>>19);
 m.dC=ll(v2.o-v1.o)*(v1.p-v0.p)-ll(v2.p-v1.p)*(v1.o-v0.o);
''')
# Initialize before the first seed enters the incumbent. Later annealing restores can use it.
add(' int M=(int)readInt();',' for(int i=0;i<N;i++)for(int j=0;j<N;j++)junction[i][j]=(sr(i,j)&131071)+((sr(i,j)>>17)<<19);')
