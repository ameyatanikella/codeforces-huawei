import re,sys
s=open(sys.argv[1]).read()
d=0
for line in s.splitlines():
 if line.startswith('#'):
  print(line);continue
 buf='';l=0
 for c in line:
  if c=='(':l+=1
  if c==')':l-=1
  if c=='}':
   if buf:print(' '*d+buf);buf=''
   d-=1
  buf+=c
  if c=='{' or c=='}' or c==';' and not l:
   print(' '*d+buf);buf=''
   if c=='{':d+=1
 if buf:print(' '*d+buf)
