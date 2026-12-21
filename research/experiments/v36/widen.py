# Convert the two words and carry to an arbitrary fixed number and process the weighted
# runs of earlier jobs in a single pass over the candidates.
cut(' struct Mask{\n  U64 a,b;',' struct Job{\n  int at,to,early,',inc('wideMask').replace('WORDS0',str(wordCount)))
rep('   Mask suffix={~prefix(k+1).a&prefix(m).a,~prefix(k+1).b&prefix(m).b};','   Mask suffix=prefix(m).without(prefix(k+1));')
rep('if(tail.a==suffix.a&&tail.b==suffix.b){','if(tail==suffix){')
s=s.replace('={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};','=a.starts();')
if 'auto right=[](Mask' in s:
 cut('  auto right=[](Mask','  if(policy&128)return a;', '''  auto right=[](Mask p)->Mask{return p.next();};
  auto left=[](Mask p)->Mask{return p.prev();};
''')
rep('  int n=min({N,126,span/2+rng.range(span)});', '  int n=min({N,M-2,span/2+rng.range(span)});')
rep('  if(rng.uni()>=chance){', '  if(width>W||degree>K)abort();\n  if(rng.uni()>=chance){')
rep('  int count=min(land,(n+10)/11);','  int count=min(land,(n+10)/11);')
add('    while(choices){\n     int i=choices.pop();auto&z=job[i];','''    // Decompose the remaining set into runs. Candidates arrive in increasing order.
    // Keep the bill of every completed run in dx,dy. The current partial run costs one difference.
    Mask ends=a.without(a.prev());ll dx=0,dy=0;
    int head=base,tail0=ends.pop();
    heads.del(head);''')
cut('     // Unplaced positions smaller than i form disjoint runs.', '     double d=t.value+value[v][i]-C*inv;', '''     while(i>tail0){
      dx+=pp[tail0+1]-pp[head];dy+=po[tail0+1]-po[head];
      head=heads.pop();tail0=ends.pop();
     }
     ll C=(dx+pp[i]-pp[head])*z.o-(dy+po[i]-po[head])*z.p;
     CHECK0
''')
s=s.replace('CHECK0', '''ll brute=0;
     for(int u=0;u<i;u++)if(a.has(u))brute+=job[u].p*z.o-job[u].o*z.p;
     if(C!=brute||tail0<i||head>i)abort();''' if globals().get('crossCheck') else '')
if 'W*(K+M/2+3)' in s:s=s.replace('W*(K+M/2+3)','W*M')
