from common import *
from events import events
def refined(s):
 s=events(s)
 s=sub(s,'  }else if(e>>16)byU[u]=byV[e&65535]={u,e};','  }')
 s=sub(s,' int y=s.pos[v];\n if(y==x||y==x+1)return false;',' int y=s.pos[v];\n if(y==x||y==x+1)return false;\n if(e>>16)events46.byU[u]=events46.byV[v]={u,e};')
 s=sub(s,' int j=s.pos[v];if(i==j||i-1==j)return false;',' int j=s.pos[v];if(i==j||i-1==j)return false;\n if(e>>16)events46.byU[u]=events46.byV[v]={u,e};')
 return s
if __name__=='__main__':write('trigger',counts(refined(base())))
