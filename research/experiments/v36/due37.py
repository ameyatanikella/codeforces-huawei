def due37():
    add(' Band(){RNG gen(',inc('../v37/demand'))
    add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){','')
    add('  int m=units;\n  Line*x=front,*y=after;', '  orderDeadlines();') if '  int m=units;\n  Line*x=front,*y=after;' in s else add('  objects+=units;','  orderDeadlines();')
    add('    int v=t.last;\n    Mask heads=', '''    Mask special{};int slack=demand(t.due,at,special);
    if(slack<0)continue;''')
    add('    if(expires==at)choices={},choices.mark(w);', '''    if(expose&&slack<expose)choices=choices|special;''')
    add('     int g=gaps+int(i&&a.has(i-1))+int(a.has(i+1))-1;', '     if(z.len>slack&&!special.has(i))continue;')
