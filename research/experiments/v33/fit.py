from shrink import compact
import re,collections
s=compact(s)
n=s.index('struct RNG')
head,body=s[:n],s[n:]
before=body
counts=collections.Counter(re.findall(r'\b[a-zA-Z_]\w*',body))
alias={}
for name in sorted(counts,key=lambda k:-((len(k)-2)*counts[k]-len(k)-12)):
 if len((head+body).encode())+(head+body).count('\n')<=65050:break
 if len(name)<=3 or name.startswith('_'):continue
 short=next(a+b for a in 'ZYXWVUTSR'for b in 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789'if a+b not in counts and a+b not in alias)
 head+=f'#define {short} {name}\n'
 body=re.sub(r'\b'+name+r'\b',short,body)
 alias[short]=name
assert re.sub(r'\b[ZYXWVUTSR]\w\b',lambda m:alias.get(m[0],m[0]),body)==before
c=head+body
print('LF/lines/CRLF/aliases',len(c.encode()),c.count('\n'),len(c.encode())+c.count('\n'),len(alias))
assert len(c.encode())+c.count('\n')<=65536
Path('compact.cpp').write_text(c)
