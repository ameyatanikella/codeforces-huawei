from build import *
# The conditioned sampler can over-represent a single rare connection
# if every other archive row agrees. Give the fallback one independent
# opportunity. The chance of using a rare join is then at most doubled.
def draw(s,other):
 s=replace(s,'  v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;','''  donor=((r>>56)*recent.count)>>8;
  v=recent.next[u][donor];
  if(v<0||s.at(x+1)==v){
   donor='''+other+''';
   v=recent.next[u][donor];if(v<0)return false;
  }''')
 s=replace(s,' int x=s.pos[u],e=tableQ[u][(r>>35)&31];',' int donor=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];')
 return s.replace('  int ref=(r>>56)*recent.count>>8;','  int ref=donor;')
h=Path('research/sources/former_names/solver_hawser.cpp').read_text()
other='int(((r>>4&255)*recent.count)>>8)'
save('ketch',draw(h,other))
save('sloop',draw(base,other))
save('dinghy',draw(h,'(donor+recent.count/2)%recent.count'))
