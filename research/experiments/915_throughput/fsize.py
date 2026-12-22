import re,sys
s=open(sys.argv[1]).read()
s=re.sub(r'//[^\n]*','',s);s=re.sub(r'/\*.*?\*/','',s,flags=re.S)
# split into top-level chunks by brace depth
out=[];d=0;st=0;i=0;n=len(s)
while i<n:
    c=s[i]
    if c in '"\'':
        q=c;i+=1
        while s[i]!=q:i+=2 if s[i]=='\\' else 1
    elif c=='{':d+=1
    elif c=='}':
        d-=1
        if d==0:
            j=i+1
            while j<n and s[j] in ' ;\n':j+=1
            out.append(s[st:j]);st=j;i=j;continue
    elif c==';' and d==0:
        out.append(s[st:i+1]);st=i+1
    i+=1
def packed(t): # rough: names of 3+ letters become 2, spaces vanish
    t=re.sub(r'\s+',' ',t);t=re.sub(r' ?([^\w ]) ?',r'\1',t)
    kw=set('int float double static const return for if else while bool void struct unsigned long short char inline auto continue break true false template typename vector sizeof size push_back begin end resize assign min max swap sort fabs exp log memcpy memset fill data empty'.split())
    return len(re.sub(r'[A-Za-z_]\w*',lambda m:m[0] if m[0] in kw else m[0][:2],t))
rows=[];small=0
for t in out:
    p=packed(t);h=re.sub(r'\s+',' ',t.strip())[:100]
    if p<250:small+=p
    else:rows.append((p,h))
print('total',sum(packed(t) for t in out),'small',small)
for p,h in rows:print(p,h)
