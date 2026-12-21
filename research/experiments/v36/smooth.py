exec(open("rolling.py").read())
add('static inline uint32_t sr(', 'static const uint32_t*working;')
# All reads of the link arrays go through a view during internal moves.
s=s.replace('SR[(size_t)','working[(size_t)')
rep(' int M=(int)readInt();',' working=SR.data();\n int M=(int)readInt();')
rep('static void offerBest(const State&s){\n if(s.cost>B)return;','static void offerBest(const State&s){\n if(s.cost>B||working!=SR.data())return;')
add('static void anneal',inc('smooth'))
add(' double control=1.0;', ' Landscape land;land.stop=min(land.stop,stopsoft-.02);')
add('   if(mainPass&&shortlist&&frac>=.08', '''   if(soft){
    int f=land.frame;bool h=land.hot;
    land.apply(s,shortlist,frac);
    if(f!=land.frame||h!=land.hot)high=-1.e99;
   }''')
rep(' closeWindows();\n offerBest(s);', ' if(land.hot)land.apply(s,shortlist,1.);\n closeWindows();\n offerBest(s);')
