from pathlib import Path
import sys
s=Path('base.cpp').read_text()
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
F=set(sys.argv[2].split(',')) if len(sys.argv)>2 else {'screen','reply','dead','memo','tide','sr'}
if 'screen' in F:
    R(' uint32_t link[512]={};\n',' uint32_t link[512]={};int lw[512]={};\n')
    R('static uint32_t junction[505][505];\n','static uint32_t junction[505][505];\nalignas(32) static int16_t dues[505][512];static float dueUnit;\n')
    R('link[u]=k+1<N?junction[u][p[k+1]]:0;','int v=k+1<N?p[k+1]:N;link[u]=v<N?junction[u][v]:0;lw[u]=dues[u][v];')
    R('} relief;\n','''} relief;
// One 16-bit entry per arc holds its value less the smoothed charge, so the
// screen in chainStep reads half a megabyte instead of several larger tables.
static void fillDues(State&s){
 const double es=29000/(s.invQG*100+.002);dueUnit=1/es;
 const float sf=.001*s.invQG*es,rf=2e-6*es,st=relief.strength,li=relief.limit*es;
 for(int i=0;i<N;i++){
  const float a=st?relief.rf[i]*es:0;float b[512];for(int j=0;j<N;j++)b[j]=st?a+relief.bf[j]*float(es):0;
  const uint32_t*q=junction[i];int16_t*o=dues[i];
  for(int j=0;j<N;j++){float v=int(q[j]&524287)*sf-int(q[j]>>19)*rf,z=b[j]-v;z=z>0?z:0;z=z<li?z:li;o[j]=short(int(v+st*z+4e4f+.5f)-40000);}
  o[N]=0;
 }
 fill_n(dues[N],512,0);
 s.rebuild(0,N-1);
}
''')
    a=s.index('  const VI M=(VI){}+524287;\n');b=s.index('  for(int t=0;t<ns;t+=8){\n   for(unsigned f=pass[t>>3];f;f&=f-1){',a)
    s=s[:a]+'''  const float sf=dueUnit,cf=price*INV_B,pf=pressure,rm=room;
  const int*lk=s.lw;const int16_t*jn=dues[0];
  auto cvt=[](VI x)AL{return __builtin_convertvector(x,VF);};
  auto ahead=[&](VI q)AL{VI x=gather4(P,q-(q>0?(VI){}+1:(VI){}));return q==0?(VI){}+N:x;};
  auto behind=[&](VI q)AL{VI x=gather4(P,q+(q==N));return q==N?(VI){}+N:x;};
  alignas(32) static float score[136];static unsigned char pass[17];
  const float low=float(bound)-MARGIN;
  for(int t=0;t<ns;t+=8){
   const VI I=*(VI*)(ci+t),J=*(VI*)(cj+t),K=*(VI*)(ck+t),lo2=I<J?I:J,hi2=I+J-lo2,L=lo2<K?lo2:K,D=hi2>K?hi2:K,C=I+J+K-L-D;
   VI ok=(K!=lo2)&(K!=hi2)&~((L==m.a)&(D==m.c+1)&(C==cuts[1]));
   if(!w.freeAll)ok&=(gather2(w.HIK,L)+D-C<=8)&(gather2(w.LOK,C)+C-L<=8);
   if(!lanes(ok)){pass[t>>3]=0;continue;}
   const VI x1=ahead(I),y1=behind(I),x2=ahead(J),y2=behind(J),x3=ahead(K),y3=behind(K);
   const VI f=gather2(jn,(x1<<9)+y2)+gather2(jn,(x2<<9)+y3)+gather2(jn,(x3<<9)+y1)-gather4(lk,x1)-gather4(lk,x2)-gather4(lk,x3);
   const VI po=gather4(TO,I),pp=gather4(TP,I);
   VF rem=rm+cvt(f)*sf
     -(cvt(gather4(TO,K)-po)*cvt(gather4(TP,J)-pp)-cvt(gather4(TP,K)-pp)*cvt(gather4(TO,J)-po))*cf;
   if(w.total)rem+=pf*cvt(gather4(w.prefix,D)-gather4(w.prefix,L));
   *(VF*)(score+t)=rem;pass[t>>3]=lanes(ok&(rem>low));
  }
'''+s[b:]
    R('if(score[t+__builtin_ctz(f)]<=float(bound)-1e-6f)continue;','if(score[t+__builtin_ctz(f)]<=float(bound)-MARGIN)continue;')
    R('static int extraSteps;\n','static constexpr float MARGIN=1e-5f;\nstatic int extraSteps;\n')
    R(''' if(shortlist)initQ(shortlist),s.rebuild(0,N-1);''',''' if(shortlist)initQ(shortlist),fillDues(s);''')
    R('''    else relief.strength=0.;
''','''    else relief.strength=0.;
    fillDues(s);
''')
    # gather4 link sentinel: lw[N] stays 0
