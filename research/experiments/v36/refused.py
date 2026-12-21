exec(open("fabric.py").read())
add('static bool chainStep(State&s', '''struct Refused{
 int16_t copy[3][7180][505];int need=0,t=0;
 void wake(const State&s,int j){
  if(j>=7180)return;
  for(int a=0;a<3;a++)copy_n(s.p.data(),N,copy[a][j]);
  need=7;t=j;
 }
 void sample(const State&s,int h){copy_n(s.p.data(),N,copy[h][t]);need&=~(1<<h);}
} refused;''')
rep('  copy_n(s.p.data(),N,p[n++]);','  refused.wake(s,n);copy_n(s.p.data(),N,p[n++]);')
rep(' turn(s,w,m,v);room-=v*pressure;', ''' turn(s,w,m,v);room-=v*pressure;
 if(refused.need){
  if(refused.need&1)refused.sample(s,0);
  if((refused.need&2)&&depth<prevDepth)refused.sample(s,1);
 }''')
rep(' turn(s,w,inv,-v);return false;', ''' if(refused.need&4)refused.sample(s,2);
 turn(s,w,inv,-v);return false;''')
rep('     fwrite(&net.n,4,1,h);fwrite(net.p,sizeof(net.p[0]),net.n+1,h);fclose(h);','''     if(net.n>=7180)abort();
     fwrite(&net.n,4,1,h);fwrite(net.p,sizeof(net.p[0]),net.n+1,h);
     for(int i=0;i<3;i++)fwrite(refused.copy[i],sizeof(net.p[0]),net.n,h);
     fclose(h);''')
rep('if(fread(net.p,sizeof(net.p[0]),m+1,f)!=(unsigned)m+1)return 4;fclose(f);','''if(fread(net.p,sizeof(net.p[0]),m+1,f)!=(unsigned)m+1||m>=7180)return 4;
  for(int i=0;i<3;i++)if(fread(refused.copy[i],sizeof(net.p[0]),m,f)!=(unsigned)m)return 5;
  fclose(f);''')
cut('  for(int j=first;j<to;j++)if(int(net.size','  double t=elapsed();','''  int mask=atoi(envs("SET","1"));int keep=0;
  if(mask&1)for(int j=first;j<to;j++)if(int(net.size*(j-first+1.)/(to-first))!=int(net.size*double(j-first)/(to-first))){
   if(n!=j)copy_n(net.p[j],N,net.p[n]);n++;
  }
  for(int h=0;h<3;h++)if(mask&(2<<h))for(int j=first;j<to;j++)if(int(net.size*(j-first+1.)/(to-first))!=int(net.size*double(j-first)/(to-first))){
   copy_n(refused.copy[h][j],N,net.p[n++]);keep++;
  }
  if(keep<0)return 9;
''')
