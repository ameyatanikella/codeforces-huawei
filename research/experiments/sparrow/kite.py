from swift import *
def kite(z):
 z=z.replace('static int oldP=2,GAP=6,coalP=3;', '''static int oldP=2,GAP=6,coalP=3,kmask;
static int prevkite[505][16];''')
 z=z.replace('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;','''  int id=(a>>56)*recent.count>>8;
  v=recent.next[u][id];
  if((kmask&2)&&(v<0||s.at(i)==v)){
   id=recent.alternative(u,id,(a>>4)&255);v=recent.next[u][id];
  }
  if(v<0)return false;''')
 z=z.replace(' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;', ''' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 int ref=-1;''')
 z=z.replace('  e=v;\n }\n int j=s.pos[v];if(i==j','''  ref=id;e=v;
  if(kmask&256&&a&128){
   int prev=prevkite[u][id];if(prev>=0&&s.pos[prev]+1!=s.pos[u]){
    v=u;u=prev;i=s.pos[u]+1;e=v;
   }
  }
 }
 int j=s.pos[v];if(i==j''')
 z=z.replace(' int k=side?min(mx,j+gap):max(mn,i-gap);',''' if(ref>=0&&(kmask&8)){
  gap=1;
  if(side){while(j+gap<N&&recent.next[s.p[j+gap-1]][ref]==s.p[j+gap])++gap;}
  else{while(i>gap&&recent.next[s.p[i-gap-1]][ref]==s.p[i-gap])++gap;}
 }
 int k=side?min(mx,j+gap):max(mn,i-gap);
 if(ref>=0&&(kmask&128)){
  int f=y==N?-1:recent.next[y][ref],t=x==N?-1:prevkite[x][ref];
  if(f>=0&&mn<=s.pos[f]&&s.pos[f]<=mx)k=s.pos[f];
  else if(t>=0&&mn<=s.pos[t]+1&&s.pos[t]+1<=mx)k=s.pos[t]+1;
 }''')
 z=z.replace(' const int mode=1,width=4,bias=6;', ''' kmask=atoi(envs("MODE","0"));
 int mode=kmask&1?0:1,width=4,bias=6;''')
 z=z.replace('const int chance=8, GRate=256;', 'int chance=8,GRate=kmask&1?1024:256;')
 z=z.replace('   double frac=(t-start)*invDur;fraction=frac;','''   double frac=(t-start)*invDur;fraction=frac;
   if(kmask&4)oldP=frac<.20?3:frac<.48?5:6;
   if(kmask&16)activeP=frac<.16?4:9;
   if(kmask&32)chance=frac<.42?10:13;
   if(kmask&64)chance=frac<.35?7:3;
   if(kmask&512)oldP=frac<.30?5:7;
   if(kmask&1024)oldP=frac<.30?2:3;''')
 z=z.replace('pairCuts(s,u);pairCuts(s,(u+1)%N);','if(mode){pairCuts(s,u);pairCuts(s,(u+1)%N);}')
 z=z.replace('chronicle.index();','chronicle.index();if(kmask&384)memcpy(prevkite,chronicle.parent,sizeof(prevkite));')
 assert z.count('kmask')>14
 return z
if __name__=='__main__':(b/'kite.cpp').write_text(kite(swift(rook())))
