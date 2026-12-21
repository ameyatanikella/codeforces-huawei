s=sub(s,'static bool chainStep(','''struct Pending{
 int depth=-1,choice=atoi(envs("PICK","0"));
 double best=-1.e30;
 short order[505];
 void add(const State&s,const WindowPenalty&w,int d,double room){
  if(choice==2&&d==prevDepth)return;
  double score=room/scal-.17*w.total+.2*(prevDepth-d);
  if(choice==3)score=prevDepth-d;
  if(score<=best)return;
  depth=d;best=score;copy_n(s.p.data(),N,order);
 }
} failed;
static bool chainStep(''')
s=sub(s,' Move inv;inv.a=m.a;', ''' failed.add(s,w,depth,room);
 Move inv;inv.a=m.a;''')
s=sub(s,'  if(mode==2&&w.total){','''  if(mode==4){
   if(net.n%2&&failed.depth>=0)copy_n(failed.order,N,net.p[net.n-1]);
   failed.depth=-1;failed.best=-1e30;
  }
  if(mode==2&&w.total){''')
