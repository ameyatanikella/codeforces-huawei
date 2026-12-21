exec(open("slim.py").read())
add("static inline bool quick",'''struct Observer {
 int cat=0,u=-1,v=-1,g=0,e=0,y=0,b=0,r=0,j=0;
 void observe(const State&s,int who,int to,int len,int pos,int place,int how,bool dir,bool recentLink){
  u=who;v=to;
  cat=recentLink?3:((how>>16)?(dir==bool(how>>17)?1:2):0);
  g=min(10,len);e=min(7,abs(pos-place)/12);y=trust[u]/4;
  b=min(6,max(0,2+int((BESTV[u]-(sv(u,s.at(pos+1))*s.invQG-.002*rv(u,s.at(pos+1))))*1500.)));
  r=0;
  while(r<min(13,PREFN[u])&&(PREF[24*u+r]&65535)!=v)++r;
  if(r>=PREFN[u])r=14;
  j=(pos<place)*2+dir;
 }
};
static Observer ob;
static int lifedata[4][10][32][6];
static void counter(const Observer&o,int t,int status){
 int opt[]={0,o.cat,o.g,o.e,o.y,o.b,o.r,o.j};
 for(int i=0;i<8;++i)lifedata[t][i][opt[i]][status]++;
}''')
rep(' int z=side?y+gap:x+1-gap;', ''' ob.observe(s,u,v,gap,x,y,e,side,((r>>48)&3)==0&&recent.count>=4);
 int z=side?y+gap:x+1-gap;''')
add(' for(;;iters++){',''' Observer happ[8200];int alive=0,step=0;
 static int had[505];
 auto note=[&](int a){if(ob.u>=0)counter(ob,step,a);};
 auto join=[&](){
  if(ob.u<0)return;
  note(2);if(s.at(s.pos[ob.u]+1)==ob.v)note(3),happ[alive++]=ob;
 };
 auto finish=[&](){
  for(int i=alive-1;i>=0;i--){auto o=happ[i];
   if(s.at(s.pos[o.u]+1)==o.v){
    counter(o,step,4);
    if(had[o.u]!=o.v)counter(o,step,5),had[o.u]=o.v;
   }
  }
  alive=0;for(int i=0;i<N;i++)had[s.p[i]]=s.at(i+1);
 };''')
rep('  extension=recovery/invT;','  if(!(iters&8191)){finish();step=min(3,(int)(4*fraction));}ob.u=-1;\n  extension=recovery/invT;')
rep('   }else if(!quick(s,rng,m))continue;', '   }else if(!quick(s,rng,m))continue;else note(0);')
rep('     prevDepth=fraction>=origin?layers:0;','     note(1);prevDepth=fraction>=origin?layers:0;')
rep('      hit++;++accepted;', '      join();hit++;++accepted;')
rep('     accepted++;if(!win.total)offerBest(s);','     join();accepted++;if(!win.total)offerBest(s);')
rep('  accepted++;\n  if(!win.total','  join();accepted++;\n  if(!win.total')
add(' BADN=0;\n}', ''' if(mainPass&&shortlist)for(int t=0;t<4;t++)for(int i=0;i<8;i++)for(int j=0;j<32;j++){
  int*l=lifedata[t][i][j];if(l[0])fprintf(stderr,"OBS %d %d %d %d %d %d %d %d %d\\n",t,i,j,l[0],l[1],l[2],l[3],l[4],l[5]);
 }''')
