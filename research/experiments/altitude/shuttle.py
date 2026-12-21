# A new generator. Sample a desirable outgoing arc, incoming arc or remembered predecessor.
# Bidirectionally extend aligned cut segments. Include both endpoints for backward moves.
sub('static inline bool quick(','''static int revQ[505][32],trackPrev[505][16],pickPrev,keepPrev,trialSpan;
static inline bool shuttle(const State&s,RNG&r,Move&m){
 uint64_t z=r.next();
 int x=int((uint64_t(unsigned(z))*N)>>32);
 if(BADN&&int(z>>60)<4)x=BADA[unsigned(z>>33&65535)*BADN>>16];
 else if(na&&int(z>>60)<8)x=active[unsigned(z>>33&65535)*na>>16];
 bool rev=int(z>>52&15)<pickPrev;
 int u=x,v=x;
 bool hint=recent.count>0&&int(z>>56&15)<keepPrev;
 int k=hint?((z>>32&65535)*recent.count>>16):((z>>32)&31);
 if(rev)u=hint?trackPrev[x][k]:revQ[x][k];
 else v=hint?recent.next[x][k]:tableQ[x][k]&65535;
 if(u<0||v<0||u==v)return false;
 int i=s.pos[u]+1,j=s.pos[v];
 if(i==j)return false;
 bool side=z>>50&1;
 int len=1+int((z>>18&8191)*trialSpan>>13);
 if((z>>48&3)<2)len=side?coalFwd[v]:coalBwd[u];
 if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<j))>8)side=!side;
 int t=side?j+len:i-len;
 if(i<j)t=min(N,max(0,t));
 else t=min(i-1,max(j+1,t));
 if(t==i||t==j)return false;
 int lo=m.a=min({i,t,j}),hi=max({i,t,j});
 m.b=i+j+t-lo-hi;m.c=hi-1;
 deltaBlock(s,m);return true;
}
static inline bool quick(''')
sub('  nr[v]=n;', '''  nr[v]=n;
  for(int l=0;l<32;l++)revQ[v][l]=n?invQ[v][slotsQ[n][l]]:v;''')
sub(' if(shortlist)initQ(shortlist);',''' if(shortlist){
  initQ(shortlist);
  prepareIncoming();
 }
 pickPrev=atoi(envs("PREV","11"));keepPrev=atoi(envs("PRIOR","5"));trialSpan=atoi(envs("SPAN","6"));
 int share0=atoi(envs("MIX","11"));''')
sub('      recent.save(peak);', '''      for(int i=0;i<N;i++)trackPrev[peak.p[i]][recent.slot]=peak.at(i-1);
      recent.save(peak);''')
sub('   }else if(!quick(s,rng,m))continue;','''   }else if((int)(rng.s>>41&15)<share0){
    if(!shuttle(s,rng,m))continue;
   }else if(!quick(s,rng,m))continue;''')
# Use the directed price deficit to select the repair site.
sub(' int g=-1;double low=1e5;', ' int g=-1;double low=1e5;')
sub('static bool chainStep(', 'static double dualMix;\nstatic bool chainStep(')
sub('  if(z<low)g=k,low=z;', '''  z-=dualMix*(res[x]+bid[y]);
  if(z<low)g=k,low=z;''')
sub(' double nextMerge=.625;', ' double nextMerge=.625;dualMix=atof(envs("DUAL",".75"));')
