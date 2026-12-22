from build import *
s=(d/'crowd.cpp').read_text()
def alternate(s,gate,amount):
 start=s.index('    // Complete the exchange first.')
 end=s.index('   // Treat one transition',start)
 block=s[start:end].rstrip()[:-1]
 s=s[:start]+'''    if(!choice.b&&!(GATE)){
''' +block+'''    }
    auto fresh=[&](int x,int y){
     if(x==N||y==N)return 0;
     for(int i=0;i<recent.count;i++)if(recent.next[x][i]==y)return 0;
     return 1;
    };
    double quality=gain+AMOUNT*scal*(fresh(xi,yj)+fresh(xj,yk)+fresh(xk,yi));
    if(quality>score){
     choice=h;score=quality;charge=p;
    }
    bound=0.;
    continue;
   }
   if(choice.b)continue;
''' +s[end:]
 s=s.replace('  Move more,backup;', '  Move choice;int charge=0;double score=-1e9;Move more,backup;')
 return s.replace('  if(more.b){','''  if(choice.b){
    Move h=choice;int p=charge;
'''+block+'''  }
  if(more.b){''').replace('GATE',gate).replace('AMOUNT',str(amount))
v={'choose':alternate(s,'t<0',0),'newlink':alternate(s,'t<0',.032),'prefer':alternate(s,'depth==prevDepth',.06),'carry':alternate(s,'depth<prevDepth',.015)}
compile_cases(v,sys.argv[1:])
