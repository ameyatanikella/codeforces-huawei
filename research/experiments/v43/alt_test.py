"""Capture only the chosen ejections, the draw and the RNG state for replay."""
from pathlib import Path
import subprocess
import sys

d=Path(__file__).resolve().parent
b=d.parents[2]/'bin/v43_study'
b.mkdir(exist_ok=True)
source=Path(sys.argv[1]) if len(sys.argv)>1 else b/'alt.cpp'
s=source.read_text()
def patch(a,c):
    global s
    assert s.count(a)==1,a
    s=s.replace(a,c)
patch('struct Parcel{','''struct Event43{int gap,next,len;uint64_t seed;};
static vector<Event43> log43;
static int start43,len43;
static double floor43;
struct Parcel{''')
patch('  int rounds=-1;', '''  log43.clear();start43=source;len43=len;floor43=floor;
  int rounds=-1;''')
patch('   if(low>high)break;','''   if(low>high){log43.push_back({-1,-1,0,r.s});break;}
   auto seed43=r.s;''')
patch('   if(gap>=0){','''   log43.push_back({gap,next,size,seed43});
   if(gap>=0){''')
probe=b/'alt_probe.cpp'
probe.write_text(s)
subprocess.run(['g++','-std=c++23','-O1','-DPACKED_FIELDS','-DTESTING36',
                f'-DSOLVER="{probe}"','-fsanitize=address,undefined','-fno-sanitize-recover=all',
                d/'alt_test.cpp','-o',b/'alt_test'],check=True)
subprocess.run([b/'alt_test'],check=True)