if 'reply' in F:
    R(' struct Way{short a,b;int when;};',' struct Way{unsigned short a,b;};')
    R(' while(k<n-1&&(h.way[k].a!=u.x||h.way[k].b!=u.y))k++;',' while(k<n-1&&(h.way[k].a!=u.x+2||h.way[k].b!=u.y+2))k++;')
    R('h.way[0]={u.x,u.y,tide.at};','h.way[0]={(unsigned short)(u.x+2),(unsigned short)(u.y+2)};')
    R('   if(!q.when)break;\n   int x=q.a,y=q.b;','   if(!q.a)break;\n   int x=q.a-2,y=q.b-2;')
if 'pre' in F:
    R("  Chronicle::Trio options[64];int tc=","  __builtin_prefetch(mirrored?&reply.mem[v][u]:&reply.mem[u][v]);\n  Chronicle::Trio options[64];int tc=")
if 'dead' in F:
    R('static int dead[505][505];','static uint16_t dead[505][505];')
    R('if(tick-dead[x][y]<timeoutR)','if(uint16_t(tick-dead[x][y])<timeoutR)')
if 'memo' in F:
    R('struct Cell{unsigned key;int when;float room;} saved[65536];','struct Cell{uint16_t key,when;float room;} saved[MSZ];')
    R('struct Memo{\n','static constexpr int MSZ=65536;\nstruct Memo{\n')
    R('auto&cell=memo.saved[index>>16];','auto&cell=memo.saved[index/(65536/MSZ)>>16];const uint16_t tag=index;')
    R('if(cell.when&&cell.key==index&&tide.at-cell.when<1024&&room','if(cell.key==tag&&uint16_t(tide.at-cell.when)<1024&&room')
    R('cell={index,tide.at,budget};','cell={tag,uint16_t(tide.at),budget};')
if 'tide' in F:
    R('int at=2048,full[32768];','int at=2048;uint16_t full[32768];')
    R('return at-full[index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi)]<=32;','return uint16_t(at-full[index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi)])<=32;')
if 'sr' in F:
    # one arc table: SR keeps only its load-time role
    a=s.index('static inline void deltaBlock(');b=s.index('static inline bool precedenceBlock',a)
    t=s[a:b];t=t.replace('sr(','arc(').replace('0x1FFFFu','524287u').replace('>>17','>>19');s=s[:a]+'static inline uint32_t arc(int a,int b){return a<0||b<0?0u:junction[a][b];}\n'+t+s[b:]
    a=s.index('static inline void deltaSwap(');b=s.index('static inline bool precedenceSwap',a)
    s=s[:a]+s[a:b].replace('sr(','arc(').replace('0x1FFFFu','524287u').replace('>>17','>>19')+s[b:]
    a=s.index(' auto value=[&](int i,int j){uint32_t z=sr(i,j);');b=s.index('\n',a)
    s=s[:a]+s[a:b].replace('sr(','arc(').replace('131071','524287').replace('>>17','>>19')+s[b:]
    # needed before the walk starts
    R(' QG_EST=max(1.0,Qsum+0.7*maxRowS);\n',' QG_EST=max(1.0,Qsum+0.7*maxRowS);\n for(int u=0;u<N;u++)for(int v=0;v<N;v++)junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);\n')
Path(sys.argv[1]).write_text(s)
