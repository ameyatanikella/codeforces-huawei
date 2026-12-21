exec(open('dual.py').read())
add(' void scan(State&s,RNG&rng',inc('potential')+'''
 int target[505],finish;FILE*outp;int misses=0,parts=0,covered=0;int offer=0;
''')
add('  for(int k=0;k<m&&n;k++){','  int teacher=0;unsigned hash=0;RNG drng(rng.next());int match=0;')
add('    while(choices){','''    if(j==teacher&&k<=finish){
     int i=target[k];if(!choices.has(i))misses++;choices.mark(i);
    }''')
add('   for(int j=0;j<n;j++){\n    auto &c=pool[j];','''   if(k>=finish)return;
   int i=target[k],where=0;hash^=key[i];
   while(where<num&&(pool[where].code!=hash||pool[where].job!=i))where++;
   if(where==num)return;
   match+=i!=k;
   if(match&&num>4){
    parts++;covered+=where<n;
    int meta[4]={k,i,17,where};fwrite(meta,4,4,outp);
    Row a=proj(x[pool[where].src],pool[where],m,k+1);fwrite(&a,sizeof(a),1,outp);
    for(int j=0;j<16;j++){
     int b=drng.range(j<12?max(1,n):num);if(b==where)b=(where+1)%num;
     auto&h=pool[b];Row v=proj(x[h.src],h,m,k+1);fwrite(&v,sizeof(v),1,outp);
    }
   }
   if(where>=n)swap(pool[where],pool[n-1]),where=n-1;
   teacher=where;''')
cut(' if(argc>1){',' vector<pair<string,vector<int>>>seeds;', ''' if(argc>1){
  FILE*f=fopen(argv[1],"r");if(!f)return 2;
  static Band w;w.outp=fopen(argv[2],"wb");
  initQ(12);
  for(double&d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=-log(-log(u));}
  int l,h,v,k;double g;
  while(fscanf(f," WIN %d %d %d %d %lf",&l,&h,&v,&k,&g)==5){
   vector<int>a(N),b(N);
   for(int&z:a)if(fscanf(f,"%d",&z)!=1)return 3;
   for(int&z:b)if(fscanf(f,"%d",&z)!=1)return 3;
   if(!validOrder(a)||!validOrder(b)||scoreF(a)>=scoreF(b))return 4;
   State s;s.init(a);edgePrices(s.invQG);w.finish=k;
   for(int j=l;j<h;j++)w.target[v?h-1-j:j-l]=v?h-1-s.pos[b[j]]:s.pos[b[j]]-l;
   w.scan(s,rng,l,h,v,1e6);
  }
  fclose(f);fclose(w.outp);
  printf("%d %d %d\\n",w.misses,w.parts,w.covered);
  return 0;
 }
''')
