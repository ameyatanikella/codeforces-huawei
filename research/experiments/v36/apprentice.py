exec(open("mentor.py").read())
add(" void mentor(const State&s,RNG&rng){",inc("lessons"))
add('  load(s);int steps=atoi', '''  lessons=fopen(getenv("LEARNFILE"),"wb");if(!lessons)abort();''')
rep('   for(int j:ready)if(sequence(s,ref[j],l,r,rev))ref[j].fit++;','''   for(int j:ready)if(sequence(s,ref[j],l,r,rev)){
    auto&e=ref[j];e.fit++;
    if(e.trial>=4)continue;
    active=&e;e.trial++;trace++;
    RNG gen(17412+779*trace);State w=s;
    scan(w,gen,l,r,rev,1.e6);
   }''')
add('  for(auto&e:ref)printf','''  fclose(lessons);''')
rep('  int m=units;\n  Line*x=front,*y=after;', '''  int m=units;int target=0;bool delivered=true;int startAt=0,finishAt=m;
  while(startAt<m&&active->ids[startAt]==startAt)startAt++;
  while(finishAt>startAt&&active->ids[finishAt-1]==finishAt-1)--finishAt;
  if(startAt==finishAt)abort();
  check.init();
  Line*x=front,*y=after;''')
rep('t.rank=0;', 't.rank=0;') if s.count('t.rank=0;')==1 else None
rep('   int num=0;generation++;int counts[256]={};double floor=low-margin;', '''   int num=0;generation++;int counts[256]={};double floor=low-margin;
   int aim=-1;bool below=false;''')
rep('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     bool guide=j==target&&i==active->ids[k];
     if(fit<floor&&n>width/2&&h!=0){
      if(!guide)continue;
      below=true;
     }''')
rep('      if(d<=pool[e].raw)continue;', '''      if(guide)aim=e;
      if(d<=pool[e].raw)continue;''')
rep('     int bin=clamp(84+int(clamp((fit-low)*bins,-300.,300.)),0,255);', '''     if(guide)aim=e;
     int bin=clamp(84+int(clamp((fit-low)*bins,-300.,300.)),0,255);''')
add('   int cap=width,minbin=255;', '''   if(aim<0){fprintf(stderr,"NO TEACHER %d %d %d %d %d\\n",m,k,active->ids[k],n,target);abort();}
   int rank0=0;
   for(int j=0;j<num;j++)rank0+=cutbin[j]>cutbin[aim]||(cutbin[j]==cutbin[aim]&&j<aim);
   if(k>=startAt&&k+1<finishAt){
    compare(x,m,k,num,aim,l,r,rev,rank0,delivered);
   }
   if(k+1==finishAt){active->won+=delivered;return;}
   delivered&=rank0<width&&!below;
''')
rep('   n=0;\n   for(int a=0;a<num&&n<width;a++){','''   n=0;target=-1;
   for(int a=0;a<=num&&n<width;a++){
    if(a==num&&target>=0)break;
    int index=a==num?aim:a;
    if(a<num&&n==width-1&&target<0&&a!=aim)continue;''')
rep('    int b=cutbin[a];if(b<minbin||(b==minbin&&--cap<0))continue;','''    int b=cutbin[index];if(a!=num&&(b<minbin||(b==minbin&&--cap<0)))continue;
    if(index==aim)target=n;''')
rep('    int j=n++;auto&c=pool[a];int i=c.job;auto&z=job[i];auto&t=y[j];t=x[c.src];','''    int j=n++;auto&c=pool[index];int i=c.job;auto&z=job[i];auto&t=y[j];t=x[c.src];
    check.advance(k,j,c.src,addinfo(t,i,l,r,rev));''')
rep('   swap(x,y);\n  }\n  calls++;','   if(target<0)abort();swap(x,y);\n  }\n  calls++;')
