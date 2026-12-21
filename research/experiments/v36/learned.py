exec(open("preferences.py").read())
add(" void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){",inc("prioritise"))
rep('  int m=units;\n  Line*x=front,*y=after;', '''  int m=units;
  if(broad)expand(s,l,r,rev);
  Line*x=front,*y=after;''')
rep("    int base=heads.first();","""    int base=heads.first();
    if(broad){
     if(broad&1)choices=choices|(seats[at]&a);
     if(broad&2)choices=choices|(a&Mask{heads.a<<1,(heads.b<<1)|(heads.a>>63)});
     if(broad&4)choices=choices|(a&Mask{heads.a<<2,(heads.b<<2)|(heads.a>>62)});
     if(broad&8){
      int cut=where[at];
      Mask q=prefix(min(m,cut+4));
      if(cut>3){auto h=prefix(cut-3);q.a&=~h.a;q.b&=~h.b;}
      choices=choices|(q&a);
     }
    }""")
rep('     double pref=net.bySlot[rev?r-1-at:l+at][h0]+(rev?net.byArc[h0][f]:net.byArc[f][h0]);\n     fit+=pref;',inc("ranklabel"))
rep('t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '''t.rank+=value[t.last][i];
    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;''')
