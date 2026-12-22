#!/bin/bash
# val.sh NAME TL : linux x86 build of packed NAME.cpp (GetProcessTimes shim), run 25 holdout cases, check validity + peak memory
n=$1; TL=${2:-1.6}; W=$PWD; C=/Users/ameya/Downloads/files/bin/cf_local/cases/holdout2212
python3 - "$n" <<'P'
import sys,re
s=open(sys.argv[1]+'.cpp').read();i=s.index('extern "C" __declspec');j=s.index(';',i)+1
s=s[:i]+'''}
#include <sys/resource.h>
namespace{'''.replace('}\n','',1).replace('\nnamespace{','')+'''
extern "C" int GetProcessTimes(void*,void*a,void*b,void*c,void*d){rusage r;getrusage(RUSAGE_SELF,&r);*(unsigned long long*)c=r.ru_stime.tv_sec*10000000ull+r.ru_stime.tv_usec*10;*(unsigned long long*)d=r.ru_utime.tv_sec*10000000ull+r.ru_utime.tv_usec*10;return 1;}
'''+s[j:]
open('v_'+sys.argv[1]+'.cpp','w').write(s)
P
docker run --rm --platform linux/amd64 -v "$W":/w -v $C:/c -w /w gcc@sha256:82549aa8f90ada3236a8be70c74543132a76662ef33f0c3271ed802b81584a82 bash -c "g++ -std=c++23 -O2 -w -o v_$n.x86 v_$n.cpp && mkdir -p vo && ls /c/*s00*.in | xargs -P5 -I{} bash -c 'f=\$(basename {} .in); ROUTE_TL=$TL /usr/bin/env bash -c \"./v_$n.x86 < {} > vo/\$f.o\"'"
for f in $C/*s00*.in; do b=$(basename $f .in); echo "$b $(/Users/ameya/Downloads/files/bin/scorer $f vo/$b.o | grep -E 'valid|points' | tr '\n' ' ')"; done | awk '{print} /valid: yes/{v++} {split($0,a,"points: ");s+=a[2]} END{print v" valid, sum "s}' | tail -${3:-1}
