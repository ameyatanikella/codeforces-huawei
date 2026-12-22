"""Store episodes of directed connections and reconstruct historical
blocks at the matching event time, independently for each moved job."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 a=(d/'spindle.inc').read_text()
 a=a.replace('LIVE','''int mode=0;
 ll checks=0,selects=0,blocks=0,cuts=0,hits=0;
 short past[256][2][505];'''if live else f'static constexpr int mode={m};')
 a=a.replace('RECORD','''if(mode&32768)for(int q=0;q<2;q++)past[t%256][q^int(mirrored)][u]=s.at(i+(q?-1:1));'''if live else '')
 a=a.replace('AUDIT','''if(mode&32768)for(int j=0;j<5;j++){
   int u=(193*j+t)%N;
   for(int q=0;q<2;q++){
    auto &v=at(u,q);
    for(auto &h:v.s)if(h.a){
     int i=(h.a+h.b)>>1;if(t-i>=256)continue;
     if(v.on(i)!=past[i%256][q^int(mirrored)][u])abort();
     ++checks;
    }
   }
  }'''if live else '')
 a=a.replace('LENGTH','''++selects;blocks+=k;
  if((mode&32768)&&t-when<256&&!(selects&127)){
   for(int h=1;h<k;h++)if(past[when%256][int(back)^int(mirrored)][s.p[i+d*(h-1)]]!=s.p[i+d*h])abort();
   ++checks;
  }'''if live else '')
 sub('struct LinkHistory{',a+'\nstruct LinkHistory{')
 if live:
  sub(' propagateWindows();',' propagateWindows();spindle.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"spindle %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,spindle.checks,spindle.selects,spindle.blocks,spindle.cuts,spindle.hits);
 purse.reset();closeWindows();''')
 sub(' if(mainPass&&shortlist&&!(iters&16383))flow.observe(s,frac);',''' if(mainPass&&shortlist&&!(iters&16383))flow.observe(s,frac);
   if((spindle.mode&7)&&soft&&!(iters&(spindle.mode&16?511:spindle.mode&32?8191:2047)))spindle.take(s);''')
 sub(' int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];',' int when=0,id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];')
 sub('''  if(v<0||s.at(x+1)==v){
   id=recent.alternative(u,id,(r>>4)&255);v=recent.next[u][id];
   if(v<0)return false;
  }''','''  int cur=s.at(x+1);
  if(v<0||cur==v){id=recent.alternative(u,id,(r>>4)&255);v=recent.next[u][id];}
  if((spindle.mode&1)&&(v<0||cur==v||(!(spindle.mode&8)&&(!(spindle.mode&1024)||spindle.r.range(2))))){
   auto h=spindle.pick(u,cur);if(h.a)v=h.v,when=h.b;
  }
  if(v<0)return false;''')
 sub('  int ref=id;\n  gap=1;','''  int ref=id;
  if(when)gap=spindle.len(s,side?y:x,!side,when);
  else{
  gap=1;''')
 sub('while(x>=gap&&recent.next[s.p[x-gap]][ref]==s.p[x+1-gap])++gap;','while(x>=gap&&recent.next[s.p[x-gap]][ref]==s.p[x+1-gap])++gap;\n  }')
 sub('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  v=recent.next[u][(a>>56)*recent.count>>8];
  if(spindle.mode&2){
   int cur=s.at(i);
   if(v<0||cur==v||(!(spindle.mode&8)&&(!(spindle.mode&1024)||spindle.r.range(2)))){
    auto h=spindle.pick(u,cur);if(h.a)v=h.v;
   }
  }
  if(v<0)return false;''')
 sub('  if(++slot>=recent.count)slot=0;', '''  if(++slot>=recent.count)slot=0;
  if(spindle.mode&4){
   auto&sp=spindle;
   auto x=sp.pick(u,v),y=sp.at(v,1).choose(u,0,0);
   int j=x.a?s.pos[x.v]:-1,i=y.a?s.pos[y.v]+1:-1;
   int before=m;
   if(j>=0&&j+1!=g){
    if(!(sp.mode&512))send(g,j,j+sp.len(s,j,false,x.b));
    int p=sp.at(v,1).on(x.b);
    if(p>=0&&p!=u)send(g,j,s.pos[p]+1);
   }
   if(i>0&&i!=g+1){
    if(!(sp.mode&512))send(i,g,i-sp.len(s,i-1,true,y.b));
    int q=sp.at(u).on(y.b);
    if(q>=0&&q!=v&&!(q==x.v&&sp.at(v,1).on(x.b)==y.v))send(i,g,s.pos[q]);
   }
   WATCH
  }'''.replace('WATCH','''sp.cuts+=m-before;
   if((sp.mode&32768)&&!(sp.cuts&63))for(int k=before;k<m;k++){
    auto e=dest[k];int l=min({e.i,e.j,e.k}),h=max({e.i,e.j,e.k}),p=e.i+e.j+e.k-l-h;
    if(l<0||l>=p||p>=h||h>N||e.i<=0||e.j>=N)abort();
    auto w=s.p;rotate(w.begin()+l,w.begin()+p,w.begin()+h);
    int pos[505];for(int t=0;t<N;t++)pos[w[t]]=t;
    if(pos[s.p[e.i-1]]+1!=pos[s.p[e.j]])abort();
    ++sp.checks;
   }''' if live else ''))
 if live:
  sub('    reply.write(reply.record(s,h,g));','    spindle.hits+=(t<0);reply.write(reply.record(s,h,g));')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 save('spindle',safe(make(dunlin())))
