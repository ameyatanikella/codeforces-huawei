add(' void solve(State&s,double stop){',inc('marginal'))
add('  copy_n(s.p.data(),N,p[n]);int r=n+1;', '  begin(s);')
add('    for(int j=0;j<m;j++){\n     ++steps;', '''    Cell&entry=at(from.key);entry={from.key,prev+from.head,-1};''')
add('     choice[k][q]={(short)z,(short)arg};v[q]={z,to.head,val};to.head=q;', '''     if(used<Z){
      e[used]={val,-1e30,from.tokens*PIN[z]*INV_B,z,prev+from.head,to.head>=0?here+to.head:-1,-1,prev+arg,entry.last};
      entry.last=used++;
     }
''')
rep('   if(!q)break;\n   swap(u,v);swap(x,y);', '''   if(!q)break;
   cut[k+1]=used;prev=here;here=used;
   if(k+1==N)reverseDP();
   swap(u,v);swap(x,y);''')
