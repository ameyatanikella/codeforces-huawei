inject('static bool chainStep(',r'''
// Cache local transpositions during a chain. A failed continuation
// records the best allowance it saw. A more generous attempt, a new
// boundary configuration or an expired result can still be explored.
struct Memo{
 uint32_t key;int date;float room;
};
static Memo book[1<<16];
static int horizon,minDepth,modeMemo;
static double allowance,chainCut;
''')
change(' int old=w.before(m);\n oldKey[depth]', ''' int old=w.before(m);
 int a=m.a,b=m.b,c=m.c+1;
 uint32_t key=(unsigned(s.p[a])*509+s.p[b-1])*509+s.p[b];
 key=(key*509+s.p[c-1])^((s.at(a-1)+1)*509+s.at(c)+1)*0x9e3779b9u;
 if(modeMemo)key^=unsigned(c-a)*1390327u+unsigned(b-a)*27u;
 auto&q=book[(key*2654435761u)>>16];
 bool memo=prevDepth>0&&prevDepth-depth>=minDepth;
 double budget=room+pressure*min(old,12);
 if(memo&&q.key==key&&tick-q.date<horizon&&q.room+allowance*scal>=budget)return false;
 oldKey[depth]''')
change('turn(s,w,inv,-v);return false;', '''turn(s,w,inv,-v);
 if(memo)q={key,tick,float(budget)};
 return false;''')
change(' const double lose=2.52;',''' const double lose=2.52;
 horizon=atoi(envs("SPAN","60"));minDepth=atoi(envs("MIND","0"));modeMemo=atoi(envs("MM","1"));
 allowance=atof(envs("CREDIT",".05"));chainCut=atof(envs("CUT","1"));''')
change('if(d+grant>bump&&precedenceBlock(s,m)){','if(d+grant*chainCut>bump&&precedenceBlock(s,m)){')
change('    mirror(s,win,shortlist);','    mirror(s,win,shortlist);memset(book,0,sizeof book);')
