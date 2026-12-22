from pathlib import Path
import sys
from build import build
d=Path(__file__).parent
s=(d/'rank.cpp').read_text()
def make(delay,hard=False,both=False):
 f=s.replace('  int choice=-1,other=-1;', '''  struct Link{short x,y;};
  struct Past{Link e;short row,col;int when;bool mirror;};
  static Past history[DELAY];static int head;
  Link active{},primary{},secondary{};
  int choice=-1,other=-1;'''.replace('DELAY',str(delay)))
 f=f.replace('auto reward=[&](int t){','auto reward=[&](int t,Link e){').replace('   h=min(255,int(h)+16);','''   h=min(255,int(h)+NOW);
   auto &p=history[head];
   if(p.when&&tide.at>p.when){
    int x=p.e.x,y=p.e.y;
    if(p.mirror!=mirrored)swap(x,y);
    if(s.at(s.pos[x]+1)==y){
     auto &r=rank[p.col&1][p.row][p.col>>1];
     r=min(255,int(r)+32);
    }
   }
   p={e,short((t&1)?v:u),short(t),tide.at,mirrored};
   if(++head==DELAY)head=0;'''.replace('DELAY',str(delay)).replace('NOW','0' if hard else '4'))
 f=f.replace('   if(gain>0){\n    if(tide.', '   active={short(xi),short(yj)};\n   if(gain>0){\n    if(tide.')
 f=f.replace('reward(t/2-(t<0));','reward(t/2-(t<0),active);').replace('other=choice,backup=more','secondary=primary,other=choice,backup=more').replace('choice=t<0?-1:t/2;', 'primary=active;choice=t<0?-1:t/2;').replace('other=t<0?-1:t/2;','secondary=active;other=t<0?-1:t/2;').replace('reward(choice);','reward(choice,primary);').replace('reward(other);','reward(other,secondary);')
 if both:f=f.replace('if(t>=6&&t<32){','if(t>=4&&t<32){')
 assert 'active={short(xi)' in f
 return f
v={'stay':make(64),'durable':make(256,True),'fast':make(16,False,True)}
build(v,sys.argv[1:])
