# Additional counters in the diagnostic copy only. Scored candidates preserve solve verbatim.
from pathlib import Path
D=Path(__file__).parent
s=(D/'capture.cpp').read_text()
s=s.replace("double best=1e-12;int end=-1,idx=-1;", """double best=1e-12;int end=-1,idx=-1;
  long long reached=0,distinct=0,edges=0,overflow=0;int layers=0;
  double t0=elapsed();""")
s=s.replace('if(q>=K)continue;', 'if(q>=K){++overflow;continue;}')
s=s.replace('if(!q)break;\n   swap(u,v);swap(x,y);','''if(!q)break;
   ++layers;distinct+=y->count;edges+=q;for(int i=1;i<=y->count;++i)reached+=y->cells[i].head>=0;
   swap(u,v);swap(x,y);''')
s=s.replace('  if(end<0)return;\n  auto ans=s.p;', '''  fprintf(stderr,"stats %.3f %.3f %.3f %.3f %.5f %lld %.3f\\n",1.*layers/N,1.*distinct/(layers*r+1),1.*reached/(distinct+1),1.*edges/(reached+1),elapsed()-t0,overflow,1.*end/N);
  if(end<0)return;
  auto ans=s.p;''')
assert 'stats ' in s
(D/'audit.cpp').write_text(s)
