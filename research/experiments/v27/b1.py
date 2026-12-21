exec(open('core.py').read())
pre('static int nextK,stepK;', 'static int look,third,ways;')
pre(' const double lose=2.4;', ''' look=atoi(envs("K","3"));third=atoi(envs("R","2"));ways=atoi(envs("W","1"));''')
cut('  int trials=span?nextK:0;', '    int i=g,j=g;', '''  // After fixing i -> j, the last two arcs are y -> d and o -> x.
  // Request either of them from the learned predecessor/successor sets.
  int trials=span?(ways==3?nextK+4*look*third:2*span+4*look*third):0;
  for(int t=0;t<trials;t++){
   Move h;
   {
    int m0=t-(ways==3?nextK:2*span);
    int z=m0<0?(t>>1)%span:(m0>>1)%(2*look);
    if(limit==n||m0>=0)z=z/2+(z%2?limit:0);
    if(z>=span)continue;
''')
rep('    if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);','''    if(m0>=0){
     int r=m0/(4*look);
     if(!side){
      if(j==0||r>=PREFN[s.p[j-1]])continue;
      k=s.pos[PREF[24*s.p[j-1]+r]&65535];
     }else{
      if(i==N||r>=nr[s.p[i]])continue;
      k=s.pos[invQ[s.p[i]][r]]+1;
     }
     if(i>j?(k<=a||k>=b):(a<=k&&k<=b))continue;
    }
    else if(i>j)k=side?min(b-1,a+len):max(a+1,b-len);''')
put("lab.cpp")
