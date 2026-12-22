from pathlib import Path
import sys
d=Path(__file__).parent
s=(d/'rank.cpp').read_text()
# Prefer candidates supported by earlier success even before finding a provisional move.
def learn(s,mode):
 s=s.replace('rank[2][505][16]', 'rank[2][505][16]').replace('rank[t&1][','rank[(t&1)^mirrored][').replace('rank[q&1][','rank[(q&1)^mirrored][')
 if mode=='first':
  s=s.replace('&&more.b)continue;', '&&(more.b||depth+2<prevDepth))continue;')
 if mode=='deep':
  s=s.replace('if(t>=6&&t<32)', 'if(t>=4&&t<32)').replace('&&more.b)continue;', '&&(more.b||retried))continue;')
 if mode=='cycle':
  s=s.replace('if(t>=6&&t<32)', 'if(t>=4&&t<32)').replace('((index>>(q+1))&3)', '(((index>>(q+1))^unsigned(tide.at))&3)')
 if mode=='context':
  s=s.replace('rank[2][505][16]', 'rank[2][505][16]').replace('[(t&1)?v:u]', '[(t&1)?u:v]').replace('[(q&1)?v:u]', '[(q&1)?u:v]')
 return s
v={name:learn(s,name) for name in ('cycle','deep','first','context')}
from build import build
build(v,sys.argv[1:])
