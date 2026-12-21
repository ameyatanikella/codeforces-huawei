from build import *
s=replace(base,'int main(){',(d/'assignment.inc').read_text()+'\nint main(){')
s=replace(s,' toll=.15;slotPrices();edgePrices(1.0/QG_EST);',''' vector<int> in(N);FILE*f=fopen(getenv("ROUTE_START"),"r");
 if(!f)return 4;
 for(int&v:in){if(fscanf(f,"%d",&v)!=1)return 3;--v;}
 fclose(f);
 if(!validOrder(in)||fullCost(in)>B)return 2;
 State z;z.init(in);
 assignGaps(z,rng,elapsed()+TL,getenv("ROUTE_BLOCKS")!=nullptr);
 for(int v:z.p)printf("%d ",v+1);
 return 0;
 toll=.15;slotPrices();edgePrices(1.0/QG_EST);''')
save('matchprobe',s)
