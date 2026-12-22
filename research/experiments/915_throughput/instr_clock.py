#!/usr/bin/env python3
"""Replace elapsed() by a retired-instruction clock (macOS proc_pid_rusage).
usage: instr_clock.py SRC OUT.  Env IRATE = instructions per clock second."""
import sys,re
s=open(sys.argv[1]).read()
i=s.index('#if defined(_WIN32) || defined(MOCK_WIN)')
j=s.index('struct RNG{')
new='''#include <libproc.h>
#include <sys/resource.h>
#include <unistd.h>
static double IRATE=2e10;static long EC=0;
static double instrNow(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return (double)r.ri_instructions;}
static double cyclesNow(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return (double)r.ri_cycles;}
static double elapsed(){static bool init=false;if(!init){init=true;if(getenv("IRATE"))IRATE=atof(getenv("IRATE"));}++EC;return instrNow()/IRATE;}
'''
s=s[:i]+new+s[j:]
open(sys.argv[2],'w').write(s)
