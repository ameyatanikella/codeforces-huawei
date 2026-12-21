// Distribute a temporary risk surcharge across selected joins.
// Recompute unpenalized risk only for routes that could set a record.
static int aug[505][505],debt=0;
static int breakage(const State&s){
 int z=0;for(int i=1;i<N;++i)z+=aug[s.p[i-1]][s.p[i]];
 return z;
}
