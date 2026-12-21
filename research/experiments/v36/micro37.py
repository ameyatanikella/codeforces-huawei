"""Fixed-point abbreviation with exact inverse token comparison for standard C++."""
import collections,re
from pathlib import Path
import squeeze
from squeeze import lex
_original=squeeze.render
def render(tokens):
    parts=[];last='';length=0
    for t in tokens:
        if length>1840 and (last in (';','}','{') or length>2650):
            parts.append('\n');length=0;last=''
        if last:
            if last[-1].isalnum() or last[-1] in '._"':
                need=t[0].isalnum()or t[0] in '._"'
                if t=='.'and last.isidentifier():need=False
                if last=='.'and t.isidentifier():need=False
            else:need=last[-1]+t[0] in ('/*','//','++','--','->','::','>>','<<','==','!=','<=','>=','&&','||','.*','+=','-=','*=','/=','%=','^=','&=','|=')
            if need:parts.append(' ');length+=1
        parts.append(t);last=t;length+=len(t)
    return ''.join(parts)+'\n'
def compile_source(s,goal=64495):
    assert squeeze.render==_original
    squeeze.render=render
    try:return squeeze.build(s,goal)
    finally:squeeze.render=_original
if __name__=='__main__':
    from cftrial import variant,clock_variant
    import sys
    for name in sys.argv[1:]:
        s=variant(name,{})
        code,index=compile_source(s,1000)
        clock_variant(code)
        print(name,len(index))
