exec(open('zoom.py').read())
add("static inline bool quick",inc('recall'))
def choice(var):
 global s
 orig=f"recent.next[u][(({var}>>56)*recent.count)>>8]" if var=='r' else 'recent.next[u][(a>>56)*recent.count>>8]'
 rep('  v='+orig+''';if(v<0)return false;
  e=v;''','  int w=journal.pick(s,u,'+orig+',unsigned('+var+'''>>5));
  if(w!=-2){if(w<0)return false;e=v=w;}''')
choice('r');choice('a')
add('     if((iters&131071)==0){\n      recent.save(peak);', '''     if(!(iters&(journal.pace-1)))journal.push(journal.pl?peak:s);''')
rep('oldP=4;GAP=6;', 'oldP=atoi(envs("OLD","4"));GAP=6;')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ''' if(mainPass&&shortlist)fprintf(stderr,"BOOK %lld %lld %lld %lld %lld\\n",journal.changed,journal.placed,journal.asked,journal.read,journal.skipped);''')
