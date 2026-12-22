#!/usr/bin/env python3
"""Step clock: each elapsed() call advances FAKE_STEP seconds; prints CPU, instr."""
import sys
s=open(sys.argv[1]).read()
i=s.index('#if defined(_WIN32) || defined(MOCK_WIN)');j=s.index('struct RNG{')
s=s[:i]+'''#include <libproc.h>
#include <sys/resource.h>
#include <unistd.h>
static double instrNow(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return (double)r.ri_instructions;}
static double cyclesNow(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return (double)r.ri_cycles;}
static long EC=0;static double elapsed(){static double st=atof(getenv("FAKE_STEP")?getenv("FAKE_STEP"):"2e-4");return ++EC*st;}
'''+s[j:]
k=s.rindex(' fputs(buf.c_str(),stdout);')
s=s[:k]+' if(getenv("STAT"))fprintf(stderr,"F %.12f instr %.5g cyc %.5g\\n",scoreF(out),instrNow(),cyclesNow());\n'+s[k:]
open(sys.argv[2],'w').write(s)
