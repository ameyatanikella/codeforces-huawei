from pathlib import Path
s=Path('hyb3b.cpp').read_text()
s=s.replace('static constexpr int archEvery=32,archLen=5;', 'static int reach=atoi(envs("TUNE","1"));static constexpr int archEvery=32,archLen=5;')
s=s.replace(' double best=0;\n Pivot::Pick ans;', ''' double best=-scal*(reach==1?.26:reach==2?.58:.92);
 Pivot::Pick ans;''')
s=s.replace(' Pivot::apply(s,w,ans);',''' // A five-cut bridge can still owe part of its bill. Apply one half,
 // then open the other half as the root of a repair chain.
 if(ans.value<=0){
  auto m=ans.m;
  int h=ans.mid;
  Move left=m,right=m;
  left.c=h-1;right.a=h;right.b=m.j;
  deltaBlock(s,left);
  int d=w.delta(s,left,w.before(left),[](int){return false;});
  if(d==w.forbidden)return false;
  turn(s,w,left,d);
  deltaBlock(s,right);
  prevDepth=layers;
  if(chainStep(s,w,right,ans.value+pressure*(ans.diff-d),price,pressure,prevDepth)){
   tide.record(s);if(!w.total)offerBest(s);return true;
  }
  left.b=left.a+h-left.b;
  deltaBlock(s,left);turn(s,w,left,-d);
  return false;
 }
 Pivot::apply(s,w,ans);''')
assert 'ans.value<=0' in s and 'best=-scal*' in s
Path('span23.cpp').write_text(s)
