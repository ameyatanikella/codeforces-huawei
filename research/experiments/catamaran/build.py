from pathlib import Path
s=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
# Share window DP across small instances.
s=s[:s.index('static void exactBitmaskDP')]+s[s.index('static bool smallSearch'):]
s=s.replace('if(N<=15||elapsed()>=deadline)return;', 'if(elapsed()>=deadline)return;').replace('if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP','exactWindowDP')
s=s.replace('M=3841','M=5121').replace('  int by[M];','''  int by[M];
  // A prefix can exchange a contiguous interval for an equally long
  // later interval if removing it leaves no successor, and all added
  // vertices have their predecessors. Reject cross-interval dependencies.
  int firstOut[505],lastIn[505];
  for(int i=0;i<N;i++){
   int u=s.p[i];firstOut[i]=N;lastIn[i]=-1;
   for(int v:succ[u])firstOut[i]=min(firstOut[i],s.pos[v]);
   for(int v:pred[u])lastIn[i]=max(lastIn[i],s.pos[v]);
  }''')
s=s.replace('   int q=0;\n   int ref=s.p[k]', '''   // Include intermediate stages of block rotations and single
   // exchanges. Shared states permit multiple interacting rotations.
   int h0=k+1,R=offset?7:15;
   for(int i=k;i>=max(0,h0-R);i--){
    if(firstOut[i]<h0||hi[s.p[i]]<h0)continue;
    for(int j=h0;j<min(N,h0+R);j++){
     U64 x=bits[r-1],z=trace[r-1];
     for(int l=0;l<min({5,h0-i,N-j});l++){
      int a=s.p[i+l],b=s.p[j+l];
      if(firstOut[i+l]<h0||hi[a]<h0||lastIn[j+l]>=h0||lo[b]>=h0)break;
      bool ok=true;
      for(int t=0;t<=l;t++)if(isAnc(s.p[i+t],b)||isAnc(a,s.p[j+t]))ok=false;
      if(!ok)break;
      x^=key[a]^key[b];z^=tag[a]^tag[b];
      if(!l||j==h0||i+l==k)y->add(x,z);
      if(j>h0&&i+5<h0)break;
     }
    }
   }
   int q=0;
   int ref=s.p[k]''')
Path('research/sources/former_names/solver_catamaran.cpp').write_text(s)
