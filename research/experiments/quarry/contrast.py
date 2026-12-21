exec((D/'bridge.py').read_text())
exec((D/'learn.py').read_text())
s=sub(s,' int depth=-1,choice=atoi(envs("PICK","0"));',' int depth=-1,choice=2; double value=0.;')
s=sub(s,'depth=d;best=score;','depth=d;best=score;value=s.F()/scal-.04*w.total;')
s=sub(s,'struct Critic {','''struct Critic {
 short ref[32][505];
 int option=atoi(envs("CONTRAST","0"));
 double rival=atof(envs("RIVAL",".35"));''')
s=sub(s,' void teach(const State&s,const WindowPenalty&w,int count,const short (*archive)[505],double scale){',''' void teach(const State&s,const WindowPenalty&w,int count,const short (*archive)[505],double scale,double alternative){''')
s=sub(s,'  eval[(count-1)&31]=s.F()-.04*w.total*scale;', '''  int slot=(count-1)&31;
  eval[slot]=alternative>-1e10&&option==1?alternative*scale:s.F()-.04*w.total*scale;
  if(option!=1)copy_n(s.p.data(),N,ref[slot]);
  if(option==2&&alternative>-1e10){
   const short*x=archive[count-1];
   for(int j=1;j<N;j++){
    int a=x[j-1],b=x[j],c=s.at(s.pos[a]+1);
    if(b==c||c<0)continue;
    for(int v:{b,c}){
     float &f=reward[a][v];
     f=clamp((last[a][v]+4>stamp?.95*f:0.)+(v==b?-rival:rival),-1.65,1.65);
     last[a][v]=stamp;
    }
   }
  }''')
s=s.replace('const short*r=archive[count-32+j];','const short*r=option==1?archive[count-32+j]:ref[j];')
s=sub(s,'critic.teach(s,w,net.n,net.p,scal);','')
s=sub(s,'   failed.depth=-1;failed.best=-1e30;', '''   double alternative=(net.n%2&&failed.depth>=0)?failed.value:-1.e30;
   critic.teach(s,w,net.n,net.p,scal,alternative);
   failed.depth=-1;failed.best=-1e30;''')
s=sub(s,'int mode=atoi(envs("FILM","0"));','int mode=4;')
s=sub(s,'envs("LEARN","1.4")','envs("LEARN",".55")')
