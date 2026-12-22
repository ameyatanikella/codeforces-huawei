from build import *
original=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
def unchanged(s):
 a=s.index(" int start=was?w.prefix[m.a]:0;")
 b=s.index(" for(int k=m.a;k<=m.c;k++){",a)
 h=s[b:s.index("  w.D[k]=",b)]
 return s[:b]+''' // With no old or new charge on this interval every D is zero.
 // All corresponding entries of the prefix are already correct.
 if(!diff&&(!was||w.prefix[m.a]==w.prefix[m.c+1])){
'''+h.replace('int l=w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l,b=w.weight[k]=w.multiplier[v];','w.LOK[k]=z.e-k;w.HIK[k]=k-z.l;w.weight[k]=w.multiplier[v];')+''' }
 }else
'''+s[b:]
def direct(s):
 a=s.index('  for(int j0=from;j0<=to;j0+=16){')
 return s[:a]+'''  if(from==to){
   int q=max(0,max(LOK[from]-sh,HIK[from]+sh));
   if(q>8)return false;
   diff+=q*weight[from];
   return !reject(diff);
  }
'''+s[a:]
def packed(s):
 a=s.index('    for(int j=j0;j<j0+16;j++){')
 b=s.index('   }else{',a)
 return s[:a]+'''    typedef short V __attribute__((vector_size(16)));
    auto load=[](const int16_t*p){V v;memcpy(&v,p,sizeof(v));return v;};
    V bad={},total={};
    for(int j=j0;j<j0+16;j+=8){
     V l=load(LOK+j)-short(sh),h=load(HIK+j)+short(sh);
     V a=l>h?l:h;a=a>0?a:V{};
     bad=a>bad?a:bad;
     a=a>8?V{}:a;total+=a*load(weight+j);
    }
    for(int j=0;j<8;j++){
     mx=max(mx,int(bad[j]));sum+=int(total[j]);
    }
'''+s[b:]
def fixed(s):
 s=s.replace('if(!CPU_BUDGET)return wall;','if(!CPU_BUDGET){static long step=0;return ++step*.0001;}')
 return replace(s,' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%.9f\n",double(clock()-CPU_START)/CLOCKS_PER_SEC);
 fputs(buf.c_str(),stdout);''')
for k,v in [('skyline',unchanged(original)),('sprint',packed(direct(unchanged(original)))),('deck',original)]:
 if k!='deck':save(k,v)
 save(k+'replay',fixed(v))
