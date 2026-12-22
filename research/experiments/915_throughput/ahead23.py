from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('struct Beam{','''static int ahead=atoi(envs("TUNE","1"));
struct Beam{''')
# rank the top two outgoing options conditional on the projected suffix
s=s.replace('   const double want=W/(1-loss);','''   const double want=W/(1-loss)*(ahead==1?1.28:1.53);''')
s=s.replace('   int lg=8;while((1u<<lg)<nc*2)', '''   static int stamp[512],v1[512],v2[512],generation;
   static float tax1[512],tax2[512],both[512];
   ++generation;
   auto blocked=[&](const St<WN>&s,int r)AL{
    if(k==N-1)return 0.f;
    if(stamp[r]!=generation){
     stamp[r]=generation;
     float sum=0,x=0,y=0;int a=0,b=0;
     auto consider=[&](int v,bool old){
      int h=G.slot[v],i=(k+1)*G.KS+h;
      float z=G.W[ag[r]][v]*G.g[i]*G.be[i];
      sum+=z;
      if(!old||z<=y)return;
      if(z>x)y=x,b=a,x=z,a=h;else y=z,b=h;
     };
     for(int h=0;h<K;++h)if(ag[h]!=Guide::E&&hi[ag[h]]>k)consider(ag[h],true);
     for(int v:G.in[k+1])consider(v,false);
     v1[r]=a;v2[r]=b;
     auto fee=[&](float v){return (ahead==3?.48f:1.f)*logf(max(.015f,1-v/(sum+1e-30f)));};
     tax1[r]=fee(x);tax2[r]=fee(y);both[r]=fee(x+y);
    }
    auto used=[&](int h){return s.b[h>>6]>>(h&63)&1;};
    return used(v1[r])?(used(v2[r])?both[r]:tax1[r]):(used(v2[r])?tax2[r]:0.f);
   };
   int lg=8;while((1u<<lg)<nc*2)''')
s=s.replace('sk[at]=cs[c]', 'sk[at]=cs[c]+blocked(s,r)').replace('sk[m]=cs[c]', 'sk[m]=cs[c]+blocked(s,r)')
s=s.replace('if(tr==8){if(!nh)break;', 'if(tr==8){eval(lam,gr);if(!nh)break;').replace('  eval(lam,gr);return err;', '  return err;')
s=s.replace('min(45000.,max(3000.', 'min(37000.,max(2200.')
Path('ahead23.cpp').write_text(s)
