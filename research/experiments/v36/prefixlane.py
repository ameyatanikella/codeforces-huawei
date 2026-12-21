def lane():
    global s
    rep(" vector<ll>PO,PP;",""" // Each half stays below 2^32, so addition cannot carry into the price total.
 vector<uint64_t> bill;
 ll PO(int k)const{return uint32_t(bill[k]);}
 ll PP(int k)const{return bill[k]>>32;}""")
    rep("  PO.assign(N+1,0);\n  PP.assign(N+1,0);","  bill.assign(N+1,0);")
    rep("   PO[k+1]=PO[k]+O[p[k]];\n   PP[k+1]=PP[k]+PIN[p[k]];", "   bill[k+1]=bill[k]+O[p[k]]+(uint64_t(PIN[p[k]])<<32);")
    rep(" ll o=s.PO[m.a],r=s.PP[m.a];"," uint64_t o=s.bill[m.a];")
    rep("  s.PO[k+1]=o+=z.o;\n  s.PP[k+1]=r+=z.p;", "  s.bill[k+1]=o+=uint32_t(z.o)+(uint64_t(z.p)<<32);")
    s=re.sub(r'\.P([OP])\[([^\[\]]+|s\.pos\[x\])\]',r'.P\1(\2)',s)
    assert '.PO[' not in s and '.PP[' not in s

def delay():
    global s
    add('static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){','''// No failed descendant can be followed by another attempt before control
// returns to the starting order. Undo the permutations deepest first.
static int dirtLeft=505,dirtRight=-1;
static void undo(State&s,WindowPenalty&w,const Move&m,int v,int depth){
 if(depth==prevDepth&&dirtRight<0){turn(s,w,m,-v);return;}
 int *p=s.p.data()+m.a,x=m.b-m.a,y=m.c+1-m.b,t[505];
 if(x<y){
  memcpy(t,p,sizeof(int)*x);memmove(p,p+x,sizeof(int)*y);memcpy(p+y,t,sizeof(int)*x);
 }else{
  memcpy(t,p+x,sizeof(int)*y);memmove(p+y,p,sizeof(int)*x);memcpy(p,t,sizeof(int)*y);
 }
 dirtLeft=min(m.a,dirtLeft);dirtRight=max(m.c,dirtRight);
 w.total-=v;
 if(depth==prevDepth){
  s.cost=oldKey[depth][0];s.Gi=oldKey[depth][1];s.Ei=oldKey[depth][2];s.syncGE();
  s.rebuild(dirtLeft,dirtRight);
  if(!w.freeAll){
   for(int i=dirtLeft;i<=dirtRight;i++)w.refresh(s,i);
   if(w.total)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  }
  dirtLeft=505;dirtRight=-1;
 }
}''')
    rep(' turn(s,w,inv,-v);return false;', ' undo(s,w,inv,v,depth);return false;')
