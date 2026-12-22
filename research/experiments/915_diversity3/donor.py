from build import *
s=(d/'crowd.cpp').read_text()
def donor(s,mode,amount):
 code='''  // Bias a temporary excursion toward a coherent set of links
  // from one high quality route. Freeze the choice until the next update.
  if(frac>.30&&frac<.90&&recent.count==16){
   int close[16]{},ix=0;
   for(int k=1;k<N;k++){
    auto row=recent.next[s.p[k-1]];
    for(int j=0;j<16;j++)close[j]+=row[j]==s.p[k];
   }
   double top=-1.e30;
   for(int j=0;j<16;j++){
    double f=recent.quality[j]-FEE*unit*close[j];
    if(f>top)top=f,ix=j;
   }
   double b=PRICE*unit*min(1.,(.90-frac)*7);
   for(int k=0;k<N;k++){
    int a=s.p[k],v=recent.next[a][ix];
    if(v>=0&&INCLUDE)rebate[a][v]+=b;
   }
  }
'''
 code=code.replace('FEE',['.022','.045','.035','.02'][mode]).replace('INCLUDE',['v!=s.at(k+1)','true','k%3!=0&&v!=s.at(k+1)','abs(s.pos[v]-k)>6'][mode]).replace('PRICE',str(amount))
 return s.replace('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));\n'+code)
def proposals(s):
 return s.replace('static int oldP=2,GAP=6,coalP=3;', 'static int oldP=2,GAP=6,coalP=3,focusSlot;').replace('  id=((r>>56)*recent.count)>>8;','  id=(r&4)&&focusSlot<recent.count?focusSlot:((r>>56)*recent.count)>>8;').replace('recent.save(peak,high);chronicle.index();','''recent.save(peak,high);chronicle.index();
      double top=-1e30;
      for(int j=0;j<recent.count;j++){
       int eq=0;for(int k=1;k<N;k++)eq+=recent.next[s.p[k-1]][j]==s.p[k];
       double z=recent.quality[j]-.04*scal*eq;
       if(z>top)top=z,focusSlot=j;
      }''')
v={'guide':donor(s,0,.048),'cohere':donor(s,1,.047),'bridge':donor(s,3,.068),'sponsor':proposals(s)}
compile_cases(v,sys.argv[1:])
