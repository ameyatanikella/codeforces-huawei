from build import *
# Group redundant archive slots by identity. Draw uniformly among all
# snapshots with another successor, excluding only identical arcs.
def index(s):
 s=replace(s,' int next[505][16];',''' int next[505][16];
 unsigned char pool[505][16][16],options[505][16];
 void indexRows(){
  for(int i=0;i<N;i++)for(int j=0;j<count;j++){
   int n=0;
   for(int k=0;k<count;k++)if(next[i][k]>=0&&next[i][k]!=next[i][j])pool[i][j][n++]=k;
   options[i][j]=n;
  }
 }
 int alternative(int i,int j,unsigned seed){
  int n=options[i][j];
  return n?pool[i][j][(seed*n)>>8]:j;
 }''')
 s=replace(s,'  count=min(count+1,16);','  count=min(count+1,16);indexRows();')
 return replace(s,' auto flip=[&](State&x)',' recent.indexRows();\n auto flip=[&](State&x)')
def avoid(s,choice):
 s=index(s)
 if choice=='quick':
  s=replace(s,'  v=recent.next[u][((r>>56)*recent.count)>>8];if(v<0)return false;','''  int id=((r>>56)*recent.count)>>8;
  v=recent.next[u][id];
  if(v<0||s.at(x+1)==v){
   id=recent.alternative(u,id,(r>>4)&255);v=recent.next[u][id];
   if(v<0)return false;
  }''')
  s=replace(s,' int x=s.pos[u],e=tableQ[u][(r>>35)&31];',' int id=0,x=s.pos[u],e=tableQ[u][(r>>35)&31];')
  s=replace(s,'  int id=((r>>56)*recent.count)>>8;', '  id=((r>>56)*recent.count)>>8;')
  s=replace(s,'  int ref=(r>>56)*recent.count>>8;', '  int ref=id;')
 else:
  s=replace(s,'  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  int id=(a>>56)*recent.count>>8;
  v=recent.next[u][id];
  if(v<0||s.at(i)==v){
   id=recent.alternative(u,id,b>>56);v=recent.next[u][id];
   if(v<0)return false;
  }''')
 return s
h=Path('research/sources/former_names/solver_hawser.cpp').read_text()
save('spinnaker',avoid(h,'quick'))
save('topsail',avoid(base,'fan'))
