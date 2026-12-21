rep(' double fraction=0;', '''int countVisit=0,arcever=0,arcuniq=0,by[10]={},windowid=0;
 static uint64_t marks[1<<19];static int where[1<<19],ways[505][505],touches[505][505];
 auto record=[&](){
   ++countVisit;
   uint64_t key=s.cost*0x9e3779b97f4a7c15ull+s.Gi*0x7016dab5ac264831ull+s.Ei*0x6c62272e07bb0143ull;
   int slot=key>>45;
   if(marks[slot]==key){
    int g=countVisit-where[slot];
    for(int j=0;j<9;j++)by[j]+=g<=(2<<j);
   }
   marks[slot]=key;where[slot]=countVisit;
   for(int i=1;i<N;i++){
    int&x=ways[s.p[i-1]][s.p[i]];
    if(x!=countVisit-1){
     arcever++;if(x&&x>countVisit-16)by[9]++;
     if(touches[s.p[i-1]][s.p[i]]!=windowid)arcuniq++,touches[s.p[i-1]][s.p[i]]=windowid;
    }
    x=countVisit;
   }
 };
 int prevVol=0;
 double fraction=0;''')
rep('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   if(frac>=.1*windowid){
    fprintf(stderr,"VISIT %d %d %d %d",windowid,countVisit-prevVol,arcever,arcuniq);
    for(int &x:by)fprintf(stderr," %d",x),x=0;
    fprintf(stderr,"\\n");
    prevVol=countVisit;arcever=arcuniq=0;windowid++;
   }''')
rep('      ++accepted;if(!win.total)offerBest(s);','      ++accepted;record();if(!win.total)offerBest(s);')
rep('     accepted++;if(!win.total)offerBest(s);','     accepted++;record();if(!win.total)offerBest(s);')
rep('  accepted++;\n  if(!win.total','  accepted++;record();\n  if(!win.total')
