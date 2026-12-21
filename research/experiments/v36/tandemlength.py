"""Use adjacent jobs that moved the same distance as evidence for a proposal size."""
def stay_length(quick=None,fan=None,style=None,side=1):
    global s
    exec(open('placement_add.py').read(),globals())
    direction(model=False,fixed=(side,0))
    policy='atoi(envs("UNITS","0"))' if style is None else str(style)
    # The whole window of observations remains a fixed size.
    if style!=1:
        add('static inline bool quick(','''// A single requested adjacency sets the direction of a rotation.
 // Infer its length from equal rank changes in the same earlier observation.
static inline int lengthFit(const State&s,int i,int j,bool side,int z){
 int a=side?j:i-1,d=side?1:-1;
 int cap=min(16,i>j?i-j-1:side?N-j:i);
 int k=1,v=recent.rank[s.p[a]][z];
 while(k<cap&&recent.rank[s.p[a+d*k]][z]==v+d*k)++k;
 return k;
}''')
    for tag,line,key,i,j,tip in [('r',' if(int((r>>47)&7)<oldP&&recent.count>=4){','  int l=((r>>56)*recent.count)>>8;','x+1','y',' if(int((r>>43)&7)<coalP)gap=side?coalFwd[v]:coalBwd[u];'),
        ('a',' if(int(a>>46&7)<oldP&&recent.count>=4){','  int l=(a>>56)*recent.count>>8;','i','j',' int gap=int(a>>43&7)<coalP?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);')]:
        sw=quick if tag=='r' else fan
        k=str(sw) if sw is not None else ('atoi(envs("QUICKF","5"))' if tag=='r' else 'atoi(envs("FANF","5"))')
        if sw==0:continue
        add(line,' int recorded=-1;')
        rep(key,key+'recorded=l;')
        if style is None:
            op=f'''  int h=recorded;
  if({policy}==2)h=(h+1)%recent.count;
  if({policy}==3)h=(h+recent.count/2)%recent.count;
  gap={policy}==1?1:lengthFit(s,{i},{j},side,h);'''
        elif style==0:op=f'  gap=lengthFit(s,{i},{j},side,recorded);'
        elif style==1:op='  gap=1;'
        else:raise ValueError(style)
        rep(tip,tip+f'''
 if(recorded>=0&&int({tag}>>32&7)<{k}){{
{op}
 }}''')
