exec(open('stream.py').read())
rep('static constexpr int W=8192;', '''static constexpr int W=4096,H=32768;
 struct Option{U64 c;double d;float score;short u,j;int slot;};
 Option choices[W*64];
 int it[H],ind[H];
 double margin=atof(envs("MARGIN",".22")),slopeN=atof(envs("BINS","112"));
 int keep=atoi(envs("ALWAYS","1")),merge=atoi(envs("MERGE","1"));''')
rep('int n=1,last=-1,owner=0,which=0;double high=1e-9;', 'int n=1,last=-1,owner=0,which=0;double high=1e-9,low=-1;')
rep('   int num=0;visits+=n;epoch++;','''   int num=0;visits+=n;epoch++;
   int count[256]={};double prev=low,pass=low-margin;''')
cut('     int hh=(v>>32)*width>>32;', '   swap(x,y);n=num;', '''     float score=d-fee*g+dice[r.next()&2047]+(j==u+1?path:0.);
     if(c==tail&&keep)score=max(score,(float)low+.38f);
     if(score<pass&&n>width*.58&&c!=tail)continue;
     int hh=v>>(64-15);
     int i;
     if(it[hh]==epoch){
      i=ind[hh];auto&old=choices[i];
      if(merge&&!(old.c==c&&old.j==j)){
       if(merge==1&&old.score>score)continue;
       if(merge==2)i=num++;
       else count[old.slot]--;
      }else{
       if(old.d>=d)continue;
       count[old.slot]--;
      }
     }else i=num++;
     it[hh]=epoch;ind[hh]=i;
     int slot=clamp(84+int((score-prev)*slopeN),0,255);
     choices[i]={c,d,score,(short)a,(short)j,slot};count[slot]++;
    }
   }
   int cap=width,skip=255;
   while(skip>0&&cap>count[skip])cap-=count[skip--];
   if(num>=width)low=prev+(skip-84)/slopeN;
   else low=max(-2.5,prev-.2);
   n=0;
   for(int a=0;a<num&&n<width;a++){
    const Option&t=choices[a];
    if(t.slot<skip||(t.slot==skip&&--cap<0))continue;
    hist[k][n]={t.u,t.j};y[n++]={t.c,t.j,t.d};
   }
   int num2=n;
''')
rep('   int num2=n;\n   swap(x,y);n=num;', '   swap(x,y);')
rep('envs("SPAN","0")','envs("SPAN","17")')
