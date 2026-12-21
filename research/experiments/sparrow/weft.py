from goshawk import *
def softnet(z):
 z=z.replace('static bool validOrder(const vector<int>&p){','static bool validOrder(const vector<int>&p,int radius=0){')
 z=z.replace('if(pos[u]<lo[u]||pos[u]>hi[u])return false;', 'if(pos[u]<lo[u]-radius||pos[u]>hi[u]+radius)return false;')
 z=z.replace(' void solve(State&s,double stop,int offset=0,double price=1.){',''' void solve(State&s,double stop,int offset=0,double price=1.,WindowPenalty*soft=nullptr,double rent=0,int cap=8){
  auto debt=[&](int u,int k){return soft?WindowPenalty::distance(u,k)*soft->multiplier[u]:0;};''')
 z=z.replace('   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B*price;','   carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B*price-debt(ref,k)*rent;')
 z=z.replace('||lo[z]>k||hi[z]<k)continue;', '||lo[z]>k+(soft?cap:0)||hi[z]<k-(soft?cap:0))continue;')
 z=z.replace('     val-=from.tokens*PIN[z]*INV_B*price;', '     val-=from.tokens*PIN[z]*INV_B*price+debt(z,k)*rent;')
 z=z.replace('  if(validOrder(ans)&&scoreF(ans)>s.F()+1e-12){','''  if(soft){
   if(!validOrder(ans,cap)||fullCost(ans)>B)return;
   int diff=0;
   for(int k=0;k<N;k++)diff+=debt(ans[k],k)-debt(s.p[k],k);
   State t;t.init(ans);
   if(t.F()-s.F()-(price-1.)*(t.cost-s.cost)*INV_B>diff*rent+1.e-12)s=std::move(t);
   return;
  }
  if(validOrder(ans)&&scoreF(ans)>s.F()+1e-12){''')
 assert 'debt(ans[k]' in z and 'debt(z,k)*rent' in z and 'lo[u]-radius' in z
 return z
def weft(z):
 z=softnet(z)
 z=z.replace('static Trellis net;', 'static Trellis net;\n'+(d/'weft.inc').read_text())
 z=z.replace(' const double curve=0.11,',' weft.init();\n const double curve=0.11,')
 z=z.replace('   if(mainPass&&shortlist&&frac>=nextMerge','''   if(soft&&frac>=weft.next&&frac<.963&&net.n&&!BEST.p.empty()){
    weft.run(s,win,frac,price,pressure,deadline);
   }
   if(!(weft.mode&256)&&mainPass&&shortlist&&frac>=nextMerge''')
 z=z.replace(' purse.reset();closeWindows();',' weft.show();purse.reset();closeWindows();')
 assert 'weft.run' in z and 'weft.init()' in z and 'weft.show' in z
 return z
if __name__=='__main__':(b/'weft.cpp').write_text(weft(goshawk()))
