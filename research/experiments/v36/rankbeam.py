exec(open("dual.py").read())
q=',\n'.join('{'+Path('path%d.txt'%i).read_text().strip()+'}'for i in range(4))
add(' void scan(State&s,RNG&rng',inc('potential')+'''
 int model=atoi(envs("MODEL","2"));
 double mix=atof(envs("MIX",".72")),sieve=atof(envs("SIEVE","2.2"));
 static constexpr double scoreP[4][30]={'''+q+'''};
''')
add('   n=min(num,width);\n   if(num>n)nth_element(pool,pool+n,pool+num);','''   if(k+1<m&&num>width&&mix>0){
    int redo=min(num,max(width,int(sieve*width)));
    if(redo<num)nth_element(pool,pool+redo,pool+num);
    num=redo;
    for(int j=0;j<num;j++){
     auto&c=pool[j];auto&t=x[c.src];double score=0;
     if(model==2){
      Mask a=t.rem;a.del(c.job);int h=a.first();
      double r=clamp(value[c.job][h]/unit,-4.,5.);
      score=-.187*c.groups+.089*min(5,k+1-h)-.113*min(5,(a&prefix(k+1)).count())+.195*r+.161*a.has(c.job+1)-.0108*abs(c.job-k)+.121*(c.job==t.last+1);
     }else{
      auto z=proj(t,c,m,k+1);auto&coef=scoreP[model];
      for(int l=1;l<30;l++)score+=coef[l]*z.z[l];
      score/=coef[0];
     }
     c.f+=mix*(unit*score+ev*c.groups);
    }
   }''')
