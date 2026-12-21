from pathlib import Path
d=Path(__file__).parent
s=(d/'initial.inc').read_text()
s=s.replace(' V search(', (d/'sequence.inc').read_text()+'\n V search(')
s=s.replace('Action action;double base=-cap*(1.-ramp*f*.95);action.value=base;', '''Action action;double base=-cap*(1.-ramp*f*.95);
    action.value=limitDepth?base-.55:base;''')
s=s.replace('if(action.value>base)commit(action);','''if(action.value>base)commit(action);
    else if(limitDepth&&action.value>base-.55){
     ++totalTry;totalOK+=grow(action,-base,1-f,limitDepth);
    }''')
s=s.replace('  project(false);return best.empty()', '  if(getenv("TRACE"))fprintf(stderr,"chains %d hits %d\\n",totalTry,totalOK);\n  project(false);return best.empty()')
(d/'connected.inc').write_text(s)
s=(d/'flux.cpp').read_text().replace('local.inc','connected.inc')
(d/'ripple.cpp').write_text(s)
