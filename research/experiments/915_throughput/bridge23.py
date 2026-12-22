from pathlib import Path
s=Path('span23.cpp').read_text()
s=s.replace('double best=-scal*(reach==1?.26:reach==2?.58:.92);','''double best=-scal*(reach==1?.45:.85);''')
s=s.replace('  turn(s,w,left,d);','''  // Keep both halves of the bridge visible to all later repairs.
  prevDepth=layers+1;retried=false;extraSteps=8;
  oldKey[prevDepth]={s.cost,s.Gi,s.Ei};
  turn(s,w,left,d);
  int q=0;
  for(int k:{left.a,left.a+h-left.b,h}){
   heads[prevDepth][q]=s.at(k);tails[prevDepth][q++]=s.at(k-1);
  }''')
s=s.replace('  prevDepth=layers;\n  if(chainStep(s,w,right,ans.value+pressure*(ans.diff-d),price,pressure,prevDepth))','  if(chainStep(s,w,right,ans.value+pressure*(ans.diff-d),price,pressure,layers))')
s=s.replace('if(soft&&frac>=archStart&&','if(soft&&frac>=archStart&&')
s=s.replace('max(1,256/archEvery);j++','max(1,(reach==3?768:256)/archEvery);j++')
s=s.replace('if(soft&&frac>=adjustAt){','if(soft&&frac>=adjustAt){')
Path('bridge23.cpp').write_text(s)
