exec((Path(__file__).parent/'count.py').read_text())
inject('static inline void turn(State&s,WindowPenalty&w,const Move&m,int diff){','static long movedCells,movedTimes,withPen;')
change(' if(w.freeAll){applyMove(s,m);return;}', ' ++movedTimes;movedCells+=m.c+1-m.a;withPen+=(w.total!=0);if(w.freeAll){applyMove(s,m);return;}')
change(' BADN=0;', ' BADN=0;') if False else None
inject(' closeWindows();\n offerBest(s);',r''' fprintf(stderr,"%ld %ld %ld ",movedTimes,movedCells,withPen);''')
