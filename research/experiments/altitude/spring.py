exec((d/'insert.py').read_text())
sub('int main(){',(d/'rebuild.inc').read_text()+'\nint main(){')
sub('if(N>1)seeds.push_back({\n  "sidney"','if(N>1&&(N<50||atoi(envs("SID","0"))))seeds.push_back({\n  "sidney"')
sub('  if(!validOrder(p))continue;\n  ll c=fullCost(p);','''  if(!validOrder(p))continue;
  if(N>=50&&elapsed()<TL*.04&&fullCost(p)<=B){
   State test;test.init(p);
   RNG r(41265+seeds.size());descend(test,r,atoi(envs("SCANS","5")),TL*.04);
   p=test.p;
  }
  ll c=fullCost(p);''')
