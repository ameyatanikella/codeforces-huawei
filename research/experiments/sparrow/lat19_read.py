"""Recover axis names for earlier experiments from our generated executable.
In its own unstripped AArch64 build the 36 logged deviations occupy a
contiguous array. Print the centers and scales associated with each."""
from pathlib import Path
from collections import defaultdict
import subprocess,re,struct
b=Path('bin/sparrow');binary=b/'latitude'
start=int(next(k.split()[0]for k in subprocess.check_output(['nm','-C',binary]).decode().splitlines()if k.endswith(' b latitude')),16)
raw=binary.read_bytes()
reg={};v={};uses=defaultdict(set);forms=defaultdict(set)
for j,line in enumerate((b/'lat19.s').read_text().splitlines(),1):
 t=line.split('\t')
 if len(t)<3:continue
 op=t[1];args=t[2].split(' ;')[0].split(', ')
 def rd(t):return reg.get(t,0)
 def num(t):return int(t.replace('#','').rstrip(']!'),0)if t.startswith('#0x')else 0
 dst=args[0]
 if op=='adrp'and '; 0x'in line:reg[dst]=int(line.split('; ')[-1],16)
 elif op=='add'and dst.startswith('x')and len(args)==3 and args[2].startswith('#'):reg[dst]=rd(args[1])+num(args[2])
 elif op=='mov' and dst.startswith('x'):reg[dst]=rd(args[1])
 elif op in ('ldr','ldp') and dst.startswith('d'):
  idx=2 if op=='ldp'else 1
  a=rd(args[idx].strip('[]'))+(num(args[idx+1].strip(']'))if idx+1<len(args)else 0)
  for q in args[:idx]:
   i=a-0x100000000
   if start<=a<start+288:v[q]='a'+str((a-start)//8);uses[v[q]].add(j)
   elif i>=0 and i<len(raw)-8:
    val=struct.unpack_from('<d',raw,i)[0];v[q]=str(round(val,6)) if abs(val)<1e6 else '?'
   else:v[q]='?'
   a+=8
 elif op.startswith('f')and dst.startswith('d'):
  val=[v.get(a,a if a.startswith('#')else '?')for a in args[1:]]
  if any('a'in a for a in val):
   for a in val:
    if a.startswith('a') and a[1:].isdigit():forms[a].add((j,op+' '+','.join(val)[:58]))
  v[dst]=val[0] if op=='fmov' else '?'
 elif op.startswith(('mov','ldr','add','sub','ldp','mul','and','lsl','lsr','sxtw')):reg.pop(dst,None)
for n in range(36):
 a='a'+str(n); print('%2d'%n, sorted(uses[a])[:3],*sorted(forms[a])[:4])
