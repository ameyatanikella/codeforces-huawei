from north import *
def twins(z,mode=None):
 z=replace(z,'static int retried;', '''static int retried,dualMode;
static double gapLimit;
''')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n dualMode='+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+';gapLimit=dualMode&1?.32:dualMode&2?.045:.135;')
 z=replace(z,' int g=-1;double low=1e5;', ''' int g=-1,alt=-1;double low=1e5,other=1e5;''')
 z=replace(z,'  if(z<low)g=k,low=z;', '''  if(k==g||k==alt)return;
  if(dualMode&4)z+=relief.strength?relief.rebate[x][y]*.74:0.;
  if((dualMode&8)&&w.total)z-=min(.23*scal,.56*pressure*(w.D[k]+w.D[k-1]));
  if(z<low){alt=g;other=low;g=k;low=z;}
  else if(z<other){alt=k;other=z;}''')
 z=replace(z,' if(g>0){\n  int u=s.p[g-1]', ''' if(g>0){
  bool eligible=alt>0&&other-low<=gapLimit*scal&&
   (depth==prevDepth||(dualMode&16&&depth+2>=prevDepth)||(dualMode&32));
  int selected=g;
  double best=depth?-extension:0.,remain=0;
  double bound=depth?-extension-limitR*scal:0.;
  double ceiling=depth?pruneR*scal:0.;
  Move more,backup;int arg1=N,arg2=N,altJoin=0,leading=g;
  const bool branch=depth&&retried>0;
  double second=best,credit=0.;
  for(int round=0;round<=int(eligible);round++){
   if(round&&(dualMode&64)&&more.b)break;
   g=round?alt:selected;
   int u=s.p[g-1]''')
 z=section(z,'  // Request u -> successor', '  int span=limit+n;', '')
 z=replace(z,'  int trials=span?nextK:0;', '''  int trials=span?(eligible?(dualMode&128?nextK:round?(dualMode&256?8:14):20):nextK):0;''')
 z=replace(z,'     if(branch)backup=more,second=best,credit=remain;', '''     if(branch)backup=more,second=best,credit=remain,altJoin=leading;
     leading=g;''')
 z=replace(z,'     backup=h;second=gain;credit=val;', '     backup=h;second=gain;credit=val;altJoin=g;')
 z=replace(z,'  if(more.b){\n   Reply::Trial way=reply.record(s,more,g);', '  }\n  if(more.b){\n   Reply::Trial way=reply.record(s,more,leading);')
 z=replace(z,'Reply::Trial way=reply.record(s,backup,g);','Reply::Trial way=reply.record(s,backup,altJoin);')
 return z
if __name__=='__main__':
 from cpu import cpu
 from crossing import audit
 a=twins(corrected(source(),1))
 q=audit(replace(a,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if len(sys.argv)>1:many({'cpu_twins':cpu(a),'twinsAud':q})
 else:print(len(a),len(q))
