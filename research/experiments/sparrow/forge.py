from swift import *
def forge(z):
 z=z.replace('static bool retried;', (d/'forge.inc').read_text()+'\nstatic bool retried;')
 z=z.replace('const double curve=0.11','forge.start();\n const double curve=0.11')
 z=z.replace(' turn(s,w,m,v);room-=v*pressure;',' if(forge.mode&248)forge.before(s,m,depth);\n turn(s,w,m,v);room-=v*pressure;')
 z=z.replace(' for(int k:cuts)if(k&&k<N){',''' int spare=-1;double reserve=1e5;
 auto consider=[&](int k){
  if(k<=0||k>=N||k==g||k==spare)return;''')
 z=z.replace('  if(z<low)g=k,low=z;\n }\n\n if(g>0){','''  if(forge.mode&256)z+=.25*scal*(trust[x]*.0625-.5);
  if(z<low){reserve=low;spare=g;g=k;low=z;}
  else if(z<reserve){spare=k;reserve=z;}
 };
 for(int k:cuts)consider(k);
 if((forge.mode&32)&&depth<prevDepth){
  for(int i=depth+1;i<=prevDepth;i++)for(int j=0;j<3;j++){
   int u=forge.old[i][j];
   if(u<N&&s.at(s.pos[u]+1)==forge.newTail[i][j])consider(s.pos[u]+1);
  }
 }
 if((forge.mode&128)&&spare>0&&reserve<-.12*scal&&(forge.seq&3)==0)swap(g,spare),swap(low,reserve);
 if(g>0){''')
 z=z.replace('    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});\n    gain+=min(ceiling,weightR*opt);', '''    double w1=weak(xi,yj),w2=weak(xj,yk),w3=weak(xk,yi);
    double opt=max({w1,w2,w3});
    double credit0=weightR*opt;
    if(forge.mode&1){
     double extra=w1+w2+w3-opt-min({w1,w2,w3});
     if(spare>0&&spare!=i&&spare!=j&&spare!=k)extra=max(extra,-reserve);
     credit0+=forge.rate*max(0.,extra-.035*scal);
    }
    gain+=min(ceiling,credit0);
    if((forge.mode&16)&&(forge.earlier(xi,yj,depth)||forge.earlier(xj,yk,depth)||forge.earlier(xk,yi,depth)))gain-=forge.loose*scal;
    if(forge.mode&64){
     int local=0;for(int left:cuts)if(left!=g&&(i==left||j==left||k==left))local++;
     gain-=forge.loose*.55*scal*local;
    }''')
 z=z.replace('   room-=v*pressure;', '   room-=v*pressure;')
 z=z.replace('    int x=s.p[L],y=s.p[D-1];','    int x=s.p[L],y=s.p[D-1];')
 z=z.replace(' layers=7;recovery=2.18;', ''' if(forge.mode&512){limitR=.69;pruneR=.82;}
 if(forge.mode&1024){limitR=.36;pruneR=.59;}
 layers=forge.mode&4096?12:7;recovery=forge.mode&2048?2.92:2.18;''')
 z=z.replace('     double opt=max({loss(m.a-1,m.b),loss(m.c,m.a),loss(m.b-1,m.c+1)});','''     double x=loss(m.a-1,m.b),y=loss(m.c,m.a),z=loss(m.b-1,m.c+1);
     double opt=max({x,y,z});
     if(forge.mode&8192)opt+=.55*max(0.,x+y+z-opt-min({x,y,z}));''')
 assert 'double credit0' in z and 'for(int k:cuts)consider' in z
 return z
if __name__=='__main__':(b/'forge.cpp').write_text(forge(swift(rook())))
