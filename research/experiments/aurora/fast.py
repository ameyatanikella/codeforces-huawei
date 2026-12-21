# Move early aborts ahead of full window scans, leave all admissible
# accepted moves intact, and skip events that cannot improve the bound.
change('   int p=w.delta(s,h,d,no);','''   int p=w.delta(s,h,d,[&](int z){return rem<=pressure*z+bound;});''')
change('  int diff=-old;\n  if(!run', '''  int diff=-old;
  if(HIK[a]+c-b+1>8||LOK[b]+b-a>8)return forbidden;
  if(!run''')
change('   int a=min(i,j),b=max(i,j);\n   int xi', '''   int a=min(i,j),b=max(i,j);
   int xi''')
change('    int xk=k?s.p[k-1]:N,yk=k<N?s.p[k]:N;', '''    if(!w.freeAll&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8))continue;
    int xk=k?s.p[k-1]:N,yk=k<N?s.p[k]:N;''')
# Compute prefix and accumulated cost during the sole route traversal.
change(' ll o=s.PO[m.a],r=s.PP[m.a];',''' int start=was?w.prefix[m.a]:0;
 ll o=s.PO[m.a],r=s.PP[m.a];''')
change('  w.D[k]=b*max(0,max(l,h));','''  w.D[k]=b*max(0,max(l,h));
  w.prefix[k+1]=start+=w.D[k];''')
change('  int start=w.prefix[m.a];\n  for(int k=m.a;k<=m.c;k++)w.prefix[k+1]=start+=w.D[k];','')
change(' int trial=0;', ' int trial=0;') if False else None
