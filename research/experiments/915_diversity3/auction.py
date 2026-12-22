from build import *
s=(d/'crowd.cpp').read_text()
def auction(s,price,style):
 s=s.replace('static void makeCandidates(){','static unsigned char won[505][505];\nstatic void makeCandidates(){')
 code='''
 // Disjoint successor proposals. Reprice contested destinations and
 // penalize past choices to seek several compatible assignments.
 memset(won,0,sizeof won);
 for(int pass=0;pass<3;pass++){
  double fee[505]={};int owner[505],q[505],n=N;
  fill_n(owner,N,-1);
  for(int i=0;i<N;i++)q[i]=(i+N/3*pass)%N;
  for(int it=0;n&&it<8*N;it++){
   int x=q[--n],z=-1;
   double top=-1e8,alt=-1e8;
   for(int y:preferred[x]){
    double f=weight[x][y]-.45*bid[y]-fee[y]-DISCOUNT*won[x][y];
    if(f>top)alt=top,top=f,z=y;
    else alt=max(alt,f);
   }
   if(z<0||top<-1.)continue;
   if(owner[z]>=0)q[n++]=owner[z];
   owner[z]=x;fee[z]+=min(.0004,top-alt)+.000018;
  }
  for(int y=0;y<N;y++)if(owner[y]>=0)++won[owner[y]][y];
 }
'''
 s=s.replace('\n}\nstruct LinkHistory{',code.replace('DISCOUNT',str(style))+'\n}\nstruct LinkHistory{')
 return s.replace('  int k=count++;\n  while(k&&key[k-1]<value)', '  value+=FEE*won[u][v];\n  int k=count++;\n  while(k&&key[k-1]<value)'.replace('FEE',str(price)))
v={'disjoint':auction(s,.29,.00024),'match':auction(s,.15,0),'crossbid':auction(s,.52,.00048),'priced':auction((d/'policy.cpp').read_text(),.23,.0001)}
for t in v.values():assert t.count('won[')==5 or t.count('won[')==4
compile_cases(v,sys.argv[1:])
