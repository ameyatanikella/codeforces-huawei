from pathlib import Path
import hashlib,re,sys
base=Path('research/sources/former_names/solver_v39b.cpp').read_text()
prefix,body=base.split('static void exactWindowDP',1)
block,tail=body.split('int main(){',1)
block='static void exactWindowDP'+block
def rep(before,after):
 global block
 assert block.count(before)==1,before
 block=block.replace(before,after)
rep('if(maxC>20)','if(maxC>26)')
rep('nextBit[22]','nextBit[26]')
rep('  struct St{uint32_t mask;int16_t last;double val;int parent;};','''  // Two active layers. The history stores only (parent << 9) | last.
  struct St{uint32_t mask;int16_t last;double val;int parent;};''')
rep('''  vector<vector<St>>lay(N+1);
  lay[0].push_back({0u,-1,0.0,-1});
  constexpr int HSIZE=1<<17,MAX_ST=24000;
  vector<uint64_t>hkey(HSIZE,~0ULL);
  vector<int>hval(HSIZE,-1),touched;
  touched.reserve(16384);''','''  vector<St>curL{{0u,-1,0.0,-1}},nxtL;
  vector<vector<int>>history(N+1);
  // Without a forced deadline, a choice must be live in C[k+1].
  // At most 26 * 24000 candidates, including duplicates.
  constexpr int HSIZE=1<<20,MAX_ST=24000;
  vector<int>hval(HSIZE,-1),touched;''')
rep('if((k&7)==0&&elapsed()>=deadline)','if(elapsed()>=deadline)')
rep('''   auto&curL=lay[k];auto&nxtL=lay[k+1];
   for(int pos:touched){hkey[pos]=~0ULL;hval[pos]=-1;}''','''   nxtL.clear();
   for(int pos:touched)hval[pos]=-1;''')
rep('>>(64-17)', '>>(64-20)')
rep('''     while(hkey[h]!=~0ULL&&hkey[h]!=key)h=(h+1)&(HSIZE-1);
     if(hkey[h]==~0ULL){
      if((int)nxtL.size()>=MAX_ST)return{};
      hkey[h]=key;hval[h]=(int)nxtL.size();touched.push_back(h);''','''     while(hval[h]>=0&&(nxtL[hval[h]].mask!=nm||nxtL[hval[h]].last!=v))h=(h+1)&(HSIZE-1);
     if(hval[h]<0){
      hval[h]=(int)nxtL.size();touched.push_back(h);''')
rep('''   if(nxtL.empty())return{};
  }
  auto&fin=lay[N];if(fin.empty())return{};
  int bi=0;for(int i=1;i<(int)fin.size();++i)if(fin[i].val>fin[bi].val)bi=i;
  vector<int>ord(N);int ci=bi;
  for(int k=N;k>=1;--k){ord[k-1]=lay[k][ci].last;ci=lay[k][ci].parent;}''','''   if(nxtL.empty())return{};
   // Keep only the best representative of each key before truncation.
   if((int)nxtL.size()>MAX_ST){
    // Protect the key reached by the incumbent. A feasible suffix
    // then remains reachable even if the leading prefixes get stuck.
    int anchor=0;
    for(int v:C[k+1])if(s.pos[v]<=k)anchor|=1<<bitOf[k+1][v];
    for(auto&u:nxtL)if(u.last==s.p[k]&&u.mask==unsigned(anchor)){swap(u,nxtL[0]);break;}
    int keep=4096;
    nth_element(nxtL.begin()+1,nxtL.begin()+keep,nxtL.end(),
                [](const St&a,const St&b){return a.val>b.val;});
    nxtL.resize(keep);
   }
   history[k+1].reserve(nxtL.size());
   for(const St&u:nxtL)history[k+1].push_back((u.parent<<9)|u.last);
   curL.swap(nxtL);
  }
  int ci=0;for(int i=1;i<(int)curL.size();++i)if(curL[i].val>curL[ci].val)ci=i;
  vector<int>ord(N);
  for(int k=N;k>=1;--k){int z=history[k][ci];ord[k-1]=z&511;ci=z>>9;}''')
# All completions have the same sum of fixed token charges. Remove these
# from a prefix value to avoid ranking large mandatory charges as mistakes.
rep('ctx*PIN[v]+O[v]*POUT[v]', '(ctx-forcedO[lo[v]])*PIN[v]')
rep('     double nv=','''     // The earliest forced context charge and output charge sum to
     // constants on every complete route. Subtract them before pruning.
     double nv=''')
rep('double nv=st.val+lk-price', '''// Discount the incoming and consumed outgoing options. Include
     // the terminal job's outgoing price to keep the total constant.
     double nv=st.val+lk-bid[v]-(k?res[st.last]:0)-(k+1==N?res[v]:0)-price''')
tag='v39c_width26'
if len(sys.argv)>1:
 tag=sys.argv[1]
 block=Path('research/experiments/window39/'+tag+'.inc').read_text()
source=prefix+block+'int main(){'+tail
packed=Path('versions/compact/v39b.cpp').read_text()
# A later whitespace-only edit added a second space to the reference.
if len(packed)==65122:packed=packed.replace('  ',' ',1)
assert hashlib.sha256(packed.encode()).hexdigest()=='1f0e23a58d344be7f4a36388dddc6ba29852e1fc2d9503602c71a50713e65df0'
# Keep all bytes outside the window solver intact, including macros.
compact=re.sub('//[^\n]*','',block)
compact=re.sub(r'\s+',' ',compact)
compact=re.sub(r'(?<![\w]) | (?![\w])','',compact).strip()
renames={'exactWindowDP':'eWDP','considerRoute':'cRt','fullCost':'fCs','validOrder':'vOr','return':'Zd','const':'Zf','double':'Za','vector':'Zg','int':'Zc','uint64_t':'Zv','uint32_t':'Zi','struct':'Yp','static':'Ze','auto':'Z5'}
names='maxC forcedO bitOf solveLinear slope price mask last val parent curL nxtL history HSIZE MAX_ST hval touched deadline mustBitMask mustFresh elig szK nextBit preq einf blk missM nMiss ctx proj key prevBest ord anchor keep'.split()
for i,t in enumerate(names):
 v='_'+chr(97+i%26)+('1'if i>=26 else '')
 assert not re.search(r'\b'+v+r'\b',compact)
 renames[t]=v
compact=re.sub(r'\b\w+\b',lambda m:renames.get(m.group(),m.group()),compact)
compact=compact.replace('for(Zc ','Zb ').replace('Zg<Zc','Z8').replace('Ze void ','Yd ').replace('elapsed()','Zw').replace('.push_back(',' .Zl ').replace(' .Zl ','.Zl ')
packed=packed[:packed.index('Yd eWDP')]+compact+packed[packed.index('Zc main(){'):]
size=len(packed.encode())+packed.count('\n')
print(tag, 'bytes including CRLF',size,'headroom',65536-size)
assert size<=65536
for path,s in [(Path('research/sources/former_names/solver_'+tag+'.cpp'),source),(Path('versions/compact/'+tag+'.cpp'),packed)]:
 if path.exists():
  if path.read_text()!=s: raise RuntimeError(path)
 else:path.write_text(s)
Path('research/experiments/window39/'+tag+'.lock').write_text(hashlib.sha256(packed.encode()).hexdigest()+'\n')
